# UV broadcast assist unit (BAU)

Also known as / searched as: UV BAU, broadcast assist unit, TLB shootdown assist, `tlb_uv.c`, `uv_bau.h`, `lb_bau_*` registers, software acknowledge, swack, payload queue, distribution vector.

The BAU sends one message to many hubs at once and tracks acknowledgements. Linux uses it to broadcast TLB shootdowns
to the processors of other blades. Registers sit in the hub maps ([uv1](../uv1/README.md) to [uv4](../uv4/README.md);
names starting `lb_bau_` and `bau_`); [registers.toml](registers.toml) here holds the descriptor and queue layouts and
constants. Source: Linux v5.3 `arch/x86/include/asm/uv/uv_bau.h` and `arch/x86/platform/uv/tlb_uv.c` (GPL, SGI-written). The driver was removed in Linux 5.10 (commit `39297dde7390`, "x86/platform/uv: Remove UV BAU TLB Shootdown Handler", 2020-10-07; the v5.10 tag has no `tlb_uv.c`), so later kernels carry no BAU code. v5.9 had already dropped UV1 (commit `711621a098f4`), and the other v5.3 to v5.9 changes to these two files are tidying. Every `linux-5.3` citation on this page is the same tree.
Grades: the values and bit positions the driver defines are **established** as the driver's definitions (as in [registers.toml](registers.toml)); a position that follows only from bitfield order is **inferred**; the sequences and role text on this page are **established** (what the driver does, not a hardware requirement). UV5 has no BAU registers in the header.

## Registers the driver touches

| Register | Role (established from the driver) |
|---|---|
| `lb_bau_sb_descriptor_base` | physical page address of the descriptor array and the home node id; one array of 64 sets of 8 descriptors of 64 bytes |
| `lb_bau_sb_activation_control` | write the set index plus the push bit to start the broadcast; init bit 63 written once at start |
| `lb_bau_sb_activation_status_0` and `_1` (and `_2` from UV2, which the driver reads only on UV4, for the aux bit) | two status bits per set, read to learn completion |
| `lb_bau_intd_payload_queue_first`, `_last`, `_tail` (UV1 to UV3) | destination queue bounds and tail; the kernel writes the tail once, at init |
| `lb_proc_intd_queue_first`, `_last`, soft-ack pending and clear (UV4) | the same on UV4, with hardware managing the tail |
| `lb_bau_intd_software_acknowledge` (+ alias) | UV1 to UV3: pending bits 7:0 and timeout bits 15:8, one pair per destination ack resource; software writes `vec \| vec << 8` to the alias to clear them. UV4 uses `lb_proc_intd_soft_ack_pending` and `_clear` instead, whose fields are bits 7:0 only |
| `lb_bau_misc_control` | mode bits: software acknowledge mode, 4-bit timeout period, extended status, prefetch hint (UV3), UV2 and UV3 workarounds |
| `bau_data_config` | vector, delivery mode, destination mode and apic id of the message interrupt the destination raises |
| `bau_data_broadcast` | UV2 and later: enable broadcast of the interrupt to both sockets |

## Sequence (established, `tlb_uv.c`)

