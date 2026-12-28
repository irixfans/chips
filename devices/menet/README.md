# MENET: the four-port Fast Ethernet and asynchronous serial XIO board

The MENET (part 030-0873) is an XIO board for the Origin 2000 and Onyx2. It carries one Bridge and four IOC3s
on the Bridge's PCI bus: four Ethernet interfaces and six asynchronous serial ports. The PROM types it as board
type `0x23`, the Ethernet type, which the [Crosstown page](../crosstown-ktown/README.md) lists with the other classifier
prefixes. The Bridge and IOC3 contracts are on [the Bridge page](../bridge/README.md) and
[the IOC3 page](../ioc3/README.md). This page holds the board's composition, the IRIX words it sets, its
interrupt wiring and its identity record.

Also searched as: MENET, MENET/MSER, 030-0873, "4-port Fast Ethernet adapter with asynchronous serial XIO board",
IRIS 4-Port Fast Ethernet Adapter with Asynchronous Serial XIO Board, `menet` (the IRIX driver and hardware-graph
name), `ef0` to `ef3`,
`tty_1` to `tty_6`, KLTYPE_MENET, INV_O2000MENET.

In the IRIX 6.5.30 IP27 kernel, `menet_vmc` (`IP27boot/menet.o`, 324 bytes at `.text` `0x20`) sets the enable words and
second slots in the table below, and `ioc3_intb_needed` (`IP27boot/ioc3.o`, `0x13e4`) asks for a chip's second
interrupt only when its word has a bit of `0xfa` set, so `0x31` needs it and `0x01` does not (**established**).

