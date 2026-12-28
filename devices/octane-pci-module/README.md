# OCTANE PCI module (the Octane PCI card cage)

The OCTANE PCI module is the optional three-slot PCI card cage of the Octane and Octane2. It takes its own
Crossbow port, separate from the four XIO option slots, and carries one Bridge. The Bridge's register contract
is in [bridge-family.md](../bridge/family.md). The port and the Bridge's presence behind it are already on the
[XBow family page](../xbow/family.md) and the Bridge page. This page adds the module's physical slot layout and
its electrical limits, which the chips repository did not record. Names askers use: OCTANE PCI Module, Octane PCI
card cage, PCI Card cage (the Technical Report's name), `XTALKPCI` (the `hinv` board name, part `030-0952`),
Octane PCI expansion, XIO PCI cage (not the one-slot [PCI shoehorn](../pci-shoehorn/README.md) and not the Origin 2000
[PCI shoebox](../pci-shoebox/README.md)).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Slots

- **Count and size.** The module takes at most three boards, full or half size. The allowed mixes are two full
  and one half, one full and two half, or three half. The guide allows boards with extra-long I/O connectors.
  **Established**: SGI *OCTANE PCI Module Installation Guide* 007-3547-001, printed page 3.
- **Software names equal physical positions.** The top slot is PCI ID #1, the middle slot is PCI ID #2 and the
  bottom, half-size slot is PCI ID #3. The guide says the physical and software designations are the same.
  **Established**: 007-3547-001, printed page 13 and Figure 1-10.
- **Slot N is Bridge configuration device N.** **Established**, in two steps. The guide says the physical slot
  and the software slot are the same number, shows the module's `ioconfig.conf` rows as `/xtalk/13/pci/1` to
  `pci/3`, and says that number "matches the PCI slot identification number in the PCI module" (007-3547-001 printed
  pages 13, 65 and 68). IRIX's Bridge driver probes configuration device n at widget offset `0x20000 + 0x1000 * n`
  and names what it finds `pci/n` (IRIX 6.5.7 source); the only slot hints the IP30 startup code gives are for the
  system board's widget 15. So a card in slot 2 answers as device 2. How the board's traces make that happen
  (which address line feeds each IDSEL) does not show to software.
- **Board numbering and connectors.** A photographed module has three connectors, silk-screened 1 at one side and 3
  at the other. All three are identical 64-bit, 5 V-keyed PCI connectors (three contact fields, long, short,
  long). **Established** for that one unit (seller photograph, listed as `013-2304-001`,
  [dbgweb.com](https://dbgweb.com/catalog/product/013-2304-001/)); its assembly revision cannot be read. It also shows
  a fan and a second, smaller board with a heatsinked chip beside the compression connector; no marking on that chip
  is visible.

## Power and environment

- **Signalling environment.** The module is a 5-volt system. **Established**: 007-3547-001, printed page 3.
- **Power budget.** The total for all boards on all rails must not exceed 45.0 W, which is 15.0 W per board on
  average. **Established**: 007-3547-001, printed page 3.
- **Per-rail maxima.** Table 1-1 of the same guide gives these per-rail limits:

  | Rail | Maximum current | Maximum power |
  |---|---|---|
  | 3.3 V | 10.0 A | 33.0 W |
  | 5.0 V | 9.0 A | 45.0 W |
  | 12.0 V | 1.5 A | 12.0 W |
  | -12.0 V | 0.3 A | 3.6 W |

  **Established**: 007-3547-001, printed page 3, Table 1-1, as printed; the *Octane Workstation Owner's Guide*
  007-3435-004 prints the same table (Table C-22, printed page 314). The 12.0 V row is inconsistent in the guide itself:
  1.5 A at 12 V is 18 W, not the 12.0 W it prints (the other three rows multiply out). Which of the two figures is the
  intended one is unknown; an SGI correction or the module's power design would settle it. The four printed power maxima add up to 93.6 W, which is more than the
  45.0 W total. The guide states the total as the sum over all rails, so the total is the binding limit and the
  rail figures are ceilings for each rail. The guide does not say how the two combine beyond that.
- **Power is a published rating.** The module reports nothing about its load.

## Mechanical

- Boards with extra-long I/O connectors fit through an opening in the I/O door. **Established**: 007-3547-001,
  printed page 3.

## Identity and revisions

| Property | Value | Grade | Source |
|---|---|---|---|
| SGI name | "OCTANE PCI Module"; the Technical Report calls it the "PCI Card cage" | established | 007-3547-001 title and text; *OCTANE Technical Report* printed page 3-10 and section 3.1.5.2 |
| Assembly part and board name | `030-0952-005`, `hinv` name `XTALKPCI` (no underscore; the one-slot adapter's is `XTALK_PCI`) | established | 37 of 40 distinct module barcodes (the other three are `-007` and `-009`, next row) in public `hinv -mv` captures of Octane and Octane2 machines (53 inventories print a module board line, in the project's hinv archive of 2026-12-17); SGI's part list also names `030-0952-005` "Octane PCI card cage" |
| Revisions seen | `-005` revisions A (2 barcodes), B (4), C (7), D (6), E (18); `-007` rev B (1); `-009` rev A (1) and rev B (1) | established, as a set of specimens; later or other revisions unknown | the same captures |
| Barcode form | three letters and three digits, for example `KLA035` | established | the same captures |
| Marketing number | `013-2304-001` | inferred, weak | one reseller title; not legible on a photographed unit |
| One-wire record | on the Bridge's one-wire line (widget offset `0xb4`): name `XTALKPCI` with the part and revision above | established; no raw dump held | IRIX's Bridge driver builds the board's `hinv` record from that register (IRIX 6.5.7 source), and the PROM passes the same register to its listing code ([below](#limits-software-sees-and-what-irix-and-the-prom-show)); [Bridge page](../bridge/README.md) for the record layout |

`hinv -mv` prints the board under its location, `/hw/node/xtalk/13`, as ` XTALKPCI Board: barcode KLA035 part 030-0952-005 rev E`. Without
the module there is no `xtalk/13` entry.

## Crossbow port and the Bridge on the module

- **Port 13.** The module's own Crossbow port is 13; the four XIO slots are 9 to 12. **Established**: all 40 barcodes sit at `/hw/node/xtalk/13`;
  007-3547-001 Table 3-1 shows `ioconfig.conf` rows `/hw/node/xtalk/13/pci/N`; *OCTANE Technical Report* printed page 7-5 ("one port to PCI bus and four
  ports are open"). One XIO link joins port 13 to the rest of the machine (Technical Report printed page 2-19 and its block diagram). The machine-level
  view is on the [XBow family page](../xbow/family.md).
- **One Bridge.** The Technical Report (page 2-19) says the Octane has two Bridge ASICs, one for the built-in peripherals and a second that "provides an
  interface to four PCI bus slots". **Established** that one Bridge-class widget sits behind port 13. Linux treats a Bridge (part `0xc002`, manufacturer `0x036`)
  or XBridge (`0xd002`, `0x024`) at ports 9 to 15 as a PCI host (`ip30-xtalk.c`, whose widget probe walks 15 down to 9). For the `-005` assembly the
  1997 report describes, Bridge rather than XBridge is **inferred** from "Bridge ASIC". For `-007` and `-009` it is **unknown**.
- **Revision.** **Unknown.** `hinv -mv` prints no ASIC line for any board. The onboard Bridge is revision 3, which is revision C ([Bridge family page](../bridge/family.md): captured Octane `hinv` lines), which says
  nothing about this one: the photographed PCI shoehorn carries revision D, so Bridges on one machine need not match, and the assembly spans revisions A to E.
  The PROM's `system` command at the Command Monitor prints it ([below](#limits-software-sees-and-what-irix-and-the-prom-show)); no capture of it is held. IRIX maps a card's PCI I/O window only on a Bridge whose revision word is at least `0xc0024`
  (revision 4, D; [the window rules](../../software/kernel/bridge-pci-driver-windows.md)), **established**. A model that reports revision 3 for this widget therefore makes IRIX fail
  I/O-window mappings on the module. Choose 4; that is a model-author choice, not evidence for the hardware.

## Slot device numbers

| Slot | Position and size | Device number | Grade |
|---|---|---|---|
| PCI ID #1 | top, full size | 1 | established |
| PCI ID #2 | middle, full size | 2 | established |
| PCI ID #3 | bottom, half size | 3 | established |

The reasoning is under [Slots](#slots). Nine public `hinv` captures show a Cad Duo (`PCI_ENET`) at `pci/1` (three captures,
two distinct barcodes), `pci/2` (two) or `pci/3` (four), and one of the `pci/3` captures also shows a `PCI_SIO_UFC`
board at `pci/2`, so all three slots are seen populated. The Technical Report's "four PCI bus slots" (page 2-19)
conflicts with the guide, the photograph and every capture.

Devices 0 and 4 to 7 have no connector. No capture lists a function there (**established** for the captures), so
nothing on the module answers at them (**inferred**). A configuration read there is an empty-slot read: IRIX guards it
with a bus-error handler and also takes a vendor ID of `0xffff` as empty (**established**, IRIX 6.5.7 source); what
the Bridge returns is on [the Bridge page](../bridge/README.md#unclaimed-cycles-the-master-time-out-and-window-behaviour).

## Interrupt wiring

Device N: INTA and INTC reach Bridge interrupt pin N, INTB and INTD reach pin `N ^ 4`, so slot 1 uses pins 1 and 5, slot 2 pins 2 and 6, slot 3 pins 3 and
7. **Inferred.** Two public drivers agree on this default (OpenBSD `xbridge.c`: `xbridge_intr_map`, and the "interrupts" part of the file's opening comment, give pins B and D of devices 0 to 7
sources 4 to 7 then 0 to 3; Linux `pci-xtalk-bridge.c`, `int_mapping[slot][1] = slot ^ 4`), and IRIX's `pcibr_intr_bits` applies it (below). Both drivers also override it per
board (Linux for the IP27 BaseIO and the IP30 system board, both to pin 4, and the Origin 200 board to pin 3; OpenBSD notes that the wiring of pin B may vary and routes an onboard IOC3's pin B to the first empty slot), so it is a property of each board's traces and no trace of this module is held; a rule that matches every
platform is not independent evidence for this one. The Bridge's pins send an XIO interrupt packet to HEART (widget 8); which bit is the OS's choice,
established for Linux's code and unknown for IRIX. The Bridge's own interrupt registers are on [the Bridge page](../bridge/README.md#register-inventory). Cards that use INTB (an add-in IOC3's SuperIO) are where a wrong rule would show.

SGI's guide shows one board in slot 3 with keyboard, mouse and Ethernet ports (007-3547-001 printed pages 65 and 68).
IRIX's IOC3 driver enables exactly those on an `030-1155-` card and takes its keyboard and mouse interrupt on INTB
(**established**, IRIX 6.5.7 source), so IRIX waits for it on pin `n ^ 4`. A module wired otherwise would not have
worked with such a card. **Inferred**: the guide does not name the card.

## Limits software sees, and what IRIX and the PROM show

- Bus speed up to 33 MHz (Technical Report page 2-21); 5 V signalling; "PCI-64" slots (Technical Report page 1-2). All
  three connectors are 64 bit ([Slots](#slots)), so the slots are 64 bit (**inferred** from one photograph and the
  report; the upper data lines were not traced). Whether a 64-bit card is told so at reset is **unknown**: revision 2,
  C and D Bridges do not assert REQ64# themselves ([Bridge family page](../bridge/family.md)), so it depends on logic
  on the module. A configuration read of a card's bus-width status, or a board trace, would settle it.
- `hinv`: `PCI Adapter ID (vendor V, device D) PCI slot N` for each card, N from 1 to 3; the onboard Bridge's devices are slots 0 to 3, so a module card
  repeats a number the onboard devices use. A card with an identity record gets its own `Location: /hw/node/xtalk/13/pci/N` line (a Cad Duo shows `PCI_ENET`). **Established.**
- Flash window: the IRIX flash driver attaches to every Bridge-part widget in PCI mode, this one included. With the
  flash write enable set it stores the identify command and reads two halfwords at `0xc00000`, and if the ID does not
  match does the same at `0xe00000`, with no bus-error guard (**established**, IRIX 6.5.7 source;
  [IP30 flash page](../../platforms/ip30/flash.md#bit-31-on-the-ip30-bridge-settled)). So with nothing fitted, neither
  the stores nor the loads may raise a bus error, and the loads must not return the flash's ID. Whether the module fits
  a part, and what an empty select reads, is **unknown**: no source held names one ([the Bridge page](../bridge/README.md)).
  A read of widget 13 offset `0xc00000` on a module would settle it, with the repository owner's approval.
- `/etc/ioconfig.conf` rows `/hw /node /xtalk /13 /pci /N` (007-3547-001 Table 3-1, **established**).
- The PROM's own listing for widget 13: plain `hinv` at the Command Monitor prints `PCI Bus: XTALKPCI (13)` and then one
  `PCI Device: slot N vendor 0x... part 0x... rev R` line per card, with no Bridge line (**established**: two `>> hinv` transcripts, the
  comp.sys.sgi message `1122019988.056728.192720@f14g2000cwb.googlegroups.com`, card in slot 2, and Gentoo bug 568912, card in slot 1; the
  shipped `IP30prom.bin` 6.5 Rev 4.17 holds the `PCI Bus` text and, at file offset `0x96da8`, the `slot %d vendor 0x%x part 0x%x rev %d` format).
  In the project's hinv archive 56 `hinv` files name `XTALKPCI`: 53 carry the IRIX `XTALKPCI Board` line and three are short listings in this
  PROM form, none with an `ASIC BRIDGE` line.
- The Command Monitor also has an unlisted `system [-d]` command ("System info"; table entry at `0x9fca338c`, routine
  `0x9fc33c90` in PROM 4.17). After the system board's chips it walks widgets 14 down to 9 and prints `xtalk 0x%x` for each port that passes its link test (`0x9fc6b0d4`), then by part number: for `0xc002`, `bridge(rev %c)` with the letter formed from
  the identification revision (`0x40` + revision, so 4 prints D), then passes the one-wire register at
  widget `+0xb4` to the routine that prints the board record (its body not read); for an XBridge (`0xd002`), `unknown widget partno` (**established**, `0x9fc33fdc` to `0x9fc34048` and
  `0x9fc340d8` to `0x9fc34100`). One capture of it from a machine with the module settles the revision and Bridge
  against XBridge. The PROM's widget probe reads the module's window only if the Crossbow link is alive
  ([xio-slots](../../platforms/ip30/xio-slots.md#how-the-prom-probes-widgets)).
- Software behaviour: IRIX's `pcibr_intr_bits` (IP30 `unix` `0xa800000020049bdc`, read in full; the IP27 kernel's copy at `0xc000000000078108` is identical)
  takes the device number `n` kept at byte `+0x21c` of the device record, maps pin A or C to Bridge input `n` and pin B or D to input `n ^ 4`, and returns 0 when `n`
  is not below the slot count passed in. A board may override it through `pcibr_hints_intr_bits` (`0xa8000000200499c8`), but nothing in the IP30 kernel calls that function (no call site in its disassembly), and the kernel registers no board callback for `030-0952-` (the string is absent; `030-1062-` and `030-1275-` are present, so the search can find a prefix). The IP30 startup code's only Bridge hints are for the system board's widget 15 (device 2 hosts slot 4). So no IRIX hint overrides the pin rule for the module (**established**, shipped IP30 kernel; the 6.5.7 source has no such callback either).
  IRIX maps a cage Bridge's PCI I/O window only when its revision word is at least `0xc0024` (revision 4) or the chip is an XBridge (**established**). That its memory and configuration windows work on any revision is **inferred** from the compares read ([the window rules](../../software/kernel/bridge-pci-driver-windows.md)). So shipped software expects revision 4 or later for I/O on this module. That is an expectation, not a reading.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | The module has no register of its own: its Bridge's map is [the Bridge register page](../bridge/registers.md) and the port and widget are under [Crossbow port and the Bridge on the module](#crossbow-port-and-the-bridge-on-the-module) |
| reset values | The module adds none: they are the Bridge's ([reset expectations](../bridge/README.md#reset-expectations)). Which revision's apply is unknown; a `system` capture from a machine with the module would settle it |
| bring-up sequence | [Slot device numbers](#slot-device-numbers) and [the PROM's probe order](../../platforms/ip30/xio-slots.md#how-the-prom-probes-widgets); the Bridge sequences are on [the Bridge page](../bridge/README.md#software-expectation-sequences) |
| interrupts | [Interrupt wiring](#interrupt-wiring) |
| DMA and descriptor formats | Cards DMA through the Bridge; the module adds no descriptors. Translation: [the Bridge page](../bridge/README.md#how-irix-6523-picks-a-dma-translation) |
| byte order | The Bridge's swap rules apply unchanged: [the Bridge byte-order page](../bridge/byte-order.md) |
| error behaviour | The Bridge's: an empty device is [an unclaimed cycle](../bridge/README.md#unclaimed-cycles-the-master-time-out-and-window-behaviour), which software guards ([Slot device numbers](#slot-device-numbers)). With no module fitted or a dead link the PROM and IRIX list nothing at widget 13. Unknown: the value a real empty-device read returns; a guarded read at device 4 with the owner's approval would settle it |
| timing and ordering | [Limits software sees](#limits-software-sees-and-what-irix-and-the-prom-show) (33 MHz); the link-up timing is on [the XBow family page](../xbow/family.md#training-and-timing) |
| revision differences | [Identity and revisions](#identity-and-revisions) |
| software expectations | [Limits software sees](#limits-software-sees-and-what-irix-and-the-prom-show) |
| pixel formats and arithmetic | Not applicable: a passive PCI carrier has no pixel data |
| algorithms | Not applicable: a passive PCI carrier computes nothing |
| errata and driver workarounds | No driver workaround specific to the module: IRIX registers no board hint for it ([Limits software sees](#limits-software-sees-and-what-irix-and-the-prom-show)). No erratum is documented in the installation guide or the Technical Report pages held; an SGI errata or release-note page for the module would settle whether any exists |
| board wiring | [Slot device numbers](#slot-device-numbers) (established) and [Interrupt wiring](#interrupt-wiring) (inferred) |

Checklist: complete

## Unknown

- The Bridge revision, and whether later assemblies carry a Bridge or an XBridge: a `system` capture from a machine
  with the module.
- The interrupt pin wiring beyond the inference above: a board trace, or a card using INTB observed under IRIX.
- Whether the module drives REQ64# at reset: a board trace or a 64-bit card's status.
- Flash parts on the two selects and what an empty one reads: a read at widget 13 offset `0xc00000`.
- What a real empty-device configuration read returns: a guarded read at device 4.
- The 12 V power figure: an SGI correction or the module's power design.

Every read of a real machine needs the repository owner's approval. The open-question entry is
"Octane PCI module and HEART" in [questions/README.md](../../questions/README.md).

## Sources

- SGI *OCTANE PCI Module Installation Guide* 007-3547-001, printed pages 2, 3 (size, quantity and power, Table 1-1), 13 (Figure 1-10 and the slot-designation
  sentence), 65, 66 and 68 (the `ioconfig.conf` table and its reading). PDF pages run 12 above the printed ones.
- SGI *Octane Workstation Owner's Guide* 007-3435-004, printed page 314.
- IRIX 6.5.7 source (Bridge and flash drivers, IP30 startup) and the IP30 PROM 4.17 image.
- SGI *OCTANE Technical Report*: printed pages 1-2, 2-19, 2-21, 3-10, 6-14, 6-15 and 7-5.
- Public `hinv -mv` captures of Octane and Octane2 machines, a public Linux tree (`arch/mips/pci/pci-xtalk-bridge.c`, `arch/mips/sgi-ip30/ip30-xtalk.c`) and OpenBSD `sys/arch/sgi/xbow/xbridge.c`.

## Cold read

Last read at 92d882c3 on 2026-12-28, against this page, the pages it links, QEMU `sgi-origami` 0530deaf1b40
(`hw/mips/sgi/board-pci-expansion.c`) and the PCI expansion manual page: 8 gaps answered (slot to Bridge device,
connector width, where the board record lives, what the flash selects must not do, reset values, empty-device and
dead-link behaviour, the PROM listing that shows the revision, and the software case for the INTB pin), 6
hardware-only, 1 model approximation listed below.

Hardware-only gaps are the [open list](#unknown).

Where the model differs from this page (model work, not open questions):

- Every slot is driven as 32 bit; the connectors are 64 bit.

The model's other choices (revision 4, board revision E, a synthetic barcode, all-ones reads and failing writes on the
empty flash selects) fill hardware unknowns or meet the requirements above. The manual page still rates the slot
numbering as inferred.
