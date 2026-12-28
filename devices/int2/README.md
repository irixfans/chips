# INT2: the Indigo interrupt controller and 8254 timer block

INT2 gathers the Indigo's local interrupt sources into two CPU interrupt lines, holds a five-bit control port and carries an
8254 timer used for the scheduler clock. It is the first-generation part of a family: the Indy and Indigo2 have INT2 and INT3
parts behind the HPC3 with different bit layouts (below). This page covers the Indigo, both the R3000 board (IP12) and the
R4000 board (IP20). The register offsets, bit meanings, grades and `ro`/`w1c` masks are in
[`registers.toml`](registers.toml); the generated reference is `registers.md`. The routing table of which device drives which bit is
[platforms/ip20/interrupts.md](../../platforms/ip20/interrupts.md). This page holds what the register file cannot say.

Also searched as: INT2, INT2 gate array, U53, `LIO0`, `LIO1`, timer acknowledge, Indigo interrupt controller, IP20 interrupt controller, local interrupt registers, `LIO_0_ISR`, `LIO_1_ISR`, `PORT_CONFIG`, `PCON_*`, 8254 timer, programmable interval timer, scheduler clock, `setlclvector`, `VECTOR_*`.

Labels follow [AGENTS.md](../../AGENTS.md). No INT2 specification is held. The R3000 board's schematic gives its pins and wiring; register behaviour is what shipped software, public headers and drivers do or assume. Nothing was measured on hardware.

## Sources

- **IRIX 6.5 IP20 boot objects** (base media, `usr/cpu/sysgen/IP20boot/`): `kernel.o` (interrupt dispatch, vector registration, clock
  routines), `sduart.a` (`zduart.o`), `gr2.a`, `lg1.a`, `io.a` (`vdma.o`), `wd93.o`, `hpcplp.o`, `if_ec2.o`. Addresses below are
  `.text` offsets in the object as linked for relocation; they are stable for that object.
- **PROM 070-8116-004**, SGI Version 4.0.5D Rev A IP20, Aug 19 1992 (sha256 `e6e1f1ed...ba97f82f`), addresses in the `0xbfc00000` window.
  The 4.0.5G image (070-8116-005, sha256 `ae35c097...`) is held in the Library too, and both images were disassembled and scanned for every constant-address access to the INT2 window (a `lui`/`ori` pair on the `0xbfb8` base, then a byte load or store). Addresses below say which image they come from; the two images' accesses agree site by site (the two differences are in "Bring-up, errors and workarounds" and the vertical-blanking section).
- **Shipped header** `usr/include/sys/IP20.h` (revision 1.50) for names, addresses and bit masks.
- **NetBSD sgimips** `sys/arch/sgimips/dev/int2reg.h` and `int.c` (the offsets, the Indy-generation names, and the claim of a 1 MHz
  master clock); **Linux** `arch/mips/include/asm/sgi/ioc.h` (`struct sgint_regs`, the 8254 control word, the INT3 layout).
- **HP-1 schematic 032-8044-003 revision C**, SGI, the R3000 Indigo's CPU board (sha256 `cc19bd32...199703a`): sheet 13 (HPC1), 17 and 18 (serial), 19 (clocks), 21 (INT2), 22 and 23 (graphics registers and backplane), 25 (PAL and reset), 27 (pull resistors). The R4000 board's drawing is not held, so what follows from it is **inferred** for IP20.
- **IRIX 6.5.22 IP20 kernel** (`unix.IP20`, with symbols): every constant-address access to the INT2 window.
- **Intel 8254 data sheet**, order 231164-005, September 1993 (public). INT2 holds the timer inside the gate array, so the data sheet describes what it is compatible with and not the array itself: a fact taken from it alone is **inferred**.

## Register window (established)

INT2 sits at physical `0x1fb801c0`, 64 bytes, inside the `0x1fb80000` block that the HPC1 decodes (the placement behind HPC1 is inferred from the addresses; no document states it). Every register is one byte
on a 4-byte stride in the least significant byte lane, so a big-endian CPU addresses local 0 status at `0x1fb801c3` and a
little-endian CPU at `0x1fb801c0` (header `LIO_0_ISR_ADDR`, both byte orders). The PROM and the IRIX kernel use the big-endian addresses.
The kernel always accesses INT2 with byte loads and stores (`lbu`/`sb` throughout `kernel.o`); no shipped code uses a wider
access. The PROM's one exception is that it writes the first 8254 counter at `+0x30` (lane 0) rather than `+0x33`; see "8254" below.

