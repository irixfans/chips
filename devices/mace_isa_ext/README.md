# mace_isa_ext

The external ISA space of MACE: the Centronics/EPP parallel port at block offset 0x0, the ECP1284 registers at 0x8000, the two 16550-compatible serial ports at 0x10000 and 0x18000 (mace_uart) and the Dallas calendar clock at 0x20000 (specification table 68, printed page 133). Offsets are from the block base (constant BASE). Each 8-bit register occupies a 256-byte slice, one register per slice. The clock code and Linux address it at byte lane 7 of the slice, the IRIX parallel-port driver at lane 0 (devices/mace/README.md, Byte order). This unit lists the registers the shipped code reaches by constant address, with the access direction the code uses: the specification calls each range read/write and prints no per-register table. The calendar clock register names are the register numbers of the DS1685 header that Linux uses for the same device. Linux binds the part as a DS1685-class clock on a 0x100 step ([Software expectations](#software-expectations)), so the register number is the offset divided by 0x100.

Also known as: O2 external ISA bus, MACE Super I/O window, the O2 parallel port (`lpt0`, `plp`), ECP1284, the TL16PIR552 slices, the DS1687 or Dallas clock, the O2 calendar clock and NVRAM window (`0x1f3a0000`), `0xbf3a0000`.

Source: census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

In the sections below, [mace] is SGI, *MACE I/O ASIC Specification*, chip revision 2.0, July 16, 1996 (printed pages),
and [ti] is Texas Instruments, *TL16PIR552PH data sheet*, SLLS222A (December 1995, revised August 1996), the Super I/O
the specification describes as made by Texas Instruments ([mace] 126). Whether the O2 carries that exact part is not
established; the specification block diagram matches its function (two 16550 UARTs, an IEEE 1284 port, a 22 MHz clock),
and a photograph of the part's package marking on an O2 board would settle it.
Per-register behaviour of the parallel and serial ports is on [the TL16PIR552 page](../tl16pir552/README.md); the clock chip
is on [the DS1685 page](../ds1685/README.md). The specification names the clock a Dallas DS1687, a 12887-class core with
a century calendar, an alarm extended to one month and a silicon serial number, with 242 bytes to 4 KiB of battery-backed
RAM depending on the model fitted (established, [mace] 121).

## Which register each slice is

Parallel block (`0x000`, `0x100`, `0x200`, `0x300`, `0x400`): data (the ECP address FIFO in ECP mode), status, control,
EPP address and EPP data, the PC parallel-port order (established, IRIX's `sys/ecplp.h` control structure gives the
order and the shipped `ecplp.o` touches these slices). ECP block: `0x8000` the ECP data FIFO, or configuration A in
configuration mode; `0x8100` configuration B; `0x8200` extended control (established, same header). Only `0x8200` is
reached by a constant address in shipped code, so the register table lists it alone; the FIFO is filled by DMA. Bit
layouts are on [the TL16PIR552 page](../tl16pir552/README.md#register-contract-established-with-gaps).

Clock: the slice number is the DS1685 register number. Register 14 (`0x20e00`) is the first byte of user RAM. The
firmware keeps a few items there, at offsets from register 14 that IRIX's IP32 header names: a saved UST value at
offset 37 (from register `0x33`), an eight-byte register save area at offset 41 (`0x37` to `0x3e`) and a reset
counter at offset 49 (`0x3f`). The PROM stores the save area and increments the counter at 256-byte spacing
(established, `ip32prom.image`, sha256 `11230c35`, file offsets `0x620` to `0x660` and `0x6f0` to `0x700`).
Registers 15 to `0x3f` have no rows in the register table because the census does not cover the PROM.

## Reset values

- The external devices are held in reset while bit 0 of the ring-base register is set, and the register resets with
  that bit set (established, [mace] 123; see [mace_isa](../mace_isa/README.md#reset-values)). The PROM also sets the
  bit, waits and clears it on every start ([Bring-up sequence](#bring-up-sequence)).
- Parallel and ECP registers, for the TI part ([ti] 43 to 45; inferred for the O2 because the part number is):
  control `0xc0` (initialise output asserted); extended control in mode `000` with its other bits unstated;
  configuration A `0x1f`; configuration B reads `0x0b`, plus bit 6 (`0x40`) while the interrupt line is high; status
  bits 1 and 0 clear, bits 6 to 3 following the input pins. Unknown: the data, EPP and FIFO contents, status bit 7 and
  the extended control register's DMA, service-interrupt and FIFO bits after reset; would be settled by reads on an O2
  before software writes the port.
- The serial ports' reset values are on [mace_uart](../mace_uart/README.md) and the TL16PIR552 page.
- The clock has no reset pin, so MACE reset does not reach it, and it keeps time and RAM on its battery (established
  for the part). At power-up the data sheet sets only DV1 and E32K and leaves the rest, the bank bit included,
  undefined (established, [the DS1685 page](../ds1685/README.md#reset-values)). Every driver selects the bank itself.
  Unknown: the values a new part actually powers up with; would be settled by a power-up read of a part with no
  battery history.

## Bring-up sequence

- Early in every start the PROM writes `0x06` (clear both FIFOs) to the FIFO control register of both UARTs
  (`0xbf390207`, `0xbf398207`), writes `0x400` (channel reset) to the four serial DMA control registers, then writes 1
  to ring base, spins 256 times and writes 0 (established, `ip32prom.image` file offsets `0x768` to `0x7d0`). The
  Super I/O registers are therefore at their reset values when the firmware goes on. No constant parallel-port
  address was found in the PROM by a scan that does find its serial and clock accesses (inferred: the PROM leaves the
  port alone).
- Release of the external reset is ring-base bit 0 (see [mace_isa](../mace_isa/README.md#bring-up-sequence)).
- The serial ports are brought up as described in [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#bring-up-sequence).
- The calendar clock is initialised by the IRIX monitor by switching to register bank 1, changing two extended control
  registers and returning to bank 0; the kernel reads the time through BCD registers (established, see
  [the MACE page](../mace/README.md#calendar-clock-established-sequences-inferred-chip) and
  [the DS1685 page](../ds1685/README.md#year-base-and-century-as-irix-reads-them-ip30-ip32)).

## Interrupts

- Calendar clock alarm: peripheral status bit 8 into CRIME slot 5. Parallel device request: bit 16 (edge-triggered
  pulse from the Super I/O) into slot 4. Serial devices: bits 20 and 26 (established, [mace] 125; see
  [mace_isa](../mace_isa/README.md#interrupts)).
- IRIX wires the power button through the clock's alarm interrupt: the handler tests status bit 8 and bit 7 of clock
  register 12 (established, [the MACE page](../mace/README.md#interrupts-established-mace_intr-setmaceisavector-mace_mask_)).

## DMA and descriptor formats

- The parallel port has a two-context DMA engine in [mace_isa](../mace_isa/README.md#dma-and-descriptor-formats). The
  serial ports use [mace_serial_dma](../mace_serial_dma/README.md). The clock chip has no DMA (established, [mace] 133,
  section 5.4).

## Byte order

- Each 8-bit register spans 256 bytes of the internal view (established, [mace] 133), so every byte lane of a slice is
  that register. Software relies on it: IRIX's clock code, Linux and OpenBSD use byte lane 7 (offset `n + 7`), IRIX's
  parallel driver uses lane 0 ([the MACE page](../mace/README.md#byte-order)), and the IRIX field diagnostic writes the
  control (`0x200`) and extended control (`0x8200`) registers with doubleword stores whose value is in the low byte,
  lane 7, and reads extended control back with a doubleword load (established, `ide.IP32`, stores at `0xa00ca054`,
  `0xa00ca108`, `0xa00ca6f0` and `0xa00ca7c8`, a load at `0xa00ca0c4`).
- The bus is big-endian ([mace] 170).
- The kernel, monitor and PROM accesses in this window are one byte wide (established for the census sites); the
  doubleword accesses above are the exception. Unknown: what the other seven lanes of a doubleword read return, and whether one doubleword access makes
  one device cycle or several; the diagnostic only prints the value. A doubleword read of the extended control
  register on an O2 would settle the first and a logic-analyser trace the second.

## Error behaviour

- The specification defines no bus error, alias rule or read value for a slice in this space that has no register.
  Unknown; no census site touches one, and a read of one on an O2 would settle it. The specification's rule that
  registers repeat to fill their block (printed page 181) is stated for the MACE block map, not for this external
  space, where each device chip decodes its own range (inferred).
- Flash-ROM writes are one byte at a time and are discarded unless the write-enable bit in the miscellaneous control
  register is set (established, [mace] 124 and 133).

## Timing and ordering

- The calendar clock's update cycle and bank switching rules are in [the DS1685 page](../ds1685/README.md#banks-and-the-update-cycle).
- The Super I/O's DMA handshake and the parallel FIFO rules are the TI part's ([ti], and
  [the TL16PIR552 page](../tl16pir552/README.md#register-contract-established-with-gaps)).

## Revision differences

- The MACE 2.0 specification has no revision note for the external ISA space ([mace] 167 lists host-bridge bugs only).
- IRIX's IP32 and MACE headers give one set of addresses in this space for every O2 (established); nothing held shows
  a board-revision variant.
- Unknown: whether the Super I/O part or the clock's RAM size differ between O2 board revisions (the specification
  gives 242 bytes to 4 KiB "depending on model", [mace] 121); would be settled by photographs of several system
  boards.

## Software expectations

- IRIX reaches the clock through `cpu_rtcinit`, `powerintr`, `set_autopoweron`, `read_dallas_nvram`, `rtodc` and
  `wtodc`; the sequences are on [the MACE page](../mace/README.md#calendar-clock-established-sequences-inferred-chip) and
  [the DS1685 page](../ds1685/README.md#year-base-and-century-as-irix-reads-them-ip30-ip32) (established). What the O2
  diagnostics expect of it after the PROM is on
  [the DS1685 page](../ds1685/README.md#what-the-sgi-firmware-and-diagnostics-do).
- IRIX drives the parallel port with `ecplp.o`: modes, DMA contexts, interrupts and the done bits are on
  [the parallel port page](../ecplp/README.md) (established).
- Linux binds the clock as a DS1685-class device at `0x20000` with a 0x100 register step and BCD mode
  (established, `ip32-platform.c`; see [the DS1685 page](../ds1685/README.md#driver-probe-linux-in-order)).
- Linux `parport_ip32` uses a 0x100 step with the ECP registers at `0x8000`. Its FIFO probe expects configuration A to
  report 8-bit words; in test mode it expects EMPTY after entry, FULL after some number of writes, the bytes back in
  order, and the service-interrupt bit to set, with interrupts enabled, both while draining the FIFO and, in reverse
  direction, while filling it. Without these it gives up on the FIFO and DMA (established,
  `drivers/parport/parport_ip32.c` at `db2ddb871435`, `parport_ip32_fifo_supported`).

## Errata and driver workarounds

- IRIX's O2 clock header steps the fourteen time and control registers and the bank 1 offsets by 256 but declares the
  user RAM after register 14 as consecutive bytes, and the kernel's NVRAM routine walks it one byte at a time. A
  register spans 256 bytes ([mace] 133), so that walk reads register 14 again at each step. No held code calls the
  routine (inferred; [MACE coverage](../mace/coverage.md#calendar-clock-user-ram-base-register-and-size-established-the-stride-conflicts-with-the-specification)).
- No workaround for the Super I/O is recorded here, and a Library search found no TI errata for the part
  ([the TL16PIR552 page](../tl16pir552/README.md#errata-and-driver-workarounds)).

## Board wiring

- **Super I/O part.** The manufacturer is established: the specification says the Super I/O is made by Texas Instruments,
  with two 16C550-class serial ports and one IEEE 1284 port (printed page 126). No part number is printed there. The
  public Linux `parport_ip32.c` header names the part TL16PIR552PH and cites a TI product page. That is the driver's
  own statement, so the part number is **inferred**. The IRIX and PROM binaries carry only driver names (`mace_16c550.c`,
  `n16c550`) and no part number (established from strings in `ide.IP32` and the PROM image). The O2 hardware guide's
  parallel connector table (printed page 182) gives no part number; the rest of the guide was not searched. Which part a
  given board carries is **unknown**; a package marking on a photographed O2 system board would settle it.
- **Clock part.** The specification names an external Dallas DS1687 (established, printed page 121). Linux's IP32
  platform code binds it as a DS1685-family clock, NetBSD's `mcclock` driver for the O2 uses the DS1687 register header
  and OpenBSD's `dsrtc` driver reports it as a DS1687 (established as each driver's statement). The serial ports are
  driven as 16550-compatible parts by all three, and the parallel port as a PC-style port by Linux and NetBSD.
- The external space carries the TI Super I/O at offsets 0 to `0x1ffff` and the Dallas clock at `0x20000`; `0x30000`
  is marked for future expansion (established, [mace] 133, table 68). The clock has a decoded range of 256 registers
  ([mace] 133, section 5.4), so at 256 bytes each it spans `0x20000` to `0x2ffff`. The clock chip's alarm output
  connects to the power-on circuit and its interrupt to MACE ([mace] 121 and 133). IRIX's address header names `0x30000` a game-port base
  and no shipped object uses it. Unknown: what an access from `0x28000` to `0x2ffff` returns, past the DS1685's 7-bit
  register numbers, and what one at `0x30000` returns; no census site touches either, and reads on an O2 would settle
  it.
- Parallel connector pinout: IEEE 1284-C, see [mace_isa](../mace_isa/README.md#board-wiring). Serial connector pinout:
  [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#board-wiring).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the space holds a parallel port, UARTs and a clock, with no pixel data |
| algorithms | Not applicable: the window forwards byte accesses to external parts and computes nothing |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d0c628a3c897 on 2026-12-28, against this page and the O2 MACE and clock models in QEMU `sgi-origami`
`9cdc774dee56`: 6 gaps fixed (the header-named slice roles, the firmware's RAM layout, the parallel reset values, the
PROM reset pulse, byte-lane decode and Linux's FIFO probe), no software item open, 6 hardware-only, 6 model
approximations.

Hardware-only:

- Reset values of the data, EPP and FIFO registers, status bit 7 and the extended control DMA, service and FIFO bits.
- What a new clock part powers up with.
- What a doubleword access returns in the other lanes, and how many device cycles it makes.
- Reads of slices with no register, `0x28000` to `0x2ffff` and `0x30000`.
- The Super I/O part number and any difference between board revisions.
- The clock's RAM size on a given board.

Model approximations (`sgi-mace`, `ds1685`):

- The parallel and clock regions take byte accesses only, so the diagnostic's doubleword accesses to `0x200` and
  `0x8200` are refused (read from the region definitions; not run).
- The service-interrupt bit is raised from FIFO level only in FIFO and ECP modes, not in test mode, so Linux's FIFO
  probe should fail (read from the code; not run).
- Extended control resets to 0 and configuration B bit 6 reads 0.
- Slices past `0x8300` and `0x28000` read 0 and log.
- Status reads `0xd8` with a character backend and `0x78` without; EPP address and ECP address bytes are dropped.
- Clock power-up values are chosen: time from the host, VRT and VRT2 set, BCD and 24-hour.
