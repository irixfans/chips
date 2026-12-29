# NUMAlink 3 router (part 0x3017): registers from the SHub 1 PROM's table

Also called: NL3 router, `NL3router` (the SHub 1 PROM's name), MetaRouter, the Origin 3000 R-brick router chip,
`RR_` registers.

The NUMAlink 3 router is the eight-port crossbar with part number `0x3017` in bits 27:12 of register 0. It has no memory
window: software reaches its registers with vector requests through a node chip. This page records the register table
the SHub 1 PROM and the IP35 PROM carry for it: every register's number, name, fields, access and reset value, in
[registers.toml](registers.toml) and the generated [registers.md](registers.md). Behaviour is on
[the Router behaviour page](../router/behaviour.md), what the IP35 kernel reaches on
[router_origin3000](../router_origin3000/README.md), and what the SHub 1 PROM does to one in
[the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one).
The NUMAlink 4 router is a different chip: [router_nl4](../router_nl4/README.md).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## The tables and how to read them again

Two PROMs describe this router, and they agree on all 126 registers: names, numbers, field positions and access codes.
The 126 records are 38 chip-wide registers and 11 per-port registers for each of eight links; the eight copies have
identical field lists. That the tables describe part `0x3017` follows from the IP35 table's reset values for register 0
(established) and from the `RR_` names.

The SHub 1 image is `shub1snprom.bin` of SNPROM 10.54 build 70399 (SAL 5.04), 6 MiB loaded at `0xffa00000`, sha256
`51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617` ([SN2 PROM images](../../software/firmware/snprom/images.md)).

| Part | Image address | File offset |
|---|---|---|
| descriptor (record, field and string addresses, then the count, 126) | `0xffbeabe8` | `0x1eabe8` |
| field records, 162 of 8 bytes (name offset, high bit, low bit, access code) | `0xffbe8f80` | `0x1e8f80` |
| register records, 126 of 16 bytes (name offset, first field, field count, register number) | `0xffbe9490` | `0x1e9490` |
| name strings | `0xffbe9c90` | `0x1e9c90` |
| access code names, 19 pairs | `0xffbd7950` | `0x1d7950` |

`retools/tools/sn2/regtable.py IMAGE 0x1eabe8` prints it (sgi-retools 68cda85).

The IP35 image is `ip35prom.img`, SGI Version 6.210, sha256
`d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`. Everything in it is big-endian and in the layout
IRIX's hwreg library uses.

| Part | File offset |
|---|---|
| descriptor (register, field and string addresses, then the count, 126) | `0x13b308` |
| field records, 16 bytes: name offset (4), high bit, low bit, access code, has-reset flag (1 each), reset value (8) | `0x163468` |
| register records, 24 bytes: name offset, note offset (4 each), register number (8), first field (2), field count (1), pad | `0x163ee8` |
| name strings | `0x162510` |
| access code names | `0x164cf8` |

## What the tables give and what they do not

They give names, numbers, field positions, access modes and, in the IP35 copy, reset values (established as what the
descriptions state). Neither gives a field encoding, a table length or any account of what a register does, so roles
here are inferred from the names and from the software that uses them. A reset value is SGI's description of the part,
not a hardware measurement.

The SHub 1 PROM's access legend covers the values in its table: 0 `R` readable, 2 `RC` clears on read, 6 `WS` special
action on write, `0xb` `RW`, `0xc` `RWC` write one to clear, `0xe` `RWS` special action on read or write, `0x11`
hardwired one. The IP35 legend is shorter (the IRIX source's) and numbers them differently; the names agree field for
field.

## Reset values

From the IP35 table (established). Registers not listed reset to 0.

| Register | Reset | Meaning |
|---|---|---|
| `0x0` status and ID | `0x13017049` | revision 1, part `0x3017`, manufacturer `0x24`, bit 0 hardwired 1; link bits and local errors 0 |
| `0x10` protection configuration | `0xff` | reset permitted on every link; meta ID 0, force local and directory-compare disable clear |
| `0x20` global parameters 0 | `0x01d7fffff01ff7e1` | arbitration value 7, fairness on, local grant timeout `0x7ff`, reserved 1, dateline 1, max retry `0x3ff`, urgent wrap 1, deadlock timeout `0xf`, age urgent `0xf`, local urgent timeout 3, tail timeout `0xf`, clock select 0, bypass on |
| `0x28` global parameters 1 | `0xffffe000` | tail timeout wrap `0xffffe`, age rate 0 |
| `0x50` JBus control | `0x32020` | read strobe 3, write/output-enable hold `0x20`, address setup/hold `0x20`; position bits 23:20 are not reset |
| port `+0x0` parameters | `0x0f001bf0` | output deadlock timeout `0xf`, null timeout 6, max burst `0x3f0` |
| port `+0x10` channel test | `0x0a5fffff` | test mask `0xa5`, seed `0xfffff` |
| port `+0x18` reset mask | `0xff` | reset passed to every link |

The description states no reset for scratch registers 1 and 2 (and their write aliases), for any routing-table entry,
for the debug data bits 25:10, for the channel-test result bits 49:28, or for register 0 bits 55:52, which are filled
for each request. Those are unknown; a read of an unconfigured router would settle them.

SGI's router diagnostic expects `0x01d7ff3ff01ff7e1` from `0x20` after a local reset
([router_sn1](../router_sn1/README.md#header-registers-no-prom-or-kernel-routine-touches-and-what-the-smdk-router-diagnostic-expects)),
which is the value above with bits 39 and 38 (reserved, dateline) clear. Whether a local reset restores a different
value from power-on or the part never reads those bits set is unknown; reading `0x20` before and after a local reset
would settle it.

## Reaching the router and addressing it

Every access is a 64-bit vector read or write of a register number (the width is inferred from the numbers, all
multiples of 8). The route is a string of 4-bit exit ports, first hop in bits 3:0, and the router it ends at answers
([how the PROM finds routes](../../platforms/ip35/metarouter-route-and-roles.md#how-the-vector-route-is-found-established-code-re-read)).
Per-port registers sit at `((p+1) & 0xe) << 15 | ((p+1) & 1) << 11` plus the offset, for port `p` = 1 to 8: `0x10000`,
`0x10800`, `0x20000` and so on to `0x40800` (established). Register 0 bits 55:52 give the port the request entered by,
1 to 8 (inferred: the SHub 1 PROM subtracts 1 before using it).

A routed (table-directed) packet carries a turn: it leaves by port `((entry - 1 + turn) mod 8) + 1`, and the router
looks up the turn for the next router in the tables of the port the packet entered by (inferred from what the IP35 PROM
programs). The histogram select in the port parameters is 0 for message age, 1 for link utilisation and 2 for queue
(DAMQ) occupancy (public Linux header; [the histogram definitions](../router_origin2000/README.md)). Writing the
global clock select, the SHub 1 PROM puts in a port number less 1 (established as the write; that it picks the clock
source port is inferred). `JBUS_CONTROL` bits 23:20 are read-only position bits, which the IP35 PROM reads as
MetaRouter and repeat-router flags; that the brick's L1 drives them from its router type is inferred
([role values](../../platforms/ip35/metarouter-route-and-roles.md#role-values-e-for-the-prom-i-for-the-pins)).

## Status, port errors and routing tables

- **Register 0** (`status_rev_id`): input port 55:52; for link `L` a working bit at `35 + 2L` and a reset-failed bit at
  `34 + 2L`; local sideband, stuck, bad-direction and tail errors at 35 to 32, write one to clear; chip revision 31:28;
  chip id 27:12; manufacturer id 11:1; bit 0 `FORCE1`. The router position bits are `JBUS_CONTROL` (`0x50`) bits 23:20,
  read-only.
- **Port reset** (`0x8`): write bit 0 for the local block, bit `L` for link `L`, bit 9 for a warm reset. What each
  clears is unknown; a register read after each on a real router would settle it.
- **Port status** (`+0x8`): `POWER_NOT_OK` 38, deadlock 37, warm reset 36, link reset 35, retry timeout 34, FIFO
  overflow 33, illegal port 32, then counts: deadlock timeout 31:28, receiver tail timeout 27:24, retry 23:16, CB error
  15:8, SN error 7:0. All write one to clear. The SHub 1 PROM writes bit 38 to each port and reads it back, so a set
  `POWER_NOT_OK` is cleared that way (the purpose is inferred).
- **Error clear** (`+0x88`): the same positions. Bit 38 is named `POWER_OK` here and is write one to clear; all the
  other bits clear on read. The SHub 1 PROM reads it once per port and drops the value, which clears them.
- **Histograms** (`+0x20`, `+0x28`) are write one to clear and their `_RC` aliases (`+0x30`, `+0x38`) act on read and
  write. The IP35 kernel and the PROM's link-status command write zero to `+0x20` and `+0x28`, which write-one-to-clear
  would ignore. Whether the part clears on any write is unknown; writing zero to a counting histogram and reading it
  would settle it.
- **Local routing table** (`+0x200`): an entry holds three 4-bit slots, each a 3-bit port select with a virtual-channel
  low bit above it: local port 2:0 and 3, plus-global port 6:4 and 7, minus-global port 10:8 and 11. No field is named
  above bit 11, and SGI's router diagnostic requires the higher bits to read zero
  ([entry width](../router_sn1/README.md#width-of-a-routing-table-entry)).
- **Global routing table** (`+0x100`): one slot, port select 2:0 and virtual-channel low bit 3.

The tables list entry 0 of each routing table. The lengths, 128 local and 16 global entries 8 bytes apart, come from
the public header and the PROM's table writer.

An entry's port select is a turn count, not a port number: the IP35 PROM writes (exit port minus entry port) mod 8,
and the public header's `RR_TURN` counts turns the same way. The IP35 PROM writes only bits 3:0, the local slot
([what a table entry holds](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established)).
When the silicon takes the plus-global or minus-global slot is unknown; a route traced through a real router with the
three slots set differently would settle it.

## A real router's identification code

A JTAG scan of the four R-bricks of a real Altix 3000 rack read the identification code `0x1301_7049` from each: part
`0x3017`, revision 1, manufacturer `0x24` (inferred for that rack; the contributor's unpublished reads, reported by the
QEMU `sgi-origami` commit 47f99c982aab, the scan output is not held here). The IP35 table's reset value of register 0 is
the same word. So an Altix 3000 R-brick probably carries this router (inferred). No register of one has been read.

## Registers the PROM uses for something else

The tables name these by their hardware role. The SHub 1 PROM's uses, from
[the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one):

- `0x100` (`SCRATCH_REG0`) is the advertisement word a node reads to learn whether the router is already claimed.
- `0x518` and `0x118` (`SCRATCH_REG3_SZ`, `SCRATCH_REG3`) are a lock: poll `0x518` until bit 0 reads 0, release by
  writing 0 to `0x118`. That the read of `0x518` sets the bit is inferred from the `_SZ` name, its read-or-write
  action code and this use.
- `0x240` to `0x278` (`JBUS1_0` to `JBUS1_7`) are a byte-wide 16550 to the L1, register `i` at `0x240 + 8 * i`, divisor
  13 (established). The SHub 1 PROM's UART operations for this part are the ones it uses for the SHub's own UART; with
  the router selected they branch to byte routines at `0xffa918c0` to `0xffa91f90`, which send one byte per vector
  write, up to 16 before polling line status (index 5) bit 6, receive on line status bit 0, and set the divisor through
  line control (index 3) bit 7. The IP35 kernel's console routines index the same registers
  ([router-side UART](../l1/README.md#router-side-uart-ip35-rtr_uart_-in-l1o)). The routines that move 8-byte words
  through indexes 0 to 3, listed for this part in the NL3 section, are reached only from the NUMAlink 4 router's
  and the TIO's operations, so they do not apply here.
- `0x50000` is read once by the UART set-up and is in neither table. The PROM takes 16, 18, 26 or 28 from bits 1:0 and a count
  less 1 from bits 23:2. What the register is in silicon is unknown; a read on a part would settle it.
- Register 0 is read through the request address `0x1_0000_0000`.

## Differences from the public SN1 header

The header is Linux v2.4's `include/asm-ia64/sn/router.h`, which [router_sn1](../router_sn1/README.md) records from a
later tree. Every chip-wide offset and the port block offsets agree, as do the fields of register 0, port reset,
protection configuration, global port definition, global parameters, debug address, the two L2 registers, JBUS control,
the barrier register, port parameters, port status, error clear and reset mask. The differences:

| Where | Header | Table |
|---|---|---|
| `0x10` name | `RR_PROT_CONF` | `RR_PROTECTION_CONFIG` |
| `0x0` bit 0 | not named | `FORCE1` |
| `0x20` bit 39 | not named | `RESERVED` |
| `0x30` bits 21:18 | not named | priority counter data 21:19 and force 18 |
| `0x8000` | one register per context, 8 bytes apart | one register, `0x8000` |
| `+0x30`, `+0x38` names | `RR_HISTOGRAM0_WC`, `_1_WC` | `RR_HISTOGRAM0_RC`, `_1_RC` |
| histogram bucket order | bucket 0 is the low half of the first register | `+0x20` holds buckets 3 and 2, `+0x28` buckets 1 and 0; `+0x38` also names 3 and 2 |
| `+0x10` channel test | no field macros | eight fields |
| local table | a 3-bit field macro with a 4-bit stride | three named slots of 3 bits plus a virtual-channel bit |
| global table | no field macros | port select and virtual-channel bit |

The header's `RTABLE_SHFT(_L)` does not say what `_L` counts. [router_sn1](../router_sn1/registers.md) takes it as
eight links; the table names three slots, so that reading does not hold for this part (inferred for the Origin 3000
router, which reports the same part number).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [Reset values](#reset-values), with the fields that have none |
| bring-up sequence | [the SHub 1 PROM's first contact and table writer](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one) |
| interrupts | Inferred: none. The full description has no interrupt enable, pending or destination field, and the software that watches a router polls it ([Link state](../router/behaviour.md#link-state)) |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Status, port errors and routing tables](#status-port-errors-and-routing-tables) for the bits and how they clear; [Errors and counters](../router/behaviour.md#errors-and-counters), read on the Origin 2000 router and inferred here |
| timing and ordering | [Reset fences](../router/behaviour.md#reset-fences), read on the Origin 2000 router and inferred here |
| revision differences | [A real router's identification code](#a-real-routers-identification-code): Inferred: none known. Only revision 1 appears (register 0's reset value, the Altix scan and the IRIX inventory), and both tables describe one layout |
| software expectations | [the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Status, port errors and routing tables](#status-port-errors-and-routing-tables) for turn counts and slots; [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) for which table a destination uses, read on the Origin 2000 router and inferred here |
| errata and driver workarounds | [What the tables give and what they do not](#what-the-tables-give-and-what-they-do-not): Inferred: none. No revision test or workaround for this part was found in the SHub 1 PROM's NL3 routines, the IP35 kernel's router accessors or the public header |
| board wiring | [R-brick NUMAlink 3 ports](../../platforms/bricks/rbrick.md#numalink-3-ports) |

Checklist: complete

## Cold read

Last read at ec6df4fc on 2026-12-28, against the QEMU `sgi-origami` model at e5a0d98b808a: the reset values, access
modes, UART width, addressing and routing questions are answered above, and these hardware-only gaps remain.

- What each port-reset bit clears, and whether a local reset restores bits 39:38 of `0x20`.
- Reset contents of scratch 1 and 2, the routing tables and the debug and channel-test result bits.
- What the link bits read on a port with no cable.
- When the silicon uses the plus-global or minus-global slot of a local entry.
- Whether writing zero clears a histogram.
- What `0x50000` holds, what sits on the JBus bank at `0x200`, and what an unlisted register number replies.
- Which events set the error bits, and how the timeouts, arbitration and barrier registers behave.

Where the model differs from this page:

- A cold reset zeroes everything; the page gives non-zero resets for `0x10`, `0x20`, `0x28`, `0x50` and ports
  `+0x0`, `+0x10` and `+0x18`.
- Register 0 has the manufacturer id and bit 0 only with the synthetic diagnostics on; local errors are never set.
- Port reset (`0x8`) refuses writes apart from a local reset in the diagnostic mode; diagnostic parameters (`0x30`)
  refuse writes.
- Protection configuration, the global parameters, `0x50` and the scratch registers are plain storage, apart from
  `0x50` bits 21:20 and the read of `0x518`. The write-if-zero aliases `0x500` to `0x510` are not modelled.
- Global port definition reads 0 and refuses writes on a plain Origin 3000 router.
- Debug and L2 registers exist only with the diagnostics, `0x200` to `0x238` not at all, and `0x8000` is 32 words of
  barrier storage, one per context as the public header has it.
- `0x50000` reads 0, and only in SN2 mode.
- Port status (`+0x8`) never sets a bit and has no write-one-to-clear, so in SN2 mode the PROM reads back the bit 38
  it wrote; error clear (`+0x88`) refuses writes.
- Histograms read 0 or are refused, and their read-clear aliases and, without diagnostics, channel test are absent.
- Route table entries keep 4 bits on a plain router, where the page has 12 for a local entry, and 64 bits in the
  diagnostic and SN2 modes. Routing uses the local table's low 3 bits and never the global table.
