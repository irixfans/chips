# Dual-serial PCI card (030-1657)

SGI's dual-serial PCI card carries one IOC3 wired for serial ports A and B and nothing else. It is the PCI
counterpart of the serial pair on the [BaseIO](../baseio/README.md), with no Ethernet, keyboard or clock. The
[IOC3 page](../ioc3/README.md) holds the routines that set its subdevice word and choose its interrupt line.
This page holds the rest. Names askers use: dual-serial PCI card, dual RS-232 PCI card, serial I/O card (UFC), PCI SIO UFC
(`PCI_SIO_UFC`), "PCI SERIAL I/O" (the silkscreen), marketing code PCI-SER-10002, part `030-1657` (and `030-1664`), "the
two-port serial card with an IOC3".

Status: complete (checklist below). Open facts are marked unknown with the route that settles each. In the IP27 `ioc3.o`,
`pci_ioc3_sio_vmc` calls `ioc3_subdev_enables` with `0x30`, `ioc3_init` registers it through `nic_vmc_add` for the strings
`030-1657-` and `030-1664-`, and `ioc3_intb_needed` returns true only when the enable word has a bit in `0xfa`. OpenBSD's
`ioc.c` entry (lines 235 to 240) matches. The PROM routines at `0x1fc3f410`, `0x1fc41e5c`, `0x1fc374bc`, `0x1fc27bdc`,
`0x1fc27ae0` and `0x1fc3f1a8` (IP27 PROM 6.156, unpacked payload loaded at `0x1fc00000`) and the line-B choice in `ioc3_attach` were
re-read and match the rows below.

Grades extend [AGENTS.md](../../AGENTS.md)'s labels. **Established** means a manual, a real listing, a photograph or a stock list states the fact. A routine read in full or a driver's behaviour is **established** here, because it shows what software does, not what the card wires (the [IOC3 page](../ioc3/README.md) grades the same object reads established as reads of the object); **inferred** means a reasoned reading or a public driver's expectation; **unknown**
means no held source settles it.

## Facts

