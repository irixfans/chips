# mace_uart

One external serial port of the MACE chip, a 16550-compatible UART. Offsets are from each port's base (the SERIAL_A_BASE and SERIAL_B_BASE constants here). The part is the Texas Instruments TL16PIR552PH, whose parallel half is on [the TL16PIR552 page](../tl16pir552/README.md); the whole UART register set is here.

Also known as: O2 serial ports, MACE COM1 and COM2, `ttyS0` and `ttyS1`, the 16550 behind the MACE ISA window (`0x1f390000`, `0x1f398000`), `tty/1` and `tty/2` (IRIX), the O2 UART scratch and prescaler register, TL16PIR552PH UART channels, `sio_ti16550.o`.

Source: TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

In the sections below, [mace] is SGI, *MACE I/O ASIC Specification*, chip revision 2.0 (printed pages), and [ti] is
Texas Instruments, *TL16PIR552PH data sheet*, SLLS222A (December 1995, revised August 1996).

The fitted part is the TL16PIR552PH (established): Linux's IP32 parallel-port driver (`drivers/parport/parport_ip32.c`)
names it and says the serial ports are on the same chip, the specification calls the Super I/O a TI part with two
16C550C UARTs and an IEEE 1284 port ([mace] 121 and 126), and IRIX programs its TI-specific prescaler. The MACE-side
wiring and interrupt facts are in [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux).

## Reset values