1. Per hub: allocate the descriptor array, zero every descriptor, then set the software-ack flag, base destination nasid,
   subnode id 0x10 and the endpoint-interrupt command (0x38 on UV1, 0x28 on later hubs; UV1 also sets `int_both`),
   write the descriptor base (gnode in bits 62:49 over the array's offset; the address field is bits 42:12, so 4 KiB aligned),
   allocate the destination queue (20 entries of 32 bytes, 32-byte aligned), write first and last (and the tail before
   UV4), then program `bau_data_config` as `apicid << 32 | vector`: the first cpu of the hub and vector 0xf5, delivery and
   destination mode zero (fixed, physical). On UV4 the descriptor offset and queue bounds are socket physical addresses.
2. Enable timeouts on UV1 to UV3: with software-ack mode off write the 4-bit period (9 on UV1, 15 later), then turn
   software-ack mode on; UV3 also clears prefetch hint and sets extended status; UV2 clears extended status and leaves the legacy descriptor
   format bit alone (the BIOS sets legacy mode, but UV2 and UV3 hardware always uses the native format for these
   broadcasts). UV4 gets no timeout setup.
3. Initialise: write 1 shl 63 to activation control on every hub, and 1 to `bau_data_broadcast` on UV2 and later.
4. Send: set bits of the destination vector (bit *n* is nasid base plus 2n, the sender's own hub included when other
   cpus there are targets), message type regular, a new sequence number; write push (bit 62) plus the set index (the
   cpu's number within the hub, bits 5:0) to activation control in the local window. Then poll the set's status: for
   set *n* below 32, bits 2n+1:2n of status 0; for 32 to 63, bits 2(n-32)+1:2(n-32) of status 1; on UV4 also bit *n*
   of status 2 (the aux error bit). The low bit of the pair is busy and the high bit error. The UV1 codes (`DS_*`: idle,
   active, destination timeout, source timeout) are the two bits as read. From UV2 the 3-bit code is error (bit 2),
   busy (bit 1), aux (bit 0), values 0, 2, 4, 5, 6, 7 (`UV2_DESC_*`). UV2 and UV3 leave aux zero, so a strong nack
   reads as a destination timeout and a put error as a source timeout (`read_status`).
   What follows a failed status differs by hub:
   UV1 retries a destination timeout (one that returns faster than the timeout period is taken as "no ack resource
   free") and gives up on a source timeout; UV2 and UV3 never retry and give up on either; UV4 retries a destination
   timeout or strong nack and gives up on a source timeout or put error. A retry is the same descriptor and sequence
   with message type retry, sometimes after an IPI that makes the targets free this sender's ack resources. Giving up
   means flushing with ordinary IPIs.
5. Receive: the destination hub writes the message into the next queue entry with a nonzero software-ack vector in
   byte 15 and raises the configured interrupt on the cpus of the hub. `bau_data_broadcast` (and the UV1 `int_both`
   header bit) extends it to both sockets. Each cpu walks the queue from its own head while byte 15 is nonzero,
   wrapping after entry 19, and flushes the address. One cpu per socket adds that socket's count to the entry's
   acknowledge count; the cpu that completes the hub's count writes `vec | vec << 8` to the clear register, sets
   replied_to and zeroes byte 15. Software never clears the rest of the entry.

### Software acknowledge resources

Each hub has eight. The hub assigns one to an arriving message and reports it in byte 15; the value is a bit mask of
the pending register (inferred, from how the driver writes it back). Clearing the pending bit frees the resource and
makes the hub send the reply to the source, which ends the source's busy state. If the timeout period passes first, the
hub replies with a destination timeout on its own and sets the timeout bit; the resource stays held until software
clears the timeout bit, and no second reply is sent. While all eight are held, a new message is refused; with a timeout
pending the source sees it at once, as a strong nack (a plain destination timeout without the aux bit). These are the
driver's comments on the hardware (established as software expectations).
Unknown: what the source sees when all eight are held and none has timed out. The UV1 comment says the hub nacks and
the status "stays idle", which the driver's own loop would read as success; a UV hub reference would settle it.

On a retry message one cpu per hub looks through the later queue entries from the same sending cpu that have not been
answered, and for those whose timeout bit is set marks them canceled and clears the resource. On UV4 the pending
register has no timeout bits, so that test cannot succeed there (inferred from the register fields).

## Message formats

The activation descriptor is 64 bytes: a 32-byte distribution vector at 0x00, a 16-byte message header at 0x20 and a
16-byte payload at 0x30. That is the order of the driver's `bau_desc` struct, and the driver fills every descriptor
through it: the command byte (header bits 127:120) lands at byte 0x2f and the payload address at 0x30. The comments on
the header and payload structs say the opposite (payload 0x20 to 0x2f, header 0x30 to 0x3f). The driver works on shipped
hubs, so the struct order is what the hardware accepts (inferred from that); the comments are
wrong or count from the other end. Hub-side confirmation is still missing. Header and payload positions below are from
the driver's bit comments and bitfield order (linux-5.3 `uv_bau.h`).

Distribution vector, 32 bytes: one bit per destination, even node ids from the base.

**Header, UV2 to UV4 form** (the driver uses the same struct on UV4): [registers.toml](registers.toml) (`DESC_HDR_LO` at descriptor byte 0x20, `DESC_HDR_HI` at 0x28).

**Header, UV1 form** (`DESC_HDR_UV1_LO`, `DESC_HDR_UV1_HI`), header bit numbers:

| Bits | Field | Notes |
|---|---|---|
| 5:0 | dest_subnodeid | 0x10, the local block (5 bits wide on UV2 and UV3, at 19:15) |
| 20:6 | base_dest_nasid | nasid of the first bit of the distribution vector (bits 14:0 on UV2 and UV3) |
| 28:21 | command | 0x38 on UV1, the endpoint interrupt message (bits 127:120 on UV2 and UV3, 0x28) |
| 40:29 | reserved | must be zero |
| 56:41 | sequence | message sequence number; copied to queue bytes 16 and 17 |
| 57 | reserved | must be zero |
| 58 | replied_to | sent as 0; the destination sets it; queue byte 12 bit 0 |
| 61:59 | msg_type | software message type; queue byte 12 bits 3:1 |
| 62 | canceled | message canceled, resource to be freed; queue byte 12 bit 4 |
| 65:63 | payload bits | not used by the driver; queue byte 12 bits 7:5 |
| 73:66 | payload bits | not used by the driver; queue byte 13 |
| 81:74 | payload bits | not used by the driver; queue byte 14 |
| 88:82, 95:90, 100:96 | reserved | must be zero |
| 89 | swack_flag | destination interrupt waits for a software acknowledge; the driver sets it |
| 101 | int_both | interrupt both sockets of the hub; the driver sets it (UV2 and later use `bau_data_broadcast`) |
| 104:102 | fairness | usually zero |
| 105 | multilevel | zero for TLB shootdowns |
| 106 | chaining | next descriptor is part of this activation |
| 127:107 | reserved | must be zero |

The 24 bits 81:58 of the UV1 header (bits 44:21 on UV2 and UV3: replied_to at 21, msg_type 24:22, canceled 25,
unused 44:26) are copied in order into queue bytes 12 to 14, eight bits per byte, lowest bit first; the UV1 sequence
(bits 56:41, and 93:78 on UV2 and UV3) is declared at queue bytes 16 and 17 (byte 17 is in doubt, see the queue
entry below). The copy rule is the driver's own comment on the
queue entry struct, not a hub reference (inferred). The prose block above that struct gives the UV2 sequence as "bits
70-78", which disagrees with the header struct's field comments (bits 93:78); the field comments are used here.

**Payload, 16 bytes with 12 usable:**

| Bytes | Field | UV1 to UV3 | UV4 |
|---|---|---|---|
| 0 to 7 | address | virtual address of the page, or all ones for all TLBs | same |
| 8 to 9 | sending_cpu | cpu that sent the message | same |
| 10 to 11 | acknowledge_count | filled in by the destination | same |
| 12 to 15 | qualifier | not present | bits 7:0 reserved, bits 31:8 the qualifier |

The UV4 qualifier is a 24-bit value, bits 63:40 of the second payload dword, that the source sets to 0x534749, the
ASCII letters "SGI", so the destination can check the origin (positions inferred from the declared bitfield order;
the value is established from the driver). It does not reach the queue entry and no driver code reads it at the
destination, so any check is the hub's (inferred). Unknown: whether a UV4 hub refuses a message without it; a UV4 hub
reference would settle it. Words: `DESC_PAYLOAD_DW0`, `DESC_PAYLOAD_DW1_UV123`,
`DESC_PAYLOAD_DW1_UV4`.

**Queue entry, 32 bytes** (`PQ_ENTRY_DW0` to `PQ_ENTRY_DW2`; dword 3 unused). Byte 15 is written by the hub, the
rest comes from the payload and header bits above. The same entry struct is used on UV4 (linux-5.3 `tlb_uv.c`
`pq_init`):

| Bytes | Field | Source |
|---|---|---|
| 0 to 7 | address | payload |
| 8 to 9 | sending_cpu | payload |
| 10 to 11 | acknowledge_count | filled in by the destination |
| 12 | replied_to (bit 0), msg_type (bits 3:1), canceled (bit 4) | UV1 header bits 58 to 62 (UV2 and UV3 bits 21 to 25); bits 7:5 are header bits 63 to 65, unused |
| 13 to 14 | unused | UV1 header bits 66 to 81 (UV2 and UV3 bits 29 to 44), eight bits each |
| 15 | swack_vec | written by the hub, the software-ack resource vector |
| 16 to 17 | sequence | header |
| 18 to 19 | unused | |
| 20 to 23 | number_of_cpus | filled in at the destination |
| 24 to 31 | unused | |

The header comment on the entry struct says an entry holds only 17 usable bytes, byte 15 included, quoting a hub
specification that is not held; that is the figure in the `PAYLOAD_QUEUE_ENTRY_BYTES` row of
[constants](registers.md#constants). The same header's payload comment says two header bytes are carried after byte 14 and
the first of them is overwritten by the vector in byte 15, which leaves one sender byte, byte 16; the struct and the
comment block above it put a 16-bit sequence at bytes 16 and 17 (linux-5.3 `uv_bau.h`). The driver only writes the
sequence into the send header and never reads it, or number_of_cpus, from the queue (linux-5.3 `tlb_uv.c`).
Unknown: whether the hub delivers byte 17, and which sequence bits byte 16 holds; the hub specification or a queue dump
from a UV system would settle it.

The queue is 20 entries from a 32-byte-aligned base, all zero after init (message type no-op). The address fields are
bits 42:4 in `first`, `last` and `tail` before UV4. The UV4 `first` field is bits 45:6 and `last` bits 45:5, coarser than
the 32 bytes the driver guarantees; what the hub does with the dropped bits is unknown (a UV hub reference would settle it). Before UV4 the
`first` register holds the home node number at bit 49 over the queue's offset and the kernel keeps the tail; on UV4
`first` and `last` hold socket physical addresses of the first and last entry and the hub keeps the tail (established, `pq_init`).
The driver writes the tail once, at init, and never reads it or moves it again, so the hub must advance its own write
position and wrap from `last` to `first` on every generation (inferred from the receiver walking the entries in order).
Unknown: what the hub does when the queue has no free entry; a UV hub reference would settle it.

## Timeout period

The 4-bit field is `intd_soft_ack_timeout_period` in misc control. The source also runs its own clock from it
(linux-5.3 `calculate_destination_timeout`; established as the driver's reading of the field):

- **UV2 and UV3:** bit 3 picks a 10 us (0) or 80 us (1) unit and bits 2:0 are the count. The programmed 15 is 560 us.
- **UV1:** period = base x (field bits 1:0) x (bits 45:40 of the register at 0xb200). The base is picked by bits 30:28
  of the register at 0xb000 from 20, 160, 1280, 10240, 81920, 655360, 5242880 and 167772160 ns. The BIOS sets both
  registers; their values are unknown (a UV1 register dump or BIOS image would settle them). The driver also notes that
  toggling bit 3 later times out at once the resources selected by bits 2:0.
- **UV4:** the driver programs nothing and keeps no software timeout.

## Hardware bugs the driver works around

Software expectations from the driver's own comments (linux-5.3 `tlb_uv.c`, `uv_bau.h`); the driver is SGI-written but states no erratum numbers.

- **UV1:** a hardware bug limits the number of concurrent requests, so the driver counts active descriptors per hub and spins when it reaches a configured maximum. No other UV1 workaround is named.
- **UV2:** a descriptor can go into a permanent busy wait because of a hardware bug; after twice the timeout period the driver gives up on that flush, falls back to interrupts and skips the BAU until the set is no longer busy (the UV3 path runs the same code). An arriving message can fail to set its bit in the software-acknowledge register; the driver then looks for another message that set the pending bit and ignores this one. The extended-status bit of the misc control register is cleared on UV2 "because of a hardware bug".
- **UV3:** no bug is named; the driver clears the prefetch-hint bit and sets the extended-status bit, and has no message workaround. UV4 has none named either.

## Unknown

Queue status on UV4 beyond what the driver reads (it uses the UV2 descriptor status codes there and reads only the
software-ack byte of a queue entry), the hub-side interpretation of descriptor and queue byte order, the meaning of
header fields the driver always writes zero, and the bit-level contract of the three status registers (the driver
reads them through helpers whose bits agree with the register maps). A UV hub reference or a descriptor trace from a
UV system would settle them. See [questions/uv-open.md](../../questions/uv-open.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers the driver touches](#registers-the-driver-touches) and [descriptor and payload words](registers.md#words) and [constants](registers.md#constants); per-generation register offsets are in [uv1](../uv1/registers.md#registers) to [uv4](../uv4/registers.md#registers) |
| reset values | Unknown: the kernel header states none and the queue and descriptor state is software-owned after init; would be settled by a UV hub reference (none held: UV administration guides 007-5629-005 and 007-5636-006 contain no hub register facts, text search 2026-12-13) |
| bring-up sequence | [Sequence](#sequence-established-tlb_uvc) steps 1 to 3 |
| interrupts | [Sequence](#sequence-established-tlb_uvc) steps 1 and 5. The register maps also have a `bau_data` event bit (UV1 `event_occurred0` bit 55, UV4 `event_occurred1` bit 1) that the driver never touches; that the message interrupt latches it is inferred from the name |
| DMA and descriptor formats | [Message formats](#message-formats) and [descriptor and payload words](registers.md#words) |
| byte order | [Message formats](#message-formats): the structures are written by an x86-64 CPU (little-endian) and read by the hub; the hub-side interpretation is Unknown, would be settled by the UV hub reference (not held) or a descriptor trace |
| error behaviour | [Sequence step 4](#sequence-established-tlb_uvc) (status results and what follows each), [software acknowledge resources](#software-acknowledge-resources) and [Unknown](#unknown) for the UV4 queue status encodings |
| timing and ordering | [Sequence](#sequence-established-tlb_uvc) (poll and retry order), [timeout period](#timeout-period) and [software acknowledge resources](#software-acknowledge-resources); hub-side ordering is Unknown, would be settled by the UV hub reference (not held) |
| revision differences | [Registers the driver touches](#registers-the-driver-touches) (UV1 to UV3 queue versus UV4 proc queue, UV5 none) and [sequence](#sequence-established-tlb_uvc) (command 0x38 on UV1, 0x28 later) |
| software expectations | [Sequence](#sequence-established-tlb_uvc) |
| pixel formats and arithmetic | Not applicable: the unit sends interrupt-class messages to other hubs and has no pixel data |
| algorithms | [Sequence step 4](#sequence-established-tlb_uvc): the distribution vector (bit n selects node base plus 2n) and the swack resource assignment |
| errata and driver workarounds | [Hardware bugs the driver works around](#hardware-bugs-the-driver-works-around) |
| board wiring | Not applicable: the unit is inside the hub and has no board-level pin; the interrupt it raises is a hub APIC message configured by `bau_data_config` |

Checklist: complete

## Cold read

Last read at 439e06abfe7e on 2026-12-28 (there is no QEMU model to read against): 9 gaps fixed, 0 model approximations.
Hardware-only gaps left, all needing a UV hub reference, BIOS image or trace:

- register reset values;
- how the hub reads descriptor and queue byte order, and which sequence bytes it delivers to queue bytes 16 and 17;
- what the source sees when all ack resources are held and none has timed out;
- what the hub does when the payload queue is full, and with the low address bits the UV4 queue registers drop;
- the BIOS values of the two UV1 registers that set the timeout base;
- whether a UV4 hub checks the payload qualifier;
- UV4 queue status beyond what the driver reads, and the bit-level contract of the status registers;
- the meaning of header fields the driver always leaves zero.
