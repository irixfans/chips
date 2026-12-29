# TI TL16PIR552 parallel port (O2, Fuel and Origin 200)

The TL16PIR552 is a dual UART and IEEE 1284 parallel-port controller with ECP and EPP support, with a
16-byte parallel FIFO. Names askers use: TL16PIR552, TL16PIR552PH, the SuperIO parallel port, the O2 parallel port,
the `030-1707` Fuel parallel port, the Centronics/ECP/EPP chip, `lpt0`, `plp`, and the Octane, Fuel and Origin 200
parallel-port part. The IRIX driver's view is on [the `ecplp` page](../ecplp/README.md), the O2 register slices on
[MACE external ISA](../mace_isa_ext/README.md) and the O2 DMA contexts on [MACE ISA control](../mace_isa/README.md).
The register facts the TI datasheet states are in `devices/tl16pir552/registers.toml`, and the generated reference is
`devices/tl16pir552/registers.md`. This page holds what that unit does not carry.

Each fact carries one label. **Established** means the TI datasheet, a public driver, the IRIX source or a shipped
binary states it, or a public board photograph shows it. **Inferred** means a reasoned reading. **Unknown** means the
sources do not settle it. A driver's remark about how the chip misbehaves is established as what that driver does, and
inferred as a fact about the chip. No register value here was measured on a board.

## Sources

- **Texas Instruments, *TL16PIR552 Dual UART and IEEE 1284 Parallel Port*, SLLS222A**, December 1995,
  revised August 1996. Page numbers are printed pages, which equal the PDF pages: register tables on pp. 43 to 45,
  modes and the FIFO on pp. 40 to 42, interrupts and DMA on pp. 46 to 47, the reset pin on p. 5.
- **Linux `drivers/parport/parport_ip32.c`** (commit `db2ddb871435`), the O2 port driver. It names the part and records
  what the author found it doing.
- **The public IRIX 6.5.7 source** for the IOC3 and MACE port drivers, checked against the 6.5.30 `ecpplp.o` and
  `ecplp.o` readings.
- **SGI, *Fuel Visual Workstation Hardware User's Guide*, 007-4480-001.** A 25-pin ECP and EPP capable parallel
  connector (printed pp. 28 and 125). It does not name the controller.
- **Public board photographs** of a revision B Fuel system board (`030-1707-005`) and an Origin 200 IP29 system board,
  both showing the TL16PIR552PH marking. The Origin 200 board revision is not established.

## Use on SGI boards (inferred)

- **O2 IP32.** The Linux O2 driver says the built-in port is a TL16PIR552PH (established as that driver's statement;
  no O2 board photograph is held).
- **Fuel revision B.** The marking on the board photograph establishes the part on that revision only.
- **Fuel revisions G and H (`030-1707-003`).** Assigning the part here is inferred from board similarity.
- **Origin 200 IP29.** The marking shows the part on the photographed board (established). Its revision is not stated.
- **Octane IP30.** Photographs of a revision D board of the `030-1467-` family and of an older `030-0887-003`
  revision F board show the marking (established; [the IP30 system board page](../../platforms/ip30/system-board.md)
  has the revisions). Other Octane revisions are inferred.
- **Origin 300-class boards.** Unknown: the fitted part; would be settled by a board photograph or schematic.

## Register contract (established, with gaps)

The register table, ECR mode values, CNFGA and CNFGB fields are in the unit. The behaviour below is the TI part's
(established unless marked).

