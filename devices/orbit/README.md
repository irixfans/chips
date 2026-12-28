# Orbit (SN2 node controller for MIPS processors)

Also known as / searched as: Orbit, SN2-MIPS, the SN2 MIPS node controller, `orbit_01`, `OC_` registers.

Orbit is SGI's node controller for MIPS processors in the SN2 family, the sibling of the [SHub](../shub/README.md)
that joins Itanium 2 processors. SGI's register tables for SHub 2 and TIO describe a system-type bit as 0 for SHub
(SN2-IA) and 1 for Orbit (SN2-MIPS), and Orbit's own identification register carries the same bit (established). No
shipped machine that holds an Orbit is known.

**Mode: no-spec.** The sources are files of the `sscope` support tool on SGI's IST 3.24 disc: its generated register
table `orbit_01_mmrs.pm` (design revision 01, April 2003), its Orbit helper routines `orbit_subs.pm`, its JTAG
register list `orbit_01_jtdrs.pm`, its error-register code `error_regs.pm` and its JTAG library `JTAGAccess.so`. The
table's register notes are cut off at about 128 characters, so only the field lists are complete. The public Linux
trees and a text search of the held documents name no Orbit.

## Register map

The 1014 registers are in [registers.toml](registers.toml) and the generated [registers.md](registers.md) (established).
Their offsets count from node register offset `0x8000_0000` (`NODE_BASE`); the offsets below do too. Widths are taken as
64 bits (the tool's JTAG path moves 64 data bits per register); other access widths and the access directions are
unknown, since the table states neither.

| Offsets | Registers | Block | Label |
|---|---|---|---|
| `0x0` up | 210 | memory and directory (MD) | established (the tool names an MD chiplet; the range holds the DIMM set-up and directory registers) |
| `0x1000_0000` up | 301 | local block (LB): identity, interrupts, vector requests, scratch, triggers | inferred from the names |
| `0x2000_0000` up | 175 | processor interface (PI) | inferred from the names |
| `0x5000_0000` up | 328 | crossbar and the two network interfaces (`XN`, `NI0`, `NI1`) | inferred from the names |

The tool also names an I/O interface (II) chiplet; the table lists none of the II's own registers
(established).

Against the other SN2 tables, matching registers by name without the chip prefix: 734 names are shared with SHub 2,
642 of them with the same field layout, all at different offsets; 333 are shared with [TIO](../tio/README.md), 319 at
the same offset and 276 with the same layout (established). A shared layout is not evidence of shared behaviour.

## Identity

`ORBIT_ID` (offset `0x1006_0e80`) holds the part number (bits 27:12), revision (31:28), manufacturer (11:1), a bit that reads
1 (bit 0), the node number (bits 45:32), the sharing mode (47:46), the nodes-per-bit count (53:48), the network port a
vector reference came in on (bit 56), the system type (bit 58) and the chiplet number of a block the table calls ICE
(60:59). The JTAG `IDCODE` register (instruction `0x03`, 32 bits) has the usual version, part number, manufacturer and
always-1 layout. Established as layout. The part number's value is unknown.

## Reaching it

`sscope` reads and writes these registers as memory-mapped registers, and reaches them three other ways
(established, the tool's code and tables):

- **JTAG.** Instruction `0x0f` loads `PIO_CTRL` (bit 29 start, bit 28 write, bits 27:0 address) and `0x10` shifts
  `PIO_DATA` (bit 65 error, bit 64 valid, bits 63:0 data). The address is the register address divided by eight, cut
  to 28 bits, which drops the `NODE_BASE` bit (`comm_pio_write` at `0x33571` and `comm_pio_read` at `0x33bc7` in
  `JTAGAccess.so`). The tool waits for the valid flag and treats its absence as a timeout.
- **Diagnostic messages.** `DIAG_MSG_CNTRL` (offset `0x1006_3000`, busy bit 63, start bit 62, payload length 0 to 63)
  sends a packet built from `DIAG_MSG_HDR0/1` (`0x1006_3980`, `0x1006_3a00`) and the `DIAG_MSG_DATA` registers
  (`0x1006_3080` to `0x1006_3900`). The tool's chiplet numbers are memory and directory 0, local block 1,
  processor interface 2, I/O interface 3. It sends from the local block, to the memory chiplet for memory operations, and for register operations to the local block
  when address bit 32 is set and to the I/O interface when it is not.
- **Vector requests.** `VEC_DATA`, `VEC_PARMS` (busy, start, address bits 37:6, network port 0 or 1, read or write) and
  `VEC_ROUTE` start reads and writes to other chips on the fabric.

Access permissions are bitmaps: `CPU_PERM0` to `3` for processor register access, with matching sets for external and
local I/O and for interrupts. Writing `0x5347_4972_756C_6573` (ASCII `SGIrules`) to `CPU_PERM_OVR` sets a bit in the
processor protection register (established as the register note; the note is cut off before the effect).

## Reset and processor start

The chip has `HARD_RESET` and `SOFT_RESET` registers (bit 0 of each), and a JTAG `CONFIG` register (instruction `0x7e`,
44 bits) loaded before the clocks start, with the memory, network and I/O clock selects; `JTAG_CONFIG` reads them back
(established). No software start-up sequence is held.

The processor interface runs the processors' reset itself, from the `SYSTF_RESET_*` registers (field descriptions
established; the order below is inferred from those descriptions, which name each step relative to the last):

1. After hard reset is released, wait `INIT_WINDOW_DELAY` for the internal clocks.
2. After a further delay present mode bits to processor 0, then, after `CPU0_TO_CPU1_MODE_DELAY`, to processor 1.
3. Assert `SysResp` for synchronisation, then enable processor detection.
4. Send sync tokens every `SYNC_TOKEN_PERIOD` cycles; when one returns, release `SysReset`. A token that does not
   return within `SYNC_DETECT_TIMEOUT_DELAY` times out.

A soft reset holds `SysReset` for `SOFT_RESET_DELAY` cycles. `SYSTF_RESET_STATUS` reports for each of two processors
present, good (returned the token) and error. The mode bits come from `SYSTF_RESET_MODE_HW_CPU0/1` (configuration words
0 and 1) and `SYSTF_RESET_MODE_SW_CPU0/1` (words 2 to 5). `SysReset` and `SysResp` are signal names of the R10000
family's system interface, so that this is the processors' bus is inferred.

## Interrupts

Established as register names and fields. The local block keeps a pending register per level, and a mask and a status
register for each level of each of four processors (`P0` to `P3`). That levels 2 to 6 are the MIPS processor's
interrupt lines is inferred.

| Pending register | Hardware sources |
|---|---|
| `L2_INT_PEND0` | hardware interrupts from the processor interface (bits 3:0), memory (7:4), crossbar and network (11:8), local block (15:12) and I/O interface (19:16); graphics pipes 0 and 1 (20, 21); L1 to chip (22), chip to L1 (23). Bits 63:24 are general purpose, as are all of `L2_INT_PEND1` |
| `L3_INT_PEND` | correctable and recoverable errors (bits 7:0), L1 system shutdown (8), stop clock (9); the rest general purpose |
| `L4_INT_PEND` | real-time clock interrupts 0 to 3 (bits 3:0) |
| `L5_INT_PEND` | profile interrupt (bit 0) |
| `L6_INT_PEND` | non-recoverable and uncorrectable errors (bits 17:0) |
| `NMI_INT_PEND` | L1 controller (bit 0) |

- `L2_PEND_MOD` to `L6_PEND_MOD` and `NMI_PEND_MOD` change one pending bit: the low bits select it and bit 8 is the
  new value.
- A status register reports a processor's pending interrupts through its mask. That status is pending ANDed with mask,
  with a set mask bit enabling, is inferred: the table's note is cut off.
- `HW_STAT_INT_ENABLE`, `HW_ERR_INT_ENABLE`, `RTC0_INT_ENABLE` to `RTC3_INT_ENABLE`, `PROFILE_INT_ENABLE` and
  `NMI_INT_ENABLE` enable the hardware sources, including ones from another Orbit and from ICE.
- `INT_NODE_ID_CONFIG` chooses whether the local block delivers to its own processor interface or to another node's.
- `SHUB_INTERRUPT_CONFIG` sends an interrupt in the form an Itanium processor accepts.

## Errors

Each block keeps error flags; the local block's set (`LB_ERROR_SUMMARY`, `_OVERFLOW`, `_MASK`, `FIRST_ERROR`, five
`DETAIL` registers and alias addresses for summary and overflow) is established as fields. `DETAIL_1` to `3` record the
command, source, destination, physical address and data; `4` a vector route, `5` a junk bus failure. The memory block's
`MEM_ERROR_SUMMARY` has the same flag, overflow and mask arrangement, with each source marked hardware, correctable or
uncorrectable, and header capture registers with a valid bit for directory, protocol and address errors. A register
access that decodes to nothing raises `UNEXP_VALID` in the local block (established as the flag's description); what
the access returns is unknown. `FIRST_ERROR` at offset `0x1007_1000` is the chip-wide first-error register, and
`*_INT_TIME_STAMP` registers record when the processor-interface and memory blocks first raised each class.

To initialise the local block's errors `sscope` writes `0x007f_ffff` to the mask (its comment: all errors disabled),
writes zero to the five detail registers, first error, overflow and summary, then writes the wanted mask (established,
`error_regs.pm`). That writing zero clears the flags is inferred. What the alias addresses do differently is unknown.

## Memory and directory

Established as fields: two memory channels `X` and `Y`, each with DIMM configuration (four DIMM slots, size, bank,
chip-select match on address bits 35:34, or 37:36 when `MISC_MEM_CFG` bit 53 is set), phase, timing, refresh and
atomic-operation cache registers. A directory entry pair carries access (3 bits), priority (3 bits) and two 26-bit entries, with a 7-bit ECC per entry group;
`DIR_CONFIG` selects ECC correction, local poisoning on a protocol-table miss and a system size code. A
protocol-table miss is captured with the source node, command and directory entry. `MISC_MEM_CFG` bit 50 is described
as making the memory block behave as SHub's does. `MMRBIST_BASE` and `MMRBIST_CTL` run a fill or test over a range of
memory from register writes, with start and busy bits.

## Graphics writes, ordering and time

Established as fields. The processor interface handles writes to two graphics pipes: each has a 16 MB window in
memory (`GFX_WINDOW`), a credit count, a stall limit and timer, a processor select, and a mode bit for relaxed message
ordering (`GFX_MODE_CNTRL`). `GFX_WRITE_STATUS_0/1` has a busy bit so software can check for graphics writes still
outstanding. `RTC` (offset `0x101c_0000`) is a 55-bit counter; `GC_SRC_CTRL` selects the global clock's source
(external, internal or another Orbit). The table lists no register for a clock compare value. Time-outs count in units
set by prescale registers (CRB, PIO and graphics), and `MEM_RED_BLACK` bounds how long a memory reference may stay
pending. The clock frequencies are unknown.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: every reset value in the IST table is zero, as in the other five tables beside it, so the column is not read as data; would be settled by Orbit firmware, none of which is held |
| bring-up sequence | [Reset and processor start](#reset-and-processor-start) for what the chip does; the firmware's register order is unknown and would be settled by an Orbit PROM |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Unknown: the table has no block-transfer or descriptor registers, and the II's own registers are missing; would be settled by an II register table or an Orbit kernel |
| byte order | Unknown: nothing read states it, and the processor mode words that would carry the processor's setting have no listed value; would be settled by an Orbit PROM or kernel |
| error behaviour | [Errors](#errors) |
| timing and ordering | [Graphics writes, ordering and time](#graphics-writes-ordering-and-time); frequencies and memory ordering rules are unknown and would be settled by an Orbit specification |
| revision differences | Unknown: only the revision 01 table is held; would be settled by a later table |
| software expectations | [Reaching it](#reaching-it), [Errors](#errors) |
| pixel formats and arithmetic | Not applicable: the chip passes graphics writes on and does not interpret pixels |
| algorithms | [Memory and directory](#memory-and-directory) for the entry layout; the directory states and error-correction codes are unknown and would be settled by an Orbit specification |
| errata and driver workarounds | Unknown: none is published in what was read; would be settled by an SGI revision note |
| board wiring | Unknown: no Orbit board is known (the chip has two NUMAlink ports, from its JTAG termination bits); would be settled by a board document |

Checklist: complete

## Cold read

Last read at 17088fe61a58 on 2026-12-28: 6 gaps fixed, 8 hardware-only, no model approximations (the QEMU branch has no model
of the chip).

Gaps fixed: JTAG register addressing, the processor reset sequence, which source sets which interrupt bit, error
initialisation, graphics write handling, and the clock and time-out registers.

Hardware-only, each needing Orbit firmware, a kernel or a specification:

- Reset values and access directions.
- The firmware's bring-up order, and the processor mode words.
- Byte order and access widths below 64 bits.
- What an access to an unimplemented offset returns, and what the alias addresses do.
- Mask polarity and the status registers' exact function.
- The II registers and any block-transfer format.
- Directory states, ECC codes and memory ordering rules.
- The part number, revisions, errata and board wiring.