Grades on this page (the labels of [AGENTS.md](../../AGENTS.md), with this page's reading of each): **established** means a manual states it, a real listing shows it, or a routine read in full or a driver states it; **inferred** means a reasoned reading, including what a public driver expects; **unknown** means no held source settles it.

## Composition

| Property | Grade | Evidence |
|---|---|---|
| One XIO board: a Bridge and four IOC3s on the board's PCI bus, 128 KB of SRAM per Ethernet path | established | 108-0151-001 pages 1-6 and 1-7, component figure and block diagram |
| IOC3s at PCI devices 0, 1, 2 and 3, each vendor `0x10a9`, device `0x0003` | established | real `hinv -v` listings: an Origin 2000 under IRIX 6.5.4m with one board, and an owner's Origin 2000 under IRIX 6.5 with two boards (both at devices 0 to 3); an Octane listing with `ef1` to `ef4` at PCI 0 to 3 |
| IOC3s at devices 0 to 2 each drive a serial transceiver with two ports and a 10/100 transceiver; device 3 drives only a 10/100 transceiver | established | 108-0151-001 Figure 1-5, page 1-7 |
| Four RJ-45 Ethernet ports, labelled ef0 to ef3, and six mini-DIN8 serial ports, labelled tty_1 to tty_6 | established | 108-0151-001 pages 1-9 to 1-11 |
| Each Ethernet port has a socketed NIC that holds its MAC address | established | 108-0151-001 Figure 1-4 callout, page 1-6; the installation guide says so, but it does not say which one-wire bus the NIC sits on, so the IOC3's own bus question under Unknown stays open |
| A MENET adds six serial ports and four Ethernet interfaces to IRIX's inventory | established | 6.5.4m listing: `tty1` to `tty8` with one BaseIO and one MENET; owner's listing: `tty1` to `tty14` with one BaseIO and two MENETs |
| No clock, keyboard, mouse or parallel port | established | the manual lists no such connector; the IRIX words below have bits 3, 6 and 7 clear. Bit 3 is keyboard and mouse ([BaseIO subdevice word](../baseio/README.md#subdevice-enable-word-irix)). The other two names are **inferred** ([IOC3 boards page](../ioc3/boards.md)): bit 6 the parallel port (the BaseIO page calls it only a candidate), bit 7 the real-time interrupt |
| Fits any XIO slot; the manual recommends odd slots before even, and low before high | established | 108-0151-001 pages 2-4 and 2-5 |
| Interface numbering follows `ioconfig`; `ef0` is the master BaseIO's port, so the MENET's ports take later numbers | established | 108-0151-001 page 2-2, which says the MENET's numbers are usually but not always sequential; the owner's listing numbers the two boards' ports non-sequentially |

## IRIX enable words and interrupts

The IRIX 6.5.30 IP27 kernel routine `menet_vmc` is the Bridge-record callback for the prefix `030-0873-`. It
sets the subdevice word for each IOC3 and declares a second slot for each of devices 0 to 3. The word's bits are
the ones the [IOC3 page](../ioc3/README.md) and the [BaseIO page](../baseio/README.md#subdevice-enable-word-irix)
list: bit 0 Ethernet, bit 3 keyboard and mouse, bits 4 and 5 serial A and B. The other names are **inferred**: bit 1 the generic pins, bit 2 the one-wire block, bit 6 the parallel port, bit 7 the real-time interrupt. The [IOC3 boards page](../ioc3/boards.md) leaves bit 2's meaning unknown. The MENET words leave 1, 2, 3, 6 and 7 clear.

| PCI device | Word | Functions | Second slot (SuperIO interrupt) | Grade |
|---|---|---|---|---|
| 0 | `0x31` | Ethernet, serial A and B | slot 4 | established (word and slot, from `menet_vmc`) |
| 1 | `0x31` | Ethernet, serial A and B | slot 5 | established |
| 2 | `0x31` | Ethernet, serial A and B | slot 6 | established |
| 3 | `0x01` | Ethernet only | slot 7 declared, but no SuperIO interrupt is needed | established (word and no interrupt, from the IRIX source below) |

The interrupt rows follow from the table.

- The SuperIO interrupt of device `d` (0 to 2) reaches Bridge pin `d + 4`. **Established** from the IRIX source, 6.5.7: `ioc3_attach` allocates the SuperIO interrupt on the chip's second (guest) connection with line A when the chip is dual-slot, and the Bridge interrupt mapper sends a slot's line A to Bridge pin `slot` and line B to pin `slot ^ 4`; IRIX declares slots 4 to 7 as the second slots of devices 0 to 3, so device `d` uses slot `d + 4`, line A, pin `d + 4`. The 6.5.30 object agrees ([IOC3 boards page](../ioc3/boards.md)). Linux's default mapping, `slot ^ 4`, gives the same pins. The QEMU model's `MENET_SUPERIO_PIN` follows this rule. No capture shows a MENET interrupt register.
- Device 3 raises no SuperIO interrupt. **Established** from the IRIX source: `ioc3_intb_needed` returns true only when the word has a bit set in generic, keyboard and mouse, serial, parallel or real-time interrupt (the mask `0xfa`), and `0x01` has none, so `ioc3_attach` allocates no second interrupt for it. The pin rule (line A to pin `slot`, line B to pin `slot ^ 4`) is `pcibr_intr_bits` in the same source; see also [the IOC3 interrupt rules](../ioc3/boards.md) and [the IP35 IO9 note](../../questions/ip35-io9-pci-wiring.md).
- Each IOC3's Ethernet interrupt uses its own line A, Bridge pin `d`. **Inferred**, from the Bridge's ordinary
  per-slot rule.

IRIX hangs a dual-slot chip's SuperIO functions on its second slot's vertex, so the serial ports of devices 0, 1 and 2
appear under `.../menet/pci/4`, `pci/5` and `pci/6` and the Ethernet interfaces under `pci/0` to `pci/3`
(**established**, IRIX source). The manual's example listing (108-0151-001, page 2-9) shows the same, except that its
last line reads `pci/7/tty/2`. `ioc3_attach` attaches no serial port to device 3, whose word has no serial bits and who
gets no second interrupt, so that line is read as a misprint for `pci/6/tty/2` (**inferred**). No device answers PCI
configuration at 4 to 7.

The words depend on the part prefix `030-0873-` alone: `menet_vmc` sees no dash number or revision letter, so every
revision of the board gets the same words (**established**).

## Board identity

| Property | Grade | Evidence |
|---|---|---|
| The board's one-wire record names `MENET`, part `030-0873-003`, with board revisions `C` and `J` seen | established | owner's `hinv -vm` on an Origin 2000: `MENET Board: ... part 030-0873-003 rev J` at `/hw/module/1/slot/io8/menet`, and `rev C` at io7 |
| Part `030-0873-004`, rev A, also seen | established | an Onyx2 deskside `hinv -m` (comp.sys.sgi.hardware, 5 June 2004) |
| The record prints at the board's slot location, not under a `pci/N` vertex | established | the owner's listing above; a Cad Duo record prints under its PCI vertex (see [the Cad Duo page](../cad-duo-pci-card/README.md)) |
| The record uses the 64-byte, two-page layout described on [the BaseIO page](../baseio/README.md#board-identity-on-the-bridge-one-wire-bus) | inferred | layout inherited from the BaseIO records; not checked byte by byte for this board |
| The PROM types the board `0x23` (`KLTYPE_MENET`) | established | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board), prefix `030-0873-` |
| `hinv` prints `Origin MENET board, module N slot M: Revision R`, with R 3 or 4 on three real boards. R is the revision field of the board's crosstalk widget ID, that is the Bridge's, not the one-wire record's letter (established, IRIX source: the inventory entry is filled from the widget ID revision) | established | 6.5.4m listing (slot 6, revision 3); owner's listings (slot 7, revision 3; slot 8, revision 4) |
| The hardware-graph slot name is `menet` | established | owner's `Location:` lines; the manual's example path `/hw/module/1/slot/io9/menet/...` (108-0151-001, page 1-12) |

## Other software's view

- **IRIX PROM** types the board from the prefix, records it as an Ethernet board and, in its hardware listing, prints a
  SuperIO controller for the chips at devices 0 to 2 but not for device 3 (**established**, IRIX source).
- **IRIX kernel** treats the four chips alike apart from the enable words. It acts on the IOC3 PCI revision only for
  revision 0 ([IOC3 page](../ioc3/README.md#revision-differences)), so any non-zero revision behaves the same.
- **Linux** takes each chip's subsystem identity from the Bridge record, as `0xc305` for devices 0 to 2 and `0xc306`
  for device 3 (**established**, the driver). These are keys Linux makes up: the IOC3 has no subsystem register, and offset
  `0x2c` repeats the latency word at `0x0c` ([IOC3 page](../ioc3/README.md#octane2-register-reading), **inferred** from
  one Octane2 chip). A model does not need to present them.
- **OpenBSD** reads each chip's own one-wire bus for a part number, takes a `030-0873-` record to mean MENET and then
  gives serial ports to every chip but device 3 (**established**, the driver). IRIX expects no such record on a MENET:
  `ioc3_attach` skips the manufacturing-record search on a MENET's chips because SGI knew they carry none
  (**established**, IRIX source). Without one, OpenBSD would report these chips as an unknown type (**inferred**).

## Where each behaviour lives

The board has no register set of its own: its only programmable parts are the Bridge and the four IOC3s. Each
behaviour below is the chip's, on the chip's page. The board adds the wiring, the enable words and the identity
record on this page.

- **Register map:** the Bridge ([registers](../bridge/registers.md)) and the IOC3 ([registers](../ioc3/registers.md)),
  with the IOC3 window layout in [the IOC3 page](../ioc3/README.md). Each IOC3 sits at PCI device 0 to 3.
- **Reset values and bring-up:** the Bridge's reset expectations are in [the Bridge page](../bridge/README.md#reset-expectations)
  and the IOC3 Ethernet bring-up order in [the IOC3 Ethernet page](../ioc3/ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them).
  The board adds only the installation procedure in the manual: power on, configure the `ef` interfaces and
  `tty` ports, check the LEDs and verify with `hinv` and `find /hw/module` (108-0151-001, section 2.8,
  pp. 2-8 to 2-10).
- **DMA, descriptors and byte order:** the IOC3's Ethernet descriptors and the Bridge's DMA translation, on
  [the IOC3 Ethernet page](../ioc3/ethernet.md#transmit-descriptor-established) and [the Bridge page](../bridge/README.md);
  the Bridge's byte rules are in [the Bridge byte-order page](../bridge/byte-order.md).
- **Error behaviour:** the chips'. The board has no error indication of its own; the panel LEDs show link and activity, not faults.

## DMA, station address and PHY

- **Read response buffers.** `menet_vmc` marks the buffer allocation fixed and writes both of the Bridge's response
  buffer registers, `0x280` (even devices) and `0x288` (odd devices), with three buffers for each of the two lower
  devices and one for each of the two upper ones: devices 0 to 3 get three each, and slots 4 to 7 get one each. No
  virtual channel is used (**established**, the 6.5.30 object's arguments). With the field layout on
  [the Bridge page](../bridge/README.md#against-the-public-drivers), both registers read `0x888999ab` (**established**,
  from the IRIX 6.5.7 allocator).
- **Station address.** `if_efattach` reads the MAC address from the part on that chip's own one-wire bus, for each of
  the four chips, and the attach fails if it cannot (**established**, `IP27boot/if_ef.o`: the call at `0x484` to
  `ef_ioc3eaddr` at `0x73c`, which passes the chip's one-wire and pin-control registers to `nic_get_eaddr`). The part
  families and record layout it accepts are on [the DS2502 page](../ds2502/README.md#what-the-irix-one-wire-reader-reads).
  The manual's socketed NICs, one MAC address each (108-0151-001, Figure 1-4, page 1-6), are therefore taken to be the
  parts on the four IOC3 buses (**inferred**).
- **PHY.** The driver resets the PHY through IOC3 GPIO pin 5 (drive 0, make the pin an output, wait 10 microseconds,
  drive 1, wait 500 microseconds) and then scans MII addresses 0 to 31 for the first PHY it knows: DP83840, DP83843,
  ICS1889, ICS1890, ICS1892 or QS6612 (**established**, `if_ef.o`, `ef_phyprobe` at `0xf20`). Any of them at any address
  satisfies IRIX. That MENET wires pin 5 to each PHY's reset, as the driver assumes for its non-Origin-200 boards, is
  **inferred**. OpenBSD runs the same reset (**established**, the driver). Which part is fitted is unknown.
- **Flash.** The IRIX 6.5.30 IP27 kernel has no Bridge flash driver (the `sflash` driver is built for IP30 only), and
  the IP27 PROM reads its I/O PROM from the flash behind the console board's Bridge (**established**, IRIX source). On an
  Octane, `sflash` probes every Bridge in PCI mode at `0xc00000` and `0xe00000` with an identify command and adds a
  `flash` node only when the expected identity answers (**established**, IRIX source). No software needs a MENET flash
  part; whether one is fitted is unknown.

## Panel LEDs

Each RJ-45 connector has a yellow and a green LED: yellow is on while the port receives, green while it
transmits. Some boards also carry a corner LED that is yellow at 100 Mb/s, green at 10 Mb/s and off with no
carrier (established, 108-0151-001, section 1.2.5, p. 1-11). The manual does not say which chip pin drives each LED.

## Revisions

Parts `030-0873-003` (board revisions C and J) and `030-0873-004` (revision A) are seen. The manual notes that
early boards label the Ethernet ports 0 to 3 and the serial ports 0 to 5 where later ones use `ef0` to `ef3` and
`tty_1` to `tty_6` (established, 108-0151-001, section 1.2.5, p. 1-10). The letter comes from the one-wire record and the
`hinv` number 3 or 4 from the Bridge's widget ID, so they are separate fields. On one owner's machine the C board reads
3 and the J board 4 (established for those two boards); no held source makes that a rule. IRIX sets up every revision
alike, but its Bridge driver does tell revision 3 from 4: below 4 it sets the PCI retry count to zero, leaves programmed I/O
in word-value order without asking for byte-stream order, and will not use the PCI I/O window (**established**, IRIX 6.5.7
source). The last does not touch this board, whose chips are reached through memory space (**inferred**).

## Errata and driver workarounds

No erratum for the board is recorded in a held source. The fixed response-buffer allocation under
[DMA](#dma-station-address-and-phy) is the one board-specific setting in the IRIX driver beyond the enable words and
second slots.

## Unknown

All of these need the physical board; no shipped software depends on any of them beyond the text it prints.

- Board-level timing: the delay from reset release to the chips answering, and the one-wire read time. A logic analyser
  capture of a power-on would settle them.
- Which chip pin drives each panel LED (the manual gives only the colours): a board photograph or schematic.
- Which PHY is fitted and at which MII address: a board photograph, or an MII scan of a real board.
- Whether the board's Bridge has a flash part: a board photograph, or a `find /hw/module` listing from an Octane with a
  MENET showing whether `menet/flash` exists.
- The IOC3 chips' PCI and silicon revision on a MENET. A published PROM listing is carried as showing revision 1
  ([IOC3 boards page](../ioc3/boards.md#pci-revision-and-the-phy), inferred); a configuration read at offset `0x08`
  would settle it.
- Which Bridge revision goes with each board revision letter (C, J, A): inventories from more boards showing both.
- Whether board revisions differ in anything a register dump would show: dumps from boards of different revisions.
- The byte-for-byte contents of the Bridge's identity record. It is taken to follow the BaseIO record's layout; a dump
  of a real board's one-wire memory would settle it.

## Sources

- SGI 108-0151-001, *IRIS 4-Port Fast Ethernet Adapter with Asynchronous Serial XIO Board Installation Instructions*,
  pages 1-6 to 1-12 and 2-2 to 2-5.
- Real listings: an owner's `hinv -vm` on an Origin 2000 under IRIX 6.5 with two boards (a public owner's page);
  an Origin 2000 `hinv -v` under IRIX 6.5.4m with one board (comp.sys.sgi.admin, 23 August 1999); an Onyx2 deskside
  `hinv -m` (comp.sys.sgi.hardware, 5 June 2004); an Octane `hinv` with a MENET (comp.sys.sgi.hardware, 16 October
  2006); an SGI engineer's statement that GIGAchannel XIO slots take MENET boards (comp.sys.sgi.admin, 18 June 2001).
- IRIX 6.5.30 IP27 kernel: `menet_vmc`, `if_efattach`, `ef_phyprobe` and `ioc3_intb_needed`.
- IRIX 6.5.7 source: the MENET, IOC3, Ethernet, Bridge and flash drivers and the IP27 PROM's board discovery.
- Linux `arch/mips/pci/pci-xtalk-bridge.c` and `drivers/mfd/ioc3.c`; OpenBSD `sys/arch/sgi/pci/ioc.c`.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where each behaviour lives](#where-each-behaviour-lives) |
| reset values | [Where each behaviour lives](#where-each-behaviour-lives) |
| bring-up sequence | [Where each behaviour lives](#where-each-behaviour-lives) and [DMA, station address and PHY](#dma-station-address-and-phy) |
| interrupts | [IRIX enable words and interrupts](#irix-enable-words-and-interrupts) |
| DMA and descriptor formats | [Where each behaviour lives](#where-each-behaviour-lives) and [DMA, station address and PHY](#dma-station-address-and-phy) |
| byte order | [Where each behaviour lives](#where-each-behaviour-lives) |
| error behaviour | [Where each behaviour lives](#where-each-behaviour-lives); the board has no error indication of its own |
| timing and ordering | [PHY reset delays](#dma-station-address-and-phy); board-level timing is under [Unknown](#unknown) |
| revision differences | [Revisions](#revisions) |
| software expectations | [Other software's view](#other-softwares-view) |
| pixel formats and arithmetic | Not applicable: an Ethernet and serial board carries no pixel data |
| algorithms | Not applicable: the board performs no computation of its own |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Composition](#composition) and [IRIX enable words and interrupts](#irix-enable-words-and-interrupts) |

Checklist: complete

## Cold read

Last read at 92d882c38f26 on 2026-12-28, against this page, the pages it links, QEMU `sgi-origami` 0530deaf1b40 (the `menet`
preset in `hw/mips/sgi/baseio.c`, `xio-baseio.c`, the IOC3 model and the IOC3 boards manual page): 6 gaps answered (the
response-buffer setup, the station-address parts, the PHYs software accepts, the subsystem identity, the flash probe and
what board and Bridge revisions change), no non-hardware gap left.

Hardware-only gaps, listed under [Unknown](#unknown): board timing, LED wiring, the PHY part and address, the flash part,
the IOC3 revision, the Bridge revision for each board letter, register differences between revisions and the identity
record bytes. The model fills the ones it needs with choices: Bridge revision 4 with board revision J, IOC3 revision 1,
a DP83840A at address 31, no flash and a synthetic record.