| Offset (BE) | Name | Access | Role |
|---|---|---|---|
| `0x03` | local 0 status | r | raw level of eight sources |
| `0x07` | local 0 mask | rw | enable per source |
| `0x0b` | local 1 status | r | raw level of eight sources |
| `0x0f` | local 1 mask | rw | enable per source |
| `0x13` | VME status | r | VME request levels; bit 0 is also the graphics slot's vertical-blanking status, high during blanking ([below](#vertical-blanking-status-in-vme-status-bit-0-established)) |
| `0x17` | VME 0 mask | rw | per-level enable ORed into local 0 bit 7 (inferred, [below](#vertical-blanking-status-in-vme-status-bit-0-established)) |
| `0x1b` | VME 1 mask | rw | the same for local 1 bit 3 (inferred) |
| `0x1f` | port config | rw | five bits: serial port select, retrace latch, power |
| `0x23` | timer acknowledge | w | write-1 strobe per timer interrupt |
| `0x27` | error status | unknown | NetBSD's Indy-generation name. No constant-address access to it in either PROM image (4.0.5D and 4.0.5G) or the 6.5 IP20 `kernel.o` (scans of every `lui`/`ori` pair on the `0xbfb8` base; indirect accesses not enumerated), nor in the 6.5.22 `unix.IP20`, and no Indigo header names it: unused by software (**inferred**). What the slot returns is unknown; a read on a board would settle it |
| `0x33`,`0x37`,`0x3b`,`0x3f` | 8254 counters 0 to 2 and control | rw / w | the timer block |

INT2 has four address inputs, driven by the HPC1 (sheets 13 and 21, **established** for the R3000 board). They can only select one of sixteen four-byte slots, so INT2 cannot tell byte lanes apart (**inferred**: the slot number follows from the offsets). What the HPC1 does with a byte on lanes 0 to 2 (whether it strobes INT2, and what data it passes) is **unknown**; the HPC1 gate-array description or a read on a board would settle it. The data path is eight bits (sheet 13); what a wider access does is **unknown** for the same reason. No shipped code makes one.

## Pins and what they reach

From sheet 21 (**established** wiring, R3000 board). The register bit each pin lands in is **inferred** from the net name and what software does with that bit; INT2's logic is not drawn.

| INT2 pin | Net | Register bit |
|---|---|---|
| `LED0` | `SCC.CLK.SEL` | port config bit 0 |
| `LED1`, `LED2` | `SER0.SEL`, `SER1.SEL` | port config bits 1 and 2 |
| `LED3` | `CLR.RETRACE-`, to the PAL | port config bit 3 |
| `POWEROFF` | `P.OFF-`, inverted onto the backplane's `POWEROFF` | port config bit 4 |
| `GIOINT0`, `GIOINT1` | `GIO.INT0-`, `GIO.INT1-` | local 0 bits 0 and 6 |
| `FIFO.GR1` | `GFX.FIFOFULL-` | local 0 bit 0's hidden FIFO-full latch |
| `GE.GR2` | `GFX.INT-` | unknown (local 0 bit 6 is the header's "geometry engine" bit) |
| `PIOINT`, `SCSIINT`, `ENETINT` | parallel, SCSI, Ethernet | local 0 bits 1, 2, 3 |
| `FLOPPYINT` | `CPU.INTG`, from PIC1 | local 0 bit 4, graphics DMA done |
| `DUART0`, `DUART1`, `DUART2` | the two SCC interrupts; the third tied inactive | local 0 bit 5 |
| `DSPINT` | `HPC.CPU.INT-` | local 1 bit 4 |
| `GIOINT3`, `GIOINT4` | `POWER.FAIL-`, `VID.VSYNC` | local 1 bits 5 and 6 |
| `GIOINT5`, `RETRACE` | `GIO.INT2-`, `VERT.RETRACE-` from the PAL | local 1 bit 7 |
| `VERTSTAT` | `GFX.VERT.STAT-` | VME status bit 0 |
| `VME1` to `VME7` | all tied to ground | VME status bits 1 to 7 |
| `FPUINT`, `CPUIR5` | FPU and PIC1 error lines | none; passed to the CPU |
| `GIOINT2` | tied inactive | unknown |
| `RESET`, `CS` | `GIO.RESET-`; tied to ground | none |
| `ECLK` | `CLK.10`, a 40 MHz oscillator divided by four | the timer's clock source (inferred) |
| `CPUCLK` | `CPU.CLK5` | none |
| `CPURST` | to the PAL that makes `CPU.RESET-` | unknown |
| `RESVD`, `IGNPAR`, data lines | strap resistors (sheet 27) | unknown |

## Status and mask behaviour

A status bit reads 1 while its source asserts, although most source pins are active low (**inferred**: the handlers take a set bit as pending).

**Status registers: documented read-only, and a masked source still shows in them (inferred); the effect of a write is unknown.** The shipped
header marks both status bytes "(b,ro)", byte-wide and read-only (source: `sys/IP20.h`, the `LIO_0_ISR_ADDR` and `LIO_1_ISR_ADDR` lines).
The reading that a masked source still shows rests on four things. IRIX computes `status AND mask` itself (the 6.5 `IP20boot/kernel.o` local 0 handler at `.text` +0x28c8,
local 1 at +0x2a1c, each reading the status and mask bytes and ANDing them; source: the IP20 kernel board code, `lcl0_intr` and `lcl1_intr`), which a status that the part masks would not need. The
interrupt-mask diagnostic (the standalone diagnostic source's INT2 mask test) writes both masks to zero and then requires no pending
bit except the GIO ones, which its comments say may float: a floating input shows in status with the mask clear. The PROM tolerates some set
status bits with both masks zero (4.0.5D `0xbfc03824`, 4.0.5G `0xbfc03908`): it reports an error only when local 0 bits 1 to 5 or 7, or local 1 bits 0, 2, 3 or 4, are set, so local 0 bits 0 and 6 and local 1 bits 1, 5, 6 and 7 may read set. And the Entry board's FIFO handler (`lg1.a` `lightFIFO`, +0x0 of `light.o`) clears local 0
mask bit 0 and then polls local 0 status bit 0 until it falls, which only waits for something if a masked source shows (and if the Entry board drives the GIO line rather than the FIFO-full pin). None of the four
proves it (a masked status would also pass the PROM's check), so the reading stays **inferred**. One
exception is recorded in the IRIX kernel source: the handler for local 0 notes that INT2 does not show the FIFO-full (GIO line 0) condition in
the status register although it latches the condition internally, where only masking it clears it, and treats an interrupt whose
`status AND mask` is zero as FIFO full (`lcl0_intr`, the IP20 kernel board code). So **for local 0 bit 0 the output can be asserted while its status
bit reads 0**; the other bits' behaviour is only inferred.

The schematic separates the two causes: `GFX.FIFOFULL-` and `GIO.INT0-` arrive on different pins. So a GIO board's line 0 shows in status bit 0 and the graphics FIFO-full input is the hidden one (**inferred**; which of the two each graphics board drives is not traced). The hidden condition is latched and cleared by masking, as the kernel says: a model should set a latch when FIFO-full asserts, clear it while mask bit 0 is clear, and OR it into local 0. Whether a still-asserted source sets the latch again when the mask is set is **unknown**; a read on a board, or INT2's logic description, would settle it.

Shipped code does write local 0 status once: the IRIX 5.3 `lg1.a` member `lightInitInfo` reads the byte at `0x1fb801c3` after its graphics-DMA
self-test and writes it back with bit 4 cleared, at its +0x258 to +0x270 (established, from the binary; the newport repository's
`platforms/lg1/prototype-hp2-warning.md` at 5330c10 records it; the same routine then clears the MC's DMA cause register). The header calls the
register read-only and nothing else writes it, so what the hardware does with the write is **unknown**: it may be ignored or it may clear a latched
bit 4. The routine then clears the cause in the MC, which drops the source, so a model that ignores the write behaves the same for this code (**inferred**). Shipped code reads status repeatedly and expects the source bits to stay
(the PROM polls local 0 bit 5 for serial input, `Gr2PixelDma` in the kernel polls local 0), so a model's status reads should change nothing (**inferred**). Whether a read clears a hidden latch is **unknown**; a read on a board would settle it.

**Mask registers are read/write bytes (established); that all eight bits are plain latches is inferred.** `setlclvector` sets and clears single mask bits with a read-modify-write (`|=` and `&= ~`), so IRIX expects a read to return what was written; no code or measurement shows an unimplemented or forced bit. A qtest can write and read `0xaa`
and `0x55` to each. INT2's `RESET` pin is the board's `GIO.RESET-` (sheet 21). Power-on value: inferred zero; IRIX zeroes all of them in `mlreset` (`0x2258..0x22fc`) and the PROM's
INT2 initialiser at `0xbfc008f8` also zeroes all four before anything enables a source, so nothing depends on a reset value.

**The MC's interrupt enable.** On the R4000 boards INT2's six outputs go to the MC, which writes them to the CPU only while `cpuctrl0` `int_en` is set ([MC short answers](../mc/README.md#short-answers-indigo-indy-and-indigo2)). The enable gates delivery, not INT2's registers: status keeps showing masked sources either way (**inferred**, as above).

**Output lines.** Local 0 asserts its CPU interrupt while any bit of `status & mask` (local 0) is set, or while the latched FIFO-full condition of bit 0 is unmasked (it does not show in status, above); local 1 asserts while any bit of `status & mask` (local 1) is set. The outputs
follow the sources: the CPU line falls when the device drops its request (inferred: every driver acknowledges in its own device, the PROM's
polled-serial loop sees the bit fall without touching INT2, and the one shipped write to a local status register, which clears bit 4 in the Entry
board's setup, is followed by an acknowledge in the MC; its own effect is unknown). The IRIX dispatchers take one
snapshot of `status AND mask`, serve it from the highest bit down, and return to the CPU-level loop, which re-reads Cause. Which register clears each
source is in the routing table.

## Which CPU interrupt each output drives

IP20 (R4000 board), **established** by the kernel's CPU-level dispatch table (`kernel.o .data+0x38`, 16-byte records indexed by the
highest set Cause pending bit, plus the lookup tables at `.data+0x340`) and the `intr` routine at `0x2740`:

| INT2 output | Cause bit | R4000 name | IRIX handler |
|---|---|---|---|
| local 0 (`status & mask`) | 10 (`CAUSE_IP3`) | IP2 / Int0 | local 0 dispatcher at `0x28c8` |
| local 1 | 11 | IP3 / Int1 | local 1 dispatcher at `0x2a1c` |
| 8254 counter 0 | 12 | IP4 / Int2 | `clock()` (`os/clock.o`) |
| 8254 counter 1 | 13 | IP5 / Int3 | fast clock |
| bus error | 14 | IP6 / Int4 | `buserror_intr` (`os/trap.o`) |
| (R4000 count/compare, internal) | 15 | IP7 / Int5 | wrapper at `0x2d30`, which calls `clr_r4kcount_intr` (`0xeebc`, writes CP0 Compare) |

The shipped header names the Cause bits `CAUSE_IP3` to `CAUSE_IP8` (bit 10 to bit 15) in its own level numbering; the R4000 manual
numbers the same bits IP2 to IP7. Cause bit 14 is bound to the bus-error handler by the dispatch table (established). No INT2 register shows a bus-error
status, and the source of the signal is not in INT2 (inferred: the MC reports the error); it belongs on the MC page.

IP12 (R3000 board), **established** from the IRIX 5.3 IP12 kernel's dispatch table (`kernel.o .data+0x70`): software interrupts on Cause bits 8 and 9, INT0 (bit 10) the R3010 FPU (`fp_intr`), INT1 local 0, INT2 local 1,
INT3 8254 counter 0 (`clock`), INT4 counter 1 (`ackkgclock`) and INT5 (bit 15) the PIC1's error line (`buserror_intr`). NetBSD's `int.c` agrees. The R4000 FPU raises its exception internally, so IP20 has no FPU line. The wiring behind
these (the FPU's `FPINT` and PIC1's `CPU.PIC.INT` are INT2 inputs) is on [the IP12 platform page](../../platforms/ip12/README.md#interrupts). The FPU line is a pure pass-through as far as software goes: the kernel never reads or writes an INT2 register for it, `fp_intr` is reached only from Cause bit 10, and INT2 has no status or mask bit for it (the FPU line reaches CPU INT0 through a PAL beside INT2, which the schematic shows; the PAL's equation is inferred, see that page). The dispatch table is at `.data+0x60` with the first record at `+0x70`.

**Local 1 bit 4, the DSP interrupt.** The HP1 audio DSP's interrupt enters INT2 as local 1 bit 4 (header `LIO_DSP`, vector 12 `VECTOR_DSP`), raised by the HPC1's DSP interrupt block ([`+0x1a0` and `+0x1a4`](../hpc1/README.md#dsp-audio-interface)), on both Indigo boards (**established**).

**Local 1 bit 1, the case interlock (IP12) or GR1 mode (IP20).** The PROM sets `cpuctrl` bit 8 (GR2 GIO mode) when this bit reads 0, so a clear bit means GR2 mode and a set bit means GR1 mode or, on the Indigo, the case-interlock switch open; no other IRIX 5.3 code tests it (established for the PROM's use, [IP12 page](../../platforms/ip12/README.md#interrupts)). Unknown: which board pin or line produces the bit (no INT2 input on the HP-1 schematic carries a case switch or GR1-mode signal, only an option-resistor bank on the INT2 data lines looks strap-like), its level on a shipped Indigo and whether INT2 inverts it; it would be settled by a parts list or a read of the bit on a real R3000 Indigo.

## Vector registration in the IP20 kernel (established)

`setlclvector(vector, handler, arg)` (`kernel.o 0x23a0`) takes a vector 0 to 15 (the header's `VECTOR_*` numbers): vector `n` is
local register `n / 8`, bit `n % 8`. A non-null handler is stored in a 32-byte record per source and the mask bit is set at the
splhintr level followed by a bus flush; a null handler stores the default "stray" handler and clears the mask bit. `lclvec_init` (`0x20dc`)
preloads every record with that default. Sources with no handler print "stray local N interrupt" (strings at `kernel.o .rodata+0xe0`).

Registrations found by relocation in the shipped objects: SCSI vector 2 (`wd93_init`, `wd93intr`), Ethernet vector 3 (`if_ec2.o`
`integral_ecintr`), serial vector 5 (`zduart.o du_init`, `du_poll`), parallel (`hpcplp.o`), graphics DMA done vector 4 (`vdma.o MCIntClr`
passes a null handler, which disables the source and zeroes MC `+0x164`), and AC fail vector 13 (`mlreset` at `0x2268`, handler `0x2dc0`, which resets
the SCSI buses and prints "Power failure detected"). GIO interrupts are registered through `setgiovector(line, slot, fn, arg)` (`0x2528`): `line` 0 to 2 is the GIO bus interrupt line
(`GIO_INTERRUPT_0..2`) and `slot` 0 to 2 is the board slot (`GIO_SLOT_0`, `GIO_SLOT_1`, `GIO_SLOT_GFX`); the order is read from the out-of-range
messages at `kernel.o .rodata+0x90` ("vector") and `+0xb8` ("slot"). The three lines map to three INT2 bits and each INT2 bit is shared by
every slot: line 0 is local 0 bit 0, line 1 is local 0 bit 6, line 2 is local 1 bit 7. The function stores `(fn, arg)` at `(3 * slot + line) * 8`
bytes in a table and, the first time any slot uses a line, registers one shared handler for it (`0x2b3c`, `0x2bd8`, `0x2c84`), which walks
slots 0, 1 and 2 for that line and calls every registered handler (the line stays shared; INT2 cannot tell the slots apart). Both graphics
families register in the graphics slot: GR2 (`gr2.o gr2_init`) and Entry/LG1 (`light.o lg1_init`) put their FIFO handler on line 0 and their
retrace handler on line 2; the GIO Ethernet driver (`if_ec2.o ec_init`) uses line 1.

## The control port at `0x1f` (partly software expectation)

The header names this register PORT_CONFIG: LEDs and serial port configuration, five bits. Observed use, all byte accesses by
read-modify-write:

- **Bit 3, vertical-retrace latch (established).** The graphics retrace handlers (`gr2.o gr2_retr_intr` at `0xa0`, `Gr2RetraceInterrupt` at `0xf4`)
  clear bit 3, flush the bus, and set it again. The pulse acknowledges the retrace interrupt on local 1 bit 7. Between retraces the bit is
  left set, and the header names it "disable/enable vert. retrace intr." A qtest should check that the pulse drops local 1 bit 7.
  On the Indy the Express driver does the same pulse on bit 0 of the IOC2 general-control word at `0x1fbd984c`; the sequences, the per-slot masks and the Newport case are on [the graphics reset and retrace latch page](../../platforms/ip22/graphics-reset-and-retrace-latch.md).
- **Bits 1 and 2, serial port mode (established).** The IRIX serial driver sets both at attach to "disable RS-422 compatibility mode", and its RS-422 control request sets or clears them per port: set means RS-422 off (RS-232 signalling), clear means RS-422 on, with the SCC's RTS line asserted or deasserted to match. The header calls them RTS/TX+ of the two ports (`PCON_SER0RTS`, `PCON_SER1RTS`). The 6.5.7 source never uses the header's `LED_HEART`, `LED_IDLE` or `LED_GFX` names on this board: the heartbeat and console LEDs are driven through the HPC1 aux byte bit 0 at `0x1fb801bf` and the SCC RTS line of the keyboard port (green or amber on the Hollywood board's LED), not through this register. The PROM start-up code sets both bits with bit 4.
- **Bit 4, power.** The bit drives INT2's `POWEROFF` pin, whose net `P.OFF-` goes through an open-collector inverter (U75) to the backplane's `POWEROFF` line (sheets 21 and 23, **established** wiring). The PROM start-up code writes bits 1, 2 and 4 together (`0x16` at `0xbfc00930`) and the machine stays on, and no IP20 kernel access clears the bit, so set keeps the supply on. That clearing it turns the supply off is **inferred** from the header's "Power off" and the net's active-low name. The 6.5.7 source's `cpu_powerdown` is for the later Indy-class boards only; IP20 takes AC fail as a warning. The Indy's power switch is a different path (local 1 bit 1).
- **Bit 0.** The bit drives `SCC.CLK.SEL` (**inferred** from the net name and the header's `PCON_SERTCLK`, "external clock on for port 0"). That net gates the board's 3.672 MHz serial clock onto port 0's `RTxC` and enables the receiver for the connector's clock input (sheets 17 to 19), so set selects the external clock (**inferred**). The header's other name, `PCON_PARITY`, is for the R4000 board; no shipped R4000 code touches the bit, and its role there is **unknown** (the IP20 board schematic would settle it). The R3000-board kernel sets it on one board revision ([IP12 page](../../platforms/ip12/README.md#interrupts)).

The port bits' power-on values are **unknown**; the PROM writes the register before anything depends on it. A read of the port on a board before that write would settle them.

NetBSD names this offset the map polarity register and Linux the VME polarity register for the Indy generation; no Indigo code treats it that way, and the bytes at `0x13` to `0x1f` are the VME block plus this port here.

## Vertical-blanking status in VME status bit 0 (established)

Bit 0 of the VME status byte (`0x1fb801d3`) is the graphics slot's live vertical status, INT2's `VERTSTAT` input. **It reads 1 while the picture is in vertical blanking and 0
while lines are being scanned out.** Three independent software uses agree:

- The Express (GR2) power-on test waits for the bit to read 0 and then for it to read 1, and a comment on the
  second loop saying it waits for vertical blanking to begin before it touches the XMAP5 colour tables; the VDMA diagnostics that read the XMAP colour table wait for 1 under a comment saying they
  wait for the vertical blanking state (`[source]` the standalone diagnostic source: the GR2 power-on test's `chk_xmap_regs`, the GR2 start/stop test
  and the GR2 skip-byte test). The header comment on the bit (`sys/IP20.h` `VRSTAT_MASK`, which calls it a "no interrupt" status) does not say which level is blanking; the diagnostics do.
- The IRIX 5.3 kernel's retrace handler (`[binary]` `IP20boot/gr2.a`, `gr2_retrace.o`, `Gr2RetraceHandler` `0x100000dc` to `0x10000104`) reads the bit and,
  while it reads 0, waits one microsecond and reads again, at most ten times; it then carries on whatever the bit says. It runs this at the head of a
  retrace interrupt, before it rewrites XMAP5 mode words. So the 0-to-1 edge of this bit and the latch in local 1 bit 7 arrive together (inferred: the
  handler would otherwise burn 10 microseconds every frame).
- The 4.0.5D PROM waits for the bit before its XMAP5 setup, with a bound (`[binary]` `0xbfc0ea9c`, taken when its second argument is 1; loop `0xbfc0ead0` to
  `0xbfc0eaf0`: at most 20000 polls with the delay routine `0xbfc0a9cc` called with 1 in between) and carries on when the bound runs out. The 4.0.5G PROM's
  Express power-on test (`0xbfc0687c`, which prints "GR2:  XMAP test ..." and has no counterpart text in 4.0.5D) has **no bound**: five times (pairs of loops at `0xbfc068f4` and `0xbfc06908`, `0xbfc06a24` and `0xbfc06a38`, `0xbfc06b68` and `0xbfc06b7c`, `0xbfc06c7c` and `0xbfc06c90`, `0xbfc06ec0` and `0xbfc06ed4`) it spins until the bit reads 0,
  then until it reads 1, and hangs if the bit never changes. These ten reads and the one bounded 4.0.5D poll are the only constant-address reads of `0x1fb801d3` in either image.

How long it stays high: the blanking interval of the frame. The Express 60 Hz timing file has 1065 lines a frame, 41 of them outside the 1024-line picture, and the 72 Hz file 1064 and 40 (our gr2 repository 31689dc, `devices/vc1-express`, frame table and line programs). So blanking is about 0.64 ms at 60 Hz (**inferred**: it takes the bit to cover exactly the non-picture lines).

The other VME status bits are request levels 1 to 7 (**inferred** from the header names). The R3000 board ties all seven inputs to ground, so no VME interrupt exists there (**established**, sheet 21). The IP20 kernel's `iointr_at_cpu` sets bit `level` of VME mask 0 (`0x1fb801d7`), so each mask bit enables one level (**inferred**). The Indy generation ORs map status AND map mask into local 0 bit 7 (Linux `ip22-int.c`); the Indigo's two masks are taken to work the same way: local 0 bit 7 is any of status bits 7:1 ANDed with VME mask 0, and local 1 bit 3 the same with VME mask 1 (**inferred**; bit 0 is left out because the header calls it "no interrupt"). A board with VME interrupts would settle it.

The Entry (LG1) does not use it: no load of `0x1fb801d3` appears in the IRIX 5.3 `lg1.a` or `kernel.o` (the same search finds the Express handler), and in
both PROMs only the Express routines above read it. Whether the Entry board drives the line is **unknown** (its schematic, or a read on a board, would settle it); the retrace latch in local 1 bit 7 is the same
GIO line 2 the Entry's retrace handler uses. The CPU board pulls the backplane's status line up and INT2's input is active low (sheets 21 and 22), so with nothing driving it the bit should read 0 (**inferred**, taking INT2 to invert this input as it does the interrupt inputs).

**What the model must do (inferred from the above).** Express board: raise the bit at the start of vertical blanking together with the local 1 bit 7
latch and drop it at the end, in virtual time, so that a PROM spinning in a tight loop sees 0 then 1 every frame. A model that holds the bit at 1 passes the
bounded 4.0.5D wait and hangs the 4.0.5G test at `0xbfc068f4`. The latch itself is not in INT2 on the R3000 board: a PAL16R6 (U69, sheet 25) takes the graphics board's `GFX.VERT.INT-` and INT2's `CLR.RETRACE-` and drives `VERT.RETRACE-` back into INT2 (**established** wiring). Holding the latch clear while port bit 3 is 0 fits an active-low clear (**inferred**). Whether the PAL sets on an edge or a level is **unknown**; its fuse map would settle it. A qtest can read the byte across two frame times and see both levels, and check that the
local 1 bit 7 latch sets at the 0-to-1 edge and clears only on the port register pulse. Entry board: no shipped software depends on the bit.

## 8254 timer block (established)

**The IRIX kernel and the PROM drive the timer as an Intel 8254, with counter 0 and counter 1 raising CPU interrupts and counter 2 as a divider** (established). On the R3000 board it is inside the INT2 gate array: there is no separate timer chip, and INT2 has no timer clock, gate or output pins (sheet 21). NetBSD uses it for the clock on IP12 but not IP20 (it reads the R4000 CP0 count instead), which is why the NetBSD page
lists IP20 and IP22 without 8254 use; the shipped kernel for IP20 does use it.

Kernel clock set-up (`startrtclock`, `kernel.o 0x7544`, in `spl7`): control `0x34` (counter 0, LSB then MSB, mode 2), counter 0 loaded
with `50`; control `0xb4` (counter 2, same mode), counter 2 loaded with `200`. `stopclocks` (`0x75ec`) writes control `0x32`, `0x72`, `0xb2` (modes 1)
and acknowledges both timers. The fast clock (`startkgclock` at `0x7714`, `slowkgclock` at `0x7914`) loads counter 1 with `5000 / fasthz`
under control `0x74` and stops it with count zero. The PROM's delay routine at `0xbfc2ca70` programs counter 2 with control `0xb4` and count
`10000` (`0x2710`) and reads it after a latch command (`0x80`); it returns the ticks that elapsed during a fixed 512-iteration loop, so it calibrates a delay loop (the count of 10000 is a window, not evidence of the input rate); the PROM's INT2 init
(4.0.5D `0xbfc00940`) writes `0x02`, `0x42`, `0x42` to `+0x30` and `0x03` to the acknowledge register at `+0x23`; the 4.0.5G init (`0xbfc00938` to `0xbfc0095c`) writes the same three bytes to `+0x3f` and the same `3` to `+0x23`.

**The R3000-board PROM's use (read 2026-11-27, [IP12 page](../../platforms/ip12/README.md#prom-delay-calibration-and-the-divisor-at-0x3809d4)).** The R3000-board PROM has the same measurement: it times a 1026-instruction ROM loop against counter 2 (control `0xb4`, count `0x2710`, latch `0x80`, two data reads low then high, then control `0xb8`; Rev C `0xbfc2c558`) and turns the elapsed count `v` into the delay constant it keeps at physical `0x3809d4`, `2 * floor(6600 * v / 68608)`. A `v` of 10 or less makes that constant zero and the PROM's next microsecond delay divides by it and traps. The three bytes to `+0x30` are in Rev C at `0xbfc005e8`, `0xbfc005f0` and `0xbfc005f8` (INT2 init `0xbfc0059c`) and in Rev D and 070-8086-002; the PROM never programs counters 0 or 1. A model needs counter 2 to count down from 10000 in step with guest instructions, and to latch on `0x80` and return the count low byte first; a count read above 10000 makes the PROM repeat the measurement forever.

**Clock rate (inferred).** The kernel divides counter 2 by 200 and treats 5000 as a rate (`5000 / fasthz`), so counter 2's output is 5 kHz and the
input is 1 MHz if counter 2 feeds counters 0 and 1 (NetBSD `int.c`, `int_8254_cal`: "Timer2 clocks timer0 and timer1", programmed that way on IP12); counter 0's divisor of 50 then ticks at 100 Hz. NetBSD and Linux both state a 1 MHz clock ("unlike in PCs it's clocked at exactly
1 MHz"). The board clocks INT2's `ECLK` from a 10 MHz net (sheet 19), so the array divides it by ten (**inferred**). Counter 0 gives `HZ = 100` on IP20 (inferred from the two constants).

**Acknowledge.** `ackrtclock` (`0x76c4`) writes `1` to `+0x23` after a bus flush; `ackkgclock` (`0x76ec`) writes `2`. The header calls the register "clear timer
2 bits (ws)", a typo for timers 0 and 1: its macros are `ACK_TIMER0 0x1`, `ACK_TIMER1 0x2`. It is a strobe, not a mask: writing a bit clears that timer's
pending interrupt; writing zero bits changes nothing. Reading the register is not done by any shipped code.

**Interrupt behaviour.** The interrupt is raised by the counter output going high (rate-generator output of mode 2) and held until acknowledged;
the CPU line stays asserted until the strobe, which is why every handler's first act is to acknowledge. The model should latch the rising edge of
the output per timer and clear on the strobe. Whether the output edge or level is latched is unknown; the shipped code is consistent with either. Would be settled by the INT2 gate-array description, or by holding a timer in a state where its output stays high past the acknowledge strobe on a board and reading local status.
NetBSD's note says "int2 doesn't like counting down from one, but two works", so a counter loaded with 1 should not be assumed to produce an edge.

Where the shipped code is silent, the data sheet says what a part compatible with the 8254 does (all **inferred**):

- **Gates.** They are internal to INT2. The kernel stops a counter by putting it in mode 1, which waits for a rising gate edge, so none comes; its running counters are in mode 2, which needs the gate high. So the gates sit high.
- **Count of 1.** Illegal in modes 2 and 3 (minimum 2). NetBSD saw the same.
- **Unprogrammed counter.** Mode, count and output are undefined after power-up, so a read returns no defined value. No shipped code reads a counter before programming it, and only counter 2 is ever read.
- **Control word read.** The part does not drive the bus. No shipped code reads it or the acknowledge register (the 6.5.22 `unix.IP20` scan).

What these reads return on the machine is **unknown**; a read on a board would settle it.

## INT2 and INT3

The Indy and Indigo2 replace the Indigo's INT2 with one in the IOC family reached through HPC3's peripheral bus; NetBSD puts the Indigo2 part at `0x1fbd9000` and the Indy part at `0x1fbd9880` and calls both INT2. Linux `struct sgint_regs` gives the layout those parts share: local 0 and local 1 status and mask at
the same byte offsets (`+3`, `+7`, `+0xb`, `+0xf`) as the Indigo, then a VME status and two mask registers, a polarity register, the timer clear,
an error status ("reserved on INT2") and the 8254 at `+0x33` onward. The source bits differ: on those parts local 0 is FIFO full, SCSI 0, SCSI 1,
Ethernet, graphics DMA, parallel port, second HPC, and an LIO2 line; local 1 is ISDN, power, ISDN, LIO3, HPC3, AC fail, video and GIO2. The two
tables differ at bits 1, 2, 5 and 6 of local 0 and at bits 0, 1, 2 and 4 of local 1. Local 0 bit 0 (FIFO), 3 (Ethernet) and 4 (graphics DMA) and local 1 bits 5, 6 and 7
(AC fail, video, GIO 2) carry the same names, and local 0 bit 7 (the LIO2 line) and local 1 bit 3 (LIO3) are the outputs of the two mappable-interrupt groups on both (IRIX header, NetBSD `int.c`), so the Indigo still cannot reuse an Indy table. Neither the Indy's mappable interrupts nor the power-button
interrupt exist on the Indigo; the Indigo's `0x13` to `0x1f` are the VME block and the port register.

### Serial controller interrupt on the Indy and Indigo2 (IP22, IP24)

The Z85C30's interrupt output is mappable interrupt 0, bit 5. The path is: map status `+0x13` bit 5 (Linux `vmeistat`, NetBSD `INT2_MAP_STATUS`),
enabled by map mask 0 `+0x17` bit 5 (Linux `cmeimask0`), ORed into local 0 status `+3` bit 7, enabled by local 0 mask `+7` bit 7, and from local 0 to
R4000 IP2 (Cause bit 10). With the block at `0x1fbd9880` those are status `0x1fbd9893`, map mask `0x1fbd9897`, local 0 status `0x1fbd9883`, local 0 mask
`0x1fbd9887`. The chip's registers are at `0x1fbd9830` (see [the Z85C30 page](../z85c30/README.md#indy-and-indigo2-ip22-and-ip24)).

| Fact | Grade (QEMU rating) | Source |
|---|---|---|
| Serial is map-0 bit 5; Linux numbers it `SGINT_LOCAL2 + 5` and enables it by setting `cmeimask0` bit 5 and local 0 mask bit 7 | software expectation (*software expectation*) | Linux `arch/mips/include/asm/sgi/ip22.h` (`SGI_SERIAL_IRQ`), `arch/mips/sgi-ip22/ip22-int.c` (`enable_local2_irq`, `indy_local0_irqdispatch`); NetBSD `hpc.c` gives the `zsc` entry irq 29 (24 + 5) |
| IRIX registers `setlclvector(21, du_poll, 0)`; vector 21 is group 2 (map 0) bit 5, since `setlclvector` takes group = vector >> 3 and bit = vector & 7 | software expectation (*software expectation*) | 6.5.22 IP22 `zduart.o` `du_init` `0x868`, call at `0x940`; `kernel.o` `setlclvector` `0x4344`, group 2 case `0x44f4`..`0x4518` |
| `setlclvector` for group 2 sets the bit in the byte at base `+0x17` (map mask 0); the local 0 bit 7 path is installed once by `mlreset` with `setlclvector(7, handler at .text 0x4e18)`, whose body reads base `+0x13` AND base `+0x17` and serves the highest set bit first | software expectation (*software expectation*) | `kernel.o` `0x4344`, `mlreset` call at `0x4154`, handler `0x4e18`..`0x4f60` |
| The SCC drops its request when its causes are cleared; no INT register is written to acknowledge it | inferred (*inferred*): Linux uses a level handler with no acknowledge in INT; `du_poll` was not read in full | `ip22-int.c` |
| Base selection: IRIX and the PROM use `0x1fbd9880` when the IOC ID byte at `0x1fbd985b` has bit 5 set (IRIX tests the chip revision field, bits 7:5, equal to 1) and `0x1fbd9000` otherwise; NetBSD uses `0x1fbd9000` for Indigo2 and `0x1fbd9880` for Indy; Linux uses `0x1fbd9880` for both | software expectation (*software expectation*) for the selection; which Indigo2 boards take which base is unknown (the same block decodes at both is inferred, since Linux and NetBSD both boot an Indigo2) | `kernel.o` `getsysid` `0x34f0`..`0x3588`, `setlclvector` cases `0x4448`, `0x4480`, `0x44f4`; PROM 5.3 Rev E `0xbfc00cb4`..`0xbfc00cd4`; NetBSD `int2reg.h` |
| The PROM zeroes the four mask registers (`+7`, `+0xf`, `+0x17`, `+0x1b`) and writes `0x1e` to the polarity register `+0x1f` at start-up; `0x1e` leaves bit 5 clear | software expectation (*software expectation*) for the writes; what a set polarity bit does is unknown | PROM 5.3 Rev E `0xbfc00cdc`..`0xbfc00cec` |
| Neither the PROM's early console routine (`0xbfc03e00`..`0xbfc03fec`) nor IRIX `du_init` writes the SCC's own interrupt vector register (write register 2), so no vector comes from the chip; the "vector" is the INT line above | software expectation for those two routines (*software expectation*) | PROM 5.3 Rev E, `zduart.o` |

On the Indigo2 the three GIO interrupt lines are shared across the graphics slot and the expansion slots; a separate word at `0x1fbd9900` says which slot is asserting. That demultiplexing is on [the Indigo2 GIO graphics slots page](../../platforms/ip22/gio-graphics-slots.md#interrupts-established).

## Bring-up, errors and workarounds

**Bring-up order (established, PROM start-up code and 4.0.5D image).** The PROM zeroes the four mask registers, writes the port register with both serial-mode bits and the power bit set (`0x16`), writes three bytes intended as mode-1 control words for counters 0 and 1 (a hardware-retriggerable one-shot, which generates no interrupt; as encoded they are latch commands, see the next paragraph), and strobes timer acknowledge with `3`. Nothing enables a source before the kernel does. The kernel's `mlreset` zeroes the same masks again and registers the AC-fail vector; drivers then enable their source with `setlclvector`. **Reset values:** the four mask bytes are inferred zero (every shipped writer zeroes them before enabling a source, so nothing depends on it); every other register's is unknown. Neither the PROM nor the kernel reads an INT2 register before writing it, apart from reading status for polling.

**The PROM's 8254 control writes.** The PROM source builds these as counter select plus mode 1 (a comment says it disables the timer) but leaves the read/write field at 00, so the bytes are `0x02` (counter 0), `0x42` (counter 1) and `0x42` again: the third store reuses the counter 1 word instead of the counter 2 word that is prepared in the line above, so counter 2 is never programmed there. On a standard 8254 a control byte with bits 5:4 clear is a counter latch command, not a mode set (the kernel's `stopclocks` writes `0x32`, `0x72`, `0xb2`, which are mode sets), so on the part these three bytes only latch counters 0 and 1 and do not stop anything (**inferred** from the 8254 data sheet). A model should treat them as latches and may ignore them for an unprogrammed counter. The 4.0.5D image performs these three byte stores at `+0x30` of the block (lane 0 of counter 0), not at the control byte; the 4.0.5G image stores them at the control byte (`+0x3f`). INT2 sees only the slot number, so these stores cannot reach the control word: offset `0x30` is counter 0's slot. If the HPC1 passes them on they are counter 0 data before any control word, which the kernel's `0x34` then resets (**inferred**). Dropping them changes nothing software can see.

**Errors.** INT2 has no error output of its own on the Indigo: the error status register at `+0x27` is the Indy generation's and nothing reads it here, and the bus-error line (Cause bit 14) comes from the MC, not from an INT2 register. An unregistered source prints "stray local N interrupt". A source with `status AND mask` zero on local 0 is taken as the FIFO-full condition, which INT2 latches but does not show in status ([status and mask behaviour](#status-and-mask-behaviour)). The MC's error registers and the extended-I/O status flag that reports them are described in [how shipped drivers use the error registers](../mc/README.md#how-shipped-drivers-use-the-error-registers). Wide and off-lane accesses are under [Register window](#register-window-established); the only off-lane accesses shipped are the PROM stores described above.

**Errata and driver workarounds.** (1) Local 0 bit 0 (GIO line 0, FIFO full) can assert the output with its status bit reading 0; the kernel treats an empty `status AND mask` as FIFO full, and the Entry board driver clears local 0 mask bit 0 to drop it. (2) The Entry board's setup writes local 0 status with bit 4 cleared, which the header says is read-only. (3) The 4.0.5D PROM's 8254 control writes land on the wrong lane (above). (4) NetBSD notes that the part does not count down from 1 but does from 2, so a counter loaded with 1 should not be relied on to produce an edge. All are software accounts; none was measured.

## What a qtest can discriminate

- Mask registers: byte write then read of `0xaa`, `0x55`, `0xff`, `0x00`.
- Status registers: a source line raises its bit regardless of the mask (inferred; the exception is local 0 bit 0, above); the CPU output follows
  `status & mask`. What a write does is unknown, so a qtest should not assert it (a model may ignore writes).
- Timer acknowledge: write `1` drops timer 0's output, `2` drops timer 1's; writes of zero do nothing.
- Port register bit 3 pulse clears local 1 bit 7.
- VME masks: a status bit 1 to 7 ANDed with mask 0 raises local 0 bit 7 (inferred).
- FIFO-full: asserting it with mask bit 0 set latches; clearing the mask bit drops it.
- 8254: control `0x34` then two byte writes to counter 0 load a 16-bit divisor; counter 2 loaded with `200` and counter 0 with `50` yield 100 Hz at a 1 MHz input.

## Open

All **unknown**, and all need the gate arrays' descriptions, a board, or a drawing not held.

- **Local 0 status writes and reads.** Whether the kernel's write or any read clears a hidden latch: a read on a board.
- **FIFO-full latch.** Whether a source still asserted re-latches when unmasked: a read on a board.
- **Reset values** of the port, timer and status registers: a read before first write.
- **Retrace latch.** Edge or level: the U69 PAL's fuse map.
- **Timer interrupt latch.** Edge or level: hold an output high past the acknowledge strobe on a board and read status.
- **Reads of the timer acknowledge register, the control word, an unprogrammed counter and the empty slots** (`0x27`, `0x2b`, `0x2f`): a read on a board.
- **Off-lane and wide accesses.** What the HPC1 passes to INT2: the HPC1 description or a board.
- **VME gating** of local 0 bit 7 and local 1 bit 3: a board with VME interrupts.
- **Local 1 bit 1** (case interlock or GR1 mode). No INT2 input on sheet 21 carries it: a read on a board, then tracing what moves it.
- **`GE.GR2`, `GIOINT2` and `CPURST`.** Which bit or event each belongs to: INT2's logic description.
- **Port bit 0 on the R4000 board**: that board's schematic.
- **Entry board and VME status bit 0**: the Entry board's schematic.
- **The 4.0.5D lane-0 stores**, beyond their having no visible effect: the experiment in [questions/ip12-pic1.md](../../questions/ip12-pic1.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register window](#register-window-established); fields in [registers.md](registers.md) |
| reset values | `RESET` is `GIO.RESET-`. Mask bytes inferred zero; all other registers unknown: no source states a power-on value and the PROM and kernel write every register before relying on it; would be settled by a register read before first write, or the INT2 gate-array description |
| bring-up sequence | [Bring-up, errors and workarounds](#bring-up-errors-and-workarounds) |
| interrupts | [Which CPU interrupt each output drives](#which-cpu-interrupt-each-output-drives) and [status and mask behaviour](#status-and-mask-behaviour) |
| DMA and descriptor formats | Not applicable: INT2 is a slave on the HPC1 peripheral bus and moves no data |
| byte order | [Register window](#register-window-established) (one byte per word, lane address per CPU byte order) |
| error behaviour | [Bring-up, errors and workarounds](#bring-up-errors-and-workarounds) |
| timing and ordering | [8254 timer block](#8254-timer-block-established) (clock, acknowledge strobe) and [vector registration](#vector-registration-in-the-ip20-kernel-established) (bus flush after a mask write) |
| revision differences | [INT2 and INT3](#int2-and-int3); the pin wiring is the R3000 board's, inferred for the R4000 board |
| software expectations | [Vector registration in the IP20 kernel](#vector-registration-in-the-ip20-kernel-established) and [the control port](#the-control-port-at-0x1f-partly-software-expectation) |
| pixel formats and arithmetic | Not applicable: interrupt controller and timer; no pixel data |
| algorithms | Not applicable: no hash, CRC or filter; the only arithmetic is the standard 8254 divisor, covered in [8254 timer block](#8254-timer-block-established) |
| errata and driver workarounds | [Bring-up, errors and workarounds](#bring-up-errors-and-workarounds) |
| board wiring | [Which CPU interrupt each output drives](#which-cpu-interrupt-each-output-drives), [pins](#pins-and-what-they-reach), [vector registration](#vector-registration-in-the-ip20-kernel-established) (GIO lines) and the [routing table](../../platforms/ip20/interrupts.md) |

Checklist: complete

## Cold read

Last read at 0e985aedf17b on 2026-12-28, against this page, the pages it links, QEMU `sgi-origami` 470ea4fa985a
(`rust/hw/misc/sgi-int2`) and the INT2 manual page: 10 gaps answered (port bits 0 and 4,
VME mask gating, the idle level of the vertical-status line, the Express blanking length, where the retrace latch sits,
the FIFO-full wiring, the timer gates, a count of 1, an unprogrammed counter read and the PROM's lane-0 stores),
13 hardware-only, 6 model approximations listed below.

Hardware-only gaps are the [open list](#open).

Where the model differs from this page (model work, not open questions):

- VME status bit 0 reads 1 with nothing driving it; the line idles deasserted, so it should read 0.
- The VME masks gate nothing.
- FIFO-full and GIO line 0 share one source line that status never shows, and the FIFO-full condition is a level, not a
  latch.
- A read of an unprogrammed counter is a bus error; the part returns some value.
- Binary-coded decimal counting and the read-back command are not modelled; no shipped code uses them.
- The Express retrace status is high for 40 of 1065 lines at every rate; the 60 Hz timing file has 41.