- The offsets assume a parallel-port base of 378h with two chip selects, PPCS (offsets 0 to 7) and ECPCS (offsets 0
  to 2). SGI places them differently: see [Fuel wiring](#fuel-wiring-unknown) for IOC3 boards and
  [MACE external ISA](../mace_isa_ext/README.md) for the O2.
- **Reset** (p. 5): the active-high RESET input clears the UART and parallel-port registers; values are under
  [Reset values](#reset-values).
- **Data register** (p. 43): in standard mode a write drives the lines. In the other modes DCR bit 5 puts the drivers in
  high impedance, and a read returns the lines. In modes `000` and `010` bit 5 has no effect.
- **Status register** (p. 43, Table 16): bits 7 to 3 follow the inverse of BUSY, then ACK, PERROR, SELECT and FAULT.
  Bit 2 (PRINT) reads 0 after a rising ACK edge and a read of DSR sets it, so a second read with no ACK edge between
  reads 1. Bit 0 (EPP timeout) sets after 10 microseconds in EPP mode. Any write to DSR clears it; the register has no
  other writable bit. Linux writes 1 and then 0 and reads twice first, a generic parallel-port habit.
- **Control register** (p. 44, Table 17): bits 3 to 0 drive SELECT, INIT (active low), AUTOFD and STROBE, bit 4
  enables the rising-ACK interrupt and bit 5 is direction. The control outputs are open-drain in Centronics modes and
  push-pull otherwise (p. 5). Bits 7 and 6 are reserved with default 1. Unknown: whether they read back what was
  written, and whether a read of an open-drain control bit returns the pin or the latch; no software held here depends
  on it, and a read-back on a board would settle it.
- **ECP address FIFO** (PPCS offset 0 in ECP mode, pp. 41 to 43): the byte enters the same FIFO as data, tagged as an
  address, and goes out in order with AUTOFD low (a command cycle, p. 46).
- **EPP** (mode `100` only, pp. 40 and 44): offset 3 is EPPADDR and offsets 4 to 7 are all EPPDATA. A read or write
  runs the handshake itself, with SELECTIN as address strobe, AUTOFD as data strobe and STROBE as write. A cycle that
  BUSY never answers times out between 10 and 12 microseconds (p. 12). IOCHRDY holds the host cycle until the
  handshake ends (pp. 5 and 12).
- **FIFO** (pp. 40 to 42): 16 bytes. In parallel FIFO mode bytes go out with the Centronics handshake, forward only. In
  ECP mode forward data and addresses go out with the ECP handshake, and in reverse (DCR bit 5 set) the peripheral's
  bytes arrive in the FIFO. FULL and EMPTY report the FIFO, so they reflect a peripheral that is slow or absent: bytes
  stay queued until the handshake completes. Modes `000` and `001` reset the FIFO (mode `000` stated on p. 41; `001` is
  described as the same but for direction, so inferred).
- **Mode switching** (p. 42): the mode field changes only into or out of `000` and `001`. Leaving `010` or `011` with
  data queued aborts the transfer and loses the data.
- **FIFO test mode** (pp. 41 and 45): no handshake. The FIFO does not stop when full or empty, the address counters wrap,
  FULL and EMPTY still track the state, and reads return bytes in the order written. An empty read therefore returns
  whatever the wrapped read address holds (inferred). Unknown: which byte survives a write to a full FIFO and what an
  empty read returns; a test-mode overrun and read-back on a TL16PIR552 would settle both.
- CNFGA reads `0x1f`: implementation ID `0001` (8-bit) and ones in the reserved nibble (p. 44).
- CNFGB reads bit 7 clear (no compression), bit 6 the IRQ line, bits 5 to 3 `001` (IRQ7) and bits 2 to 0 `011` (DMA 3)
  (p. 44). Both configuration registers are read-only and visible only in mode `111`, at ECPCS offsets 0 and 1.
- Unknown: what ECPCS offset 1 reads and accepts outside mode `111`, where Table 15 lists no register; would be settled
  by a bounded test on a board.

## Reset values

Established for the TI part (pp. 1, 5, 43 to 45); never read on a board.

- After reset the UART registers match the TL16C450 set (p. 1), and RESET clears the parallel-port registers (p. 5).
- DCR: `0xc0` (Table 17 default column). INIT is active low, so the INIT output is active after reset.
- DSR: bits 1 and 0 default to 0 (Table 16). Bits 7 to 3 follow the input pins. Unknown: bit 2 before the first ACK edge
  or read.
- ECR: the default mode is `000` (Table 14). The FIFO is disabled after reset (p. 47), so EMPTY set and FULL clear is
  inferred; DMAEN clear is inferred. Unknown: bits 4 and 2 (the fault and service interrupt disables).
- CNFGA reads `0x1f`; CNFGB reads `0x0b` apart from bit 6, which follows the IRQ line. Unknown: the line's idle level on
  an SGI board (PINTR is a 3-state pulse output, so the level comes from the board).
- IRIX's attach on IOC3 boards reads ECR before writing it and gives up unless EMPTY is set and
  FULL clear (established). IRIX and Linux both write ECR before they use bits 2 to 4 and neither uses CNFGB bit 6 or
  DSR bit 2 after reset, so no shipped software found depends on those unknowns.
- Unknown: the values above on a board at power-on, and the state of the input pins with nothing connected; would be
  settled by a board schematic, or a read before the first write on a real board, which needs the repository owner's
  approval.

## Bring-up sequence

- **Mode rule.** Software returns through mode `000` or `001` before another mode (p. 42).
- **IRIX on IOC3 boards** (established, IRIX source and the IP35 `ecpplp.o`). `plpattach` checks that the board's IOC3
  enables the parallel subdevice, reads ECR (EMPTY set, FULL clear), writes `0x34` and reads back EMPTY, resets the IOC3
  parallel DMA engine, clears and disables the parallel interrupt bits, resets the printer by writing DCR `0x08`,
  waiting 4 ms and writing `0x0e` (INIT released), and leaves ECR `0x54` (parallel FIFO mode, fault and service
  interrupts disabled). `plpopen` selects by the `plpopmode` setting: `0x74` (ECP, after IEEE 1284 negotiation, falling
  back to `0x54` if it fails), `0x54` (FIFO) or `0x14` (programmed, mode `000`).
- **IRIX on the O2** resets the port the same way (DCR `SELECTIN`, delay, then `SELECTIN | AUTOFD | INIT`), resets the
  MACE DMA contexts and releases the external ISA reset (established, IRIX source).
- **Linux on the O2** (established, `parport_ip32.c`) writes ECR `0x34` and requires `0x35` back, reads CNFGA and CNFGB
  in mode `111`, then in test mode fills the FIFO until FULL to find the depth, and reads and writes it with bit 2
  clear to find the interrupt thresholds. A model that never sets ECR bit 2 on the threshold fails this probe.
- **Negotiation** is done by software in mode `000`/`001`: it puts the request value on the data lines and steps DCR
  while it polls DSR. The IOC3 and O2 drivers follow IEEE 1284; the IOC3 object's `plp_negotiate` writes the request
  byte, sets AUTOFD and clears SELECT, waits for PERROR, SELECT and FAULT, pulses STROBE, then for request `0x10` (ECP)
  expects `1001` in DSR bits 7, 6, 5 and 4 (mask `0xb0`, value `0x90`), and waits on ACK. Reverse turnaround sets INIT
  and waits on PERROR. Neither routine reads the data port.
- Unknown: whether any SGI PROM initialises the port. A scan of the IP35 PROM for the window offsets found no access,
  and the printer strings in the IP30 PROM are device-type names; neither shows absence. Tracing the PROM's IOC3 access
  helpers would settle it.

## Interrupts and DMA

Part (established, pp. 45 to 47):

- ECR bit 2 (SERVICEINTR) set disables DMA and every service interrupt. Clearing it enables the selected condition and
  raises the interrupt at once if the condition already holds. At DMA terminal count (p. 47) and at a FIFO threshold, in
  test mode too (p. 45), the part sets bit 2 again. Unknown: whether a FAULT or ACK interrupt sets it; a test on a board
  would settle it.
- The conditions: DMA terminal count with DMAEN set; programmed I/O with DMAEN clear and 12 or more free bytes
  (forward) or 12 or more queued bytes (reverse); in ECP mode FAULT falling with ERRINTREN (bit 4) clear, or ERRINTREN
  cleared while FAULT is asserted; and ACK rising with DCR bit 4 set. Table 17 calls that bit INT2EN and p. 47 calls
  the enable ACKINTEN; they are inferred to be one bit.
- DMA starts when DMAEN is 1 and SERVICEINTR is 0, and only terminal count ends it properly (p. 47). At terminal count
  the part sets SERVICEINTR itself, which stops the DMA. To stop early, set SERVICEINTR, then clear DMAEN and wait for
  the FIFO to empty or fill.
- PINTR is a 3-state output that pulses low and returns to high impedance so the line can be shared (p. 46; 80 to
  100 ns wide in ECP mode, p. 11). It does not stay asserted.
- RLE command bytes are kept out of DMA requests: PDRQ asserts only when there are data bytes (p. 42).

IOC3 boards (established from the IRIX source, which matches the IP35 `ecpplp.o`):

- The DMA engine is the IOC3's, not the part's. The control word at `0x8c` has bit 29 set for device-to-host, bit 30
  as engine reset and bit 31 as enable; bits 0 to 5 read armed, last and busy for context A, then for context B. A
  context's count word holds a 17-bit count, bit 30 marks it ready and bit 31 asserts terminal count to the part after
  it. Addresses are at `0x80`/`0x84` and `0x90`/`0x94` ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources)).
  To reset the engine IRIX sets bit 30, waits for the IOC3's parallel arbiter to go idle and clears it.