| Fact | Grade | Evidence |
|---|---|---|
| The card enumerates as an IOC3, vendor `0x10a9` device `0x0003`. A `hinv` listing of an Onyx 350 holding it prints one such adapter, at `PCI slot 1`, the slot of its board record | established (the listing), inferred (that this line is the card: no other IOC3 is listed) | `hinv -mvv` posted 22 July 2021, [forums.irixnet.org thread 3009](https://forums.irixnet.org/thread-3009.html) |
| IRIX enables serial A and B and nothing else: subdevice word `0x30` for prefixes `030-1657-` and `030-1664-` | established | `pci_ioc3_sio_vmc`, registered by `ioc3_init` in IRIX 6.5.30 IP27 `ioc3.o`; see [the IOC3 page](../ioc3/README.md) |
| OpenBSD enables the same two ports for the same prefixes | inferred | OpenBSD `sys/arch/sgi/pci/ioc.c` entry for `030-1657-` and `030-1664-`; a public driver's expectation |
| OpenBSD takes the card's SuperIO interrupt on line A, not B: a chip with no Ethernet maps pin A, and the serial ports are then put in pass-through for the generic 16550 driver. IRIX 6.5.30 takes line B for the same card, so the two disagree. No capture says which line the card's board actually drives; an interrupt trace or a continuity check on a real card would settle it | inferred (OpenBSD), established (IRIX); which is right is unknown | OpenBSD `ioc.c` attach (interrupt pin choice after the subdevice mask); IRIX line choice in the next row. Linux's `drivers/sn/ioc3.c` (`ioc3_probe`, linux-mips) also gives the card's serial handler the function's own IRQ, not the second one it takes on a BaseIO (inferred) |
| The interrupt line is B of the card's slot (the object's `ioc3_attach` passes line 2, which is `PCIIO_INTR_LINE_B` in the public header `include/asm-ia64/sn/pci/pciio.h` of Linux 2.5.0) when the chip has no Ethernet and its own record holds either prefix. Any other chip without Ethernet takes line A | established | `ioc3_attach` (6.5.30 IP27 `ioc3.o`, re-read: the line is B when the chip's own record holds either prefix, otherwise A unless Ethernet is enabled; the 6.5.7 source has only the Ethernet rule, so the record test is new in the shipped binary); the rule is stated on [the IOC3 page](../ioc3/README.md) |
| Line B reaches Bridge pin `slot ^ 4` | established for IRIX's routing (`pcibr_intr_bits`), as [the IP35 IO9 note](../../questions/ip35-io9-pci-wiring.md) records; inferred that the card's line B is the one the Bridge routes. The card's own wiring is unknown | the Bridge's line-B rule |
| The PROM recognises the card by its prefix alone. Its record is found by a substring search of the formatted record text | established | the PROM routine at image address `0x1fc3f410`, which enables the chip's one-wire port, reads its record and searches it for either prefix (the search itself is at `0x1fc41e5c`) |
| The IP27 PROM never picks the card as its console IOC3 | established | the console-IOC3 search at `0x1fc374bc` skips the card's set-up path at `0x1fc27bdc`. Another caller skips the IOC3 set-up at `0x1fc27ae0`, and a third leaves the chip out of the IOC3 components it builds at `0x1fc3f1a8` |
| The IP35 PROM treats it the same way: it reads the chip's record, searches it for either prefix, passes over the card in the console search, skips the IOC3 set-up for it and leaves it out of the IOC3 components it builds | established | IP35 PROM 6.210: the search is at `0xc00000001fc46d20`, its callers at `0xc00000001fc42308` (console search), `0xc00000001fc46f20` (set-up) and `0xc00000001fc48a04` (components) |
| Current Linux has no case for the card: its IOC3 driver treats a chip with an unknown subsystem ID as a Cad Duo, so it would look for Ethernet and keyboard and set up no serial port | inferred | Linux `drivers/mfd/ioc3.c`, `ioc3_setup`; a public driver's behaviour |
| The assembly exists: `030-1657-003`, "SERIAL I/O CARD (UFC), PCI" | established | a stock list (comp.sys.sgi.marketplace, 26 January 2004; [Narkive copy](https://comp.sys.sgi.marketplace.narkive.com/KkyvyYJR/sgi-in-stock)) |
| The photographed card carries an IOC3 marked LSI Logic L2A0366 "IOC3 Rev C" (SGI part `099-0126-003`, 1996), a TI TL16PIR552PH dual UART ([the TL16PIR552 page](../tl16pir552/README.md)), a crystal marked 22.000, two Sipex SP333CT RS-232/RS-422 transceivers (one per port) and two nine-pin connectors that the bracket stamps `PORT A` and `PORT B`, with no Ethernet connector, magnetics or PHY. Its silkscreen reads "PCI SERIAL I/O", the label reads `030-1657-003 REV A`, the fab number reads `034-1657-002 REV A` and the copyright line says 2000 | established for that one card (photograph read for its markings) | photographs of card `030-1657-003`, front and bracket views, in the Library (`photos/bukosek-origin3400`) |
| Unknown: what the unpopulated 26-hole connector footprint `B2D5` (two rows numbered 1 to 13 and 14 to 26, a mounting hole at each end, on the top edge) and the `SIG 1` to `SIG 4` / `GND` pad pairs (one group at the top middle, one at the end away from the bracket) carry. The UART chip also has a parallel port, but no trace to it is shown. A continuity check on a real card would settle it | unknown | photographs of the same card, front and back |
| The record reads name `PCI_SIO_UFC`, part `030-1657-003`, revision `A`, group `ff`, capability `ffffffff`, variety `ff` | established | the same listing prints `PCI_SIO_UFC Board: ... part 030-1657-003 rev  A` at `/hw/module/001c03/IXbrick/xtalk/15/pci-x/1/1`, then `Group ff Capability ffffffff Variety ff`. A [Tezro](../../platforms/ip53/tezro-tower-construction.md) and an [Octane PCI module](../octane-pci-module/README.md) inventory list the board too. The byte layout is [the BaseIO page's](../baseio/README.md#board-identity-on-the-bridge-one-wire-bus); OpenBSD's comment on its entry uses the same name |
| The record sits on a part of one-wire family `0x0b` (DS2505) or `0x09` (DS2502). IRIX prints no board line from any other family, so a second part of another family would not show in `hinv`. Which of the two this card carries is unknown; a one-wire search would settle it | established (IRIX 6.5.7 one-wire reader), unknown (which family) | the listing above prints a board line; the `Laser` field after it is that part's ROM serial |
| IRIX sets GPIO pins 6 and 7 as outputs on this chip as on every IOC3, and drives them only when a program asks for a protocol: low for RS-232, high for RS-422, pin 7 for port A and pin 6 for port B | established (software), inferred (that the card's SP333CT transceivers take their select from these pins) | `ioc3_attach` writes `0xc0` to the pin-control set register `0x34`; `ioc3_set_proto` writes the pin ([IOC3 page](../ioc3/README.md#serial-ports-established-hardware_init-set_baud_ti-ioc3_serial_attach-ioc3_enable_tx-ioc3_read)). Attach and port set-up write no level, so the level before that is the reset state, unknown |
| The UART clock is the card's own crystal, marked 22.000 MHz. IRIX divides by 3 and then by 16 and the divisor, so divisor 1 gives 458,333 baud | established (marking; IRIX's arithmetic) | photograph below; [IOC3 page](../ioc3/README.md#algorithms) |
| IRIX names the ports `tty/1` and `tty/2` under the card's vertex. The card is never the console, so the `/dev/ttyd` numbers are assigned at boot by `ioconfig` | established | IRIX 6.5.7 serial attach; [port numbering](../ioc3/README.md#open) on the IOC3 page. Which UART reaches the connector stamped `PORT A` is inferred (A to A) and a continuity check would settle it |
| The chip's Ethernet, parallel and keyboard blocks are present in silicon with nothing fitted behind them | inferred | photograph (no PHY, magnetics or PS/2 sockets); IRIX leaves all three disabled. What an MII read returns with no PHY is unknown; a read on a real card would settle it |
| The record sits on the card's own IOC3 one-wire bus | established | `ioc3_attach` reads the chip's own record unless the hardware-graph path names `baseio` or `menet`. IRIX and OpenBSD both find the prefix there |

Nothing IRIX-visible depends on the unknowns. IRIX and the PROM match the prefix anywhere in the record text, so the
dash number, revision and name reach only the text that `hinv -mv` prints.

The card has no PCI subsystem ID of its own to model: the IOC3's configuration space repeats `0x00` to `0x1f` at `0x20` to `0x3f`, so `0x2c` returns the latency word (inferred from the repeat on [the IOC3 page's Octane2 register reading](../ioc3/README.md#octane2-register-reading)).

## Unknown

- Whether a `030-1664-` card was built and how it differs. IRIX and OpenBSD accept the prefix; no listing or capture
  seen shows one. A stock list or `hinv -mv` line naming it would settle it.
- The record part's family (`0x0b` or `0x09`) and whether the bus carries a second part that IRIX does not print. A
  one-wire search on a real card would settle both.
- The traces: the IOC3 to the UART, UART channels to `PORT A` and `PORT B`, and GPIO 6 and 7 to the transceivers. A
  continuity check on a real card would settle them.
- Whether the board drives the SuperIO interrupt on line B (IRIX) or line A (OpenBSD). A continuity check or an
  interrupt trace would settle it.
- What the unpopulated footprint and `SIG` pads carry ([Facts](#facts)). A continuity check would settle it.
- What an MII read returns with no PHY fitted. A register read on a real card would settle it.

## Sources

- IRIX 6.5.30 IP27 kernel, `ioc3.o`: `ioc3_init`, `pci_ioc3_sio_vmc`, `ioc3_attach` and `ioc3_intb_needed`. Read as
  the [IOC3 page](../ioc3/README.md) records them.
- IP27 PROM payload shipped with IRIX 6.5.30: the one-wire record routine and its three callers.
- `hinv -mvv` of an Onyx 350, posted to forums.irixnet.org thread 3009 in July 2021.
- IRIX 6.5.7 source: the IOC3 attach, the IOC3 serial driver and the one-wire reader.
- IRIX 6.5.21, 6.5.22 and 6.5.30 kernels, searched for the prefixes; IP35 PROM 6.210.
- Stock list: comp.sys.sgi.marketplace, 26 January 2004, part 030-1657-003.
- OpenBSD `sys/arch/sgi/pci/ioc.c` and Linux (linux-mips) `drivers/sn/ioc3.c`, public drivers, and Linux `drivers/mfd/ioc3.c`; software expectations only.

## Behaviour checklist

The card adds no register of its own: it is an IOC3 with its serial function enabled, so the chip's pages answer, and this page adds the
card-level facts above ([Facts](#facts)).

| Section | Answer |
|---|---|
| register map | [IOC3 register inventory](../ioc3/README.md#register-inventory); the serial registers the card uses are the serial-port ones on the IOC3 page and [the serial receive timer](../ioc3/ports.md#serial-receive-timer) |
| reset values | [IOC3 reset expectations](../ioc3/README.md#reset-expectations) (the chip's own page records what is and is not known); the card adds none |
| bring-up sequence | [Facts](#facts): the one-wire record read, the `0x30` subdevice word, the two mode-select pins set as outputs and the interrupt-line choice; the serial sequence itself is [on the IOC3 page](../ioc3/README.md#short-answers) |
| interrupts | [Facts](#facts): line B of the slot, Bridge pin `slot ^ 4` (inferred for the card's wiring); only OpenBSD expects line A. The IOC3's interrupt registers are [on the IOC3 page](../ioc3/README.md#register-inventory) |
| DMA and descriptor formats | The serial ring DMA is the IOC3's, unchanged: [IOC3 short answers](../ioc3/README.md#short-answers) |
| byte order | The IOC3's serial ring entries and the Bridge's swap choice are unchanged on this card: [IOC3 short answers](../ioc3/README.md#short-answers) |
| error behaviour | The receive status bits (break, framing, parity, overrun) are the IOC3's: [IOC3 short answers](../ioc3/README.md#short-answers) |
| timing and ordering | [the IOC3 serial receive timer](../ioc3/ports.md#serial-receive-timer) |
| revision differences | Unknown: only `030-1657-003` record revision `A` with an IOC3 rev C is seen (listing and photograph in [Facts](#facts)); whether a `030-1664-` card differs would be settled by a listing naming it. Software: the IRIX 6.5.7 source has no entry for either prefix, so it gives this chip the default word, every function enabled (**established**); the IRIX 6.5.21 IP27 miniroot and 6.5.22 IP27, IP30 and IP35 kernels carry both prefixes and `pci_ioc3_sio_vmc` (**established**) |
| software expectations | [Facts](#facts) |
| pixel formats and arithmetic | Not applicable: a serial-only card has no pixel data |
| algorithms | Not applicable: the card computes nothing beyond the IOC3's serial engines, whose baud-rate arithmetic is on the IOC3 page |
| errata and driver workarounds | Unknown: no card-specific errata or workaround is documented. IRIX and OpenBSD disagree on the interrupt line (IRIX B, OpenBSD A; see [Facts](#facts)), and which the board drives would be settled by a continuity check or an interrupt trace on a real card |
| board wiring | Unknown: the traces named under [Unknown](#unknown), to be settled by a continuity check on a real card. The photographed parts (IOC3, TL16PIR552 UART, 22.000 MHz crystal, two Sipex transceivers, connectors) are in [Facts](#facts) |

Checklist: complete

## Cold read

Last read at 1acf2005df0c on 2026-12-28. This page and the emulator model were read as an implementer would, listing what
is needed to build or review the card: PCI identity, which functions exist, the record's bytes and one-wire part, the
UART clock and registers, the serial mode pins, the interrupt line, what the PROMs and each guest do, and port names.
The page or a page it links answers each of those. The model's record revision `A` and name `PCI_SIO_UFC` match the
captured listing; its barcode is a synthetic value by choice.

What remains needs hardware, and the model picks an answer where it needs one:

- Interrupt line: the model takes line B, as IRIX does.
- One-wire bus: the model carries one DS2505 record part and nothing else.
- UART, connector and mode-select traces, the unpopulated footprint and pads, and the MII read with no PHY.
- Whether a `030-1664-` card exists.