- Per-register values are in [registers.md](registers.md#registers). Master reset clears the interrupt enable, FIFO
  control, line control and modem control registers, leaves the line status register at `0x60` (transmitter empty) and
  the identification register at `0x01`, and leaves the scratch, divisor-latch, receiver-buffer and
  transmitter-holding registers unchanged (established, [ti] 25, table 2). The reset input is active high ([ti] 5) with
  a pulse of at least 1 microsecond (`tw3`).
- MACE drives that reset from bit 0 of the ring-base register, which resets to 1 ([mace] 123); that the output reaches
  the UART's reset pin is inferred (the specification calls it the reset of the external serial and parallel chips).
- After reset, UART 0 is in infrared mode and UART 1 in UART mode ([ti] 33). No shipped software leaves infrared
  selected: the PROM writes `0x18` to the prescaler position at each port's initialisation and IRIX writes 6 to 29 on
  each configuration, both with the upper bits clear (established). A model can ignore the select.
- Which of the part's two UARTs is O2 port 1 is unknown; settled by an O2 schematic, or by reading the infrared select
  on each port before firmware writes it.
- The infrared select is bit 7 with bit 6 reserved in the specification ([mace] 126, table 55), while [ti] 33 says only
  "the seventh bit", which its bit numbering from 0 makes bit 6 or 7. Which bit is unknown; settled by reading the
  position after reset on the port where the select resets to 1.
- The prescaler's power-on value and whether it reads back are unknown; settled by a read on an O2 before firmware
  writes it, and after. The PROM writes it before using a port and no shipped software reads it.
- What an access does while ring-base bit 0 holds the part in reset is unknown; settled by reading a UART register on
  an O2 with the bit set. The PROM clears the bit before touching a UART register, so no shipped software depends on it.

## Bring-up sequence

- Clear ring-base bit 0 first: it holds the external controller in reset from power-on ([mace] 123; see
  [the MACE ISA page](../mace_isa/README.md#bring-up-sequence)).
- PROM, per port: store 0 to the two words of the ring-base register, set line control `0x80`, write `0x18` to the
  prescaler, then divisor low and high, line control 3, interrupt enable 0, modem control 3, FIFO control 7
  (established, [console driver](../../software/firmware/ip32/prom-firmware-console.md#ports-and-registers-established)).
- IRIX: FIFO control with enable, both FIFO resets, trigger 14 and DMA mode 1, then one read each of the
  identification, line status and modem status registers to clear stale causes. Each speed change writes line control `0x80`, the prescaler, divisor high, divisor low and then
  the line format (established, [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).
  Its modem control writes come from a software copy that starts at zero, so they drop bit 3 (established).

## Interrupts

- Each UART's interrupt request is peripheral status bit 20 (port 1) or 26 (port 2), level, read-only, into CRIME slot 4
  ([mace] 125; see [mace_isa](../mace_isa/README.md#interrupts)).
- The part's sources, in priority order, clear as follows (established, [ti] 28, table 4): line status on reading the
  line status register; received data on draining the receive buffer below the trigger; character time-out (four
  character times with data waiting and no FIFO activity) on reading the buffer; transmitter empty on reading the
  identification register, when it is the source identified, or writing the holding register; modem status on
  reading the modem status register.
- Modem control bit 3 (OUT2) enables the TI part's interrupt output ([ti] 30). Whether the MACE input follows it is
  unknown; settled by a serial interrupt test on an O2 with bit 3 clear and then set, or a schematic showing which pin
  feeds MACE. IRIX leaves the bit clear, and its driver notes that the status bit does not show carrier-detect
  changes, so it reads modem status on every serial interrupt, DMA ones included. That fits a gated line but does not
  prove it. Linux sets the bit. IRIX does not depend on the line for modem changes either way.
- With DMA enabled only the modem status interrupt may be enabled ([mace] 129; see
  [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#uart-interaction)).

## DMA and descriptor formats

- The UART has no DMA of its own; MACE's serial DMA drives its transmit holding and modem control registers and reads
  its receive buffer ([mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#packet-formats)).

## Byte order

- Each register is 8 bits in a 256-byte slice. The specification and the PROM use byte lane 7 (see
  [mace_isa_ext](../mace_isa_ext/README.md#byte-order)); Linux's IP32 parallel driver says each register repeats at all
  256 addresses of its slice, serial ports included (established from that driver; not measured).
- The serial frame is start, data least significant bit first, optional parity and stop bits.

## Error behaviour

- Overrun, parity, framing and break are flagged in the line status register and clear when it is read ([ti] 31 to 32).
  On overrun with FIFOs on, the FIFO keeps its contents and the byte in the shift register is lost. In DMA mode the
  flags travel in the receive pair's control byte (see
  [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#receive-pairs-engine-to-memory)).

## Timing and ordering

- The UART clock is the 22 MHz input divided by the prescaler value (0 to 31.5 in half steps); the baud rate is that
  clock divided by 16 times the divisor latch ([ti] 33 to 34). Writing either latch byte reloads the baud counter
  ([ti] 34). The receive time-out is four character times ([ti] 28).
- Each UART's transmit and receive FIFOs hold 16 bytes (established: [mace] section 1.1, "16 byte FIFOs"; the [ti] feature
  list and description).

## Revision differences

- The MACE specification has no UART revision notes and its bug list is host-bridge only ([mace] 167). The TI data
  sheet is revision A (August 1996).
- Neither the IRIX serial driver nor Linux tests a board or part revision, so no shipped software depends on one
  (established). Whether later O2 boards fit another part is unknown; settled by board photographs of several revisions.

## Software expectations

- IRIX attaches ports 1 and 2 at CRIME vector 4 with the DMA-aware driver, using three masks per port; Linux uses a
  PIO 8250 driver with level interrupts; the PROM console polls (established, [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).

## Algorithms

- Parity: LCR bit 3 enables it, bit 4 selects even (1) or odd (0) parity over the data and parity bits, and bit 5 makes
  it stick: with bits 3, 4 and 5 all set the parity bit is sent and checked as 0, with bits 3 and 5 set and bit 4 clear
  as 1. The parity bit sits between the last data bit and the first stop bit ([ti] 30). Established.
- Baud rate: the baud generator divides its clock by a 16-bit divisor latch, `divisor = clock / (16 x baud)` ([ti] 34).
  On MACE the generator's clock is the prescaler output: the 22 MHz input ([mace] 126) divided by the six-bit
  prescaler value in the scratch position with DLAB set, read as value/2: 0 stops the clock, 1 to 3 divide by 1, 4 to
  63 divide by 2 to 31.5 ([ti] 34, table 10; [mace] 126, table 55). The specification's examples are divisor 3
  (register value 6) giving 7.33 MHz and divisor 5.5 (register value 11) giving 4.00 MHz for MIDI ([mace] 126). The TI sheet's own example uses 22.118 MHz ([ti] 33,
  table 9), so a driver should take 22 MHz from the MACE page, not the sheet.
- Encoding, one table for the three statements above. Register value `r` is bits 5:0 of the scratch position with DLAB set:

  | `r` (bits 5:0) | divisor of the 22 MHz input | UART clock |
  |---|---|---|
  | 0 | none, clock held high | stopped |
  | 1 to 3 | 1 | 22 MHz |
  | 4 to 63 (`0x04` to `0x3f`) | `r / 2`, 2 to 31.5 in half steps | 11 MHz down to 0.70 MHz |

  The specification's "divisor 3" for 7.33 MHz is `r = 6`, its 5.5 for 4.00 MHz is `r = 11`, and the PROM's `0x18` is `r = 24`, divisor 12 (established for the table, [ti] 34 table 10; the 7.33 MHz and 4.00 MHz figures are [mace] 126).
- Worked case: prescaler register `0x18` (divide by 12) gives 1.8333 MHz, so divisor 12 gives 9548 baud, 0.5 per cent
  below 9600 (arithmetic from the formulas above).
- What drivers do: the PROM stores `0x18`; IRIX tries prescalers 6 to 29 and keeps the one with the smallest baud
  error; Linux assumes 1.8432 MHz and never writes the prescaler (established, see the MACE page). With the PROM's `0x18` the
  clock is 1.8333 MHz, so Linux's divisor 12 for 9600 baud gives 9548 baud, the same 0.5 per cent low (arithmetic from
  the formulas above).
- Both are the TI part's arithmetic; MACE adds no computation to the port.

## Errata and driver workarounds

- No workaround specific to the UART is known. Linux sets modem control bit 3 as its 8250 core does for any port; whether
  the O2 needs it is the open question under [Interrupts](#interrupts).
- Linux never writes the prescaler and so depends on the PROM's value; a driver that sets it must use 22 MHz.

## Board wiring

- Port 1 is at `0x1f390000` and port 2 at `0x1f398000`; interrupts are status bits 20 and 26 (established, [mace] 125
  and 133).
- Connector: nine-pin serial, pin 1 DCD, 2 RD, 3 TD, 4 DTR, 5 signal ground, 6 DSR, 7 RTS, 8 CTS, 9 RI (established,
  SGI *O2 Workstation Hardware Reference Guide*, 007-3275-002, appendix A, table A-1, page 182). No held document shows
  an infrared connector, and no shipped software selects infrared.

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
| pixel formats and arithmetic | Not applicable: a UART carries serial characters, not pixels |
| algorithms | [Algorithms](#algorithms) (parity generation and checking, baud divisor and prescaler formula) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at a2c6a60eb48a on 2026-12-28, against the QEMU model (`hw/mips/sgi/mace.c` and `hw/char/serial.c`). Software-side
gaps closed: the UART register map, the fitted part, the bring-up write order, interrupt clearing and the IRIX handling
of carrier detect.

Where the model differs from this page:

- Reset sets modem control to `0x08` and the divisor to 12, and clears the scratch and receive buffer registers.
- Modem control keeps bits 4 to 0 only, so the autoflow bit IRIX sets is dropped and there is no autoflow.
- The interrupt output ignores modem control bit 3.
- Reading the prescaler position returns 0; the prescaler paces DMA receive only, and everything else uses a 1.8432 MHz
  clock.
- Accesses while ring-base bit 0 is set return 0 and drop writes.

Hardware-only gaps: which UART is port 1; which bit selects infrared; the prescaler's power-on value and read-back;
access while held in reset; whether modem control bit 3 gates the MACE input; whether MACE's reset output reaches the
UART's reset pin; parts fitted on later board revisions.