- To arm output IRIX loads the address and count of context A (and B if there is a second buffer), then sets ECR bit 3
  and clears bit 2 (ECR is read, modified and written).
- The handler refills the context whose done bit (19 or 20) it sees, writing the bit back to the IOC3 interrupt status
  to clear it. It takes the service bit (18) as the end of the list: it clears ECR bit 2, writes the status bit back and
  disables that interrupt. Bit 21 is a PCI error: it disables DMA, reads which context was busy and its count, and
  resets the engine. See [the IOC3 interrupt table](../ioc3/interrupts.md).
- IRIX treats bit 18 as the part's service interrupt. Because PINTR is a pulse, the IOC3 status bit must latch it
  (inferred). The driver writes no polarity or edge control for it. Unknown: the IOC3 pin and edge that set the bit;
  the IOC3 specification or a board schematic would settle it.
- Unknown: whether the part's PDRQ and PDACK reach the IOC3 and which way the board's byte-wide bus paces DMA. IRIX
  does not depend on the answer.

O2: the engine is MACE's, with the last-buffer flag pulsing terminal count to the part and the service and context-done
bits in the ISA interrupt status ([MACE ISA control](../mace_isa/README.md), [done bits](../ecplp/README.md#o2-dma-context-done-bits)).

CNFGB's "IRQ7" and "DMA 3" are the part's report; no SGI driver acts on them.

## Byte order

Not applicable to the part: the registers are single bytes. How IOC3 swaps the DMA words it carries for the port is IOC3's
([IOC3](../ioc3/README.md)).

## Error behaviour

- EPP timeout sets DSR bit 0 and any DSR write clears it (p. 43). Unknown: the byte a timed-out EPP read returns; a
  read with no peripheral on a board would settle it.
- ECR bit 4 clear enables the falling-FAULT interrupt in ECP mode (p. 45). IRIX keeps it set.
- Leaving parallel FIFO or ECP mode with data queued loses it (p. 42). ECP forward data may still be queued when a
  transfer is cut short, and Linux reads the FIFO residue to count what did not go out.
- A DMA underrun can occur if PDRQ is not withdrawn in time (p. 47).
- Test-mode overrun and underrun do not stall; see the register contract.

## Timing and ordering

- RESET pulse at least 1 microsecond (tw3, p. 10). PINTR delay from FAULT or ACK 20 ns, pulse 80 to 100 ns (p. 11).
- Centronics handshake in parallel FIFO mode: data set up 550 ns before STROBE, STROBE low 500 ns, data held 500 ns
  after it (p. 12). ECP forward and reverse handshake delays are tabled on p. 13.
- An EPP cycle with no BUSY answer times out 10 to 12 microseconds after IOR or IOW falls (p. 12).
- IRIX holds INIT active for 4 ms on the IOC3 boards and waits 1 microsecond around the STROBE pulse in negotiation
  (established).
- Unknown: any reset-to-first-access delay (the datasheet gives none) and the board's reset wiring; a logic-analyser
  capture on a board would settle them.

## Revision differences

- The datasheet is SLLS222A, December 1995 revised August 1996. No silicon revision or earlier datasheet is held.
- Unknown: whether another stepping of the part exists and which one each SGI board fitted; would be settled by TI product
  history or board markings (the photographs show only the `PH` package marking).

## Algorithms

- **RLE decompression.** In ECP reverse mode the part decompresses run-length data: a count byte whose low seven bits give the
  run length less one (0 is one byte, 127 is 128), then the repeated byte; hardware compression is not supported (p. 42). Decompression applies in ECP DMA mode in the reverse direction only (p. 46); in a command byte
  bit 7 is zero for a run-length count and one for a channel address (p. 46, Table 21). To send compressed data, software writes the count
  to ECPAFIFO and the data byte to ECPDFIFO (p. 42). Established for the part.

## Errata and driver workarounds

No TI errata or application note is held (a Library search found none). What drivers do:

- Linux on the O2 refills the FIFO only when EMPTY is set, because its author found FULL unreliable and the chip
  "confused" by a byte written after that (established as the driver's behaviour; the fault itself is inferred).
- Linux checks EMPTY after clearing ECR bit 2, because doing so with an empty FIFO does not always raise the interrupt
  the datasheet promises, and it logs and works around lost interrupts (same labels).
- IRIX can delay up to `plpwardelay` milliseconds before a compatibility-mode DMA while the printer is busy. That is
  for printers such as the HP DeskJet 1600C, not for this chip (established).
- Unknown: any TI erratum; a TI errata sheet would settle it.

## Fuel wiring (unknown)

- **Port base on IOC3 boards** (established, IRIX source and IP35 `ecpplp.o`): IRIX uses no PC I/O base. Data, status
  and control are at IOC3 window offsets `0x20150` to `0x20152`, and FIFO/CNFGA, CNFGB and ECR at `0x20158` to
  `0x2015a` (IRIX numbering; the IOC3 pages give the byte-order rule). The EPP registers would follow at `0x20153` to
  `0x20157` (inferred from the layout); IRIX never touches them.
- The guide's rear-panel description calls one port an "L1 diagnostic port" (p. 6) and another a USB-B maintenance port
  (p. 130). Neither is stated to carry this part.
- Unknown: the address decode behind the IOC3's super-I/O bus, the interrupt and DMA traces, and the IOC3 to Bridge
  path on a given board; would be settled by a Fuel board schematic, or a revision-specific measurement with its
  provenance recorded. The IOC3's PCI interrupt pin per board is on [the IOC3 board table](../ioc3/README.md#board-wiring).

## Revision G and the ECP FIFO owner

Unknown: the part fitted to a Fuel revision G board (only revision B is photographed); would be settled by a revision G schematic or chip
marking. Unknown: the full-FIFO behaviour of the fitted part, its status bits and mode-change effect on queued bytes
beyond the datasheet statements above; would be settled by a bounded test on a Fuel after the physical-test proposal rule in
[AGENTS.md](../../AGENTS.md). The public drivers never write to a full FIFO ([ecp-fuel-public.md](../ecplp/ecp-fuel-public.md)), so they
do not settle it. The FIFO is an IOC3 SuperIO-aperture byte register and the parallel DMA words are separate IOC3 registers.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register contract](#register-contract-established-with-gaps) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts and DMA](#interrupts-and-dma) |
| DMA and descriptor formats | [Interrupts and DMA](#interrupts-and-dma) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Bring-up sequence](#bring-up-sequence) and [the `ecplp` software expectations](../ecplp/README.md#software-expectations) |
| pixel formats and arithmetic | Not applicable: the part is a UART and a parallel port and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | IOC3 offsets and interrupt bits: [Fuel wiring](#fuel-wiring-unknown); O2: [MACE external ISA](../mace_isa_ext/README.md). Unknown: the traces behind them; would be settled by a board schematic |

Checklist: complete

## Out of scope

- The two UART channels and their register contract.
- EPP timing and the full IEEE 1284 electrical behaviour beyond the cited register effects.
- Use of the part on revisions G and H of the Fuel board, except as the inference above.

## Cold read

Last read at d1d4732afc6c on 2026-12-28, against this page, the IOC3 and O2 parallel-port models in QEMU `sgi-origami`
`b77f03453484` and their manual pages: gaps fixed (the O2 use, DSR PRINT and write behaviour, the ECP address FIFO,
mode switching and FIFO status with a slow peripheral, EPP cycles, terminal count and the IOC3 context flags, the
interrupt pulse, the IRIX and Linux bring-up orders, handshake timing), no software item open, hardware-only items and
model approximations below.

Hardware-only:

- ECR bits 4 and 2 at reset, and DSR bit 2 before the first ACK edge or read.
- The IRQ line's idle level (CNFGB bit 6) and the status inputs with nothing connected.
- DCR bits 7 and 6 read-back, and latch against pin on open-drain control bits.
- The byte lost on a full test-FIFO write, and the byte read from an empty one.
- ECPCS offset 1 outside configuration mode.
- Whether a FAULT or ACK interrupt sets ECR bit 2, and the byte a timed-out EPP read returns.
- The IOC3 input and edge behind the service bit, the DMA request wiring, and the address decode and traces on a board.
- The part fitted to Fuel revisions G and H and Origin 300-class boards.

Model approximations, IOC3 port (the page states the part's behaviour for each):

- DSR follows only the backend: PRINT and TIMEOUT never set, and a DSR write is logged instead of clearing TIMEOUT.
- Outside test mode the FIFO never fills, writes go straight to the backend and a mode change discards nothing.
- The ECP address FIFO and the EPP registers are not modelled.
- DCR is stored only: no line is driven, no ACK interrupt.
- Terminal count does not set ECR bit 2, no FIFO threshold raises service, and service is a level held until any ECR
  write where the part pulses.
- A DMA context completes within the write that starts it.
- A test-mode overrun drops the oldest byte and an empty read returns 0.
- ECPCS offset 1 outside configuration mode is writable storage.
- Every Fuel board gets the part.

Model approximations, O2 port:

- A test-mode overrun drops the oldest byte.
- EPP address writes and ECP address bytes are dropped, and an EPP read with no data returns `0xff`.
- DSR PRINT is never set.
