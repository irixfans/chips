# PCI shoebox: the Origin 2000 PCI carrier assembly

The PCI shoebox is an XIO board for the Origin 2000 and Onyx2. It takes one XIO slot and gives three PCI slots,
built around one Bridge. Names askers use: PCI shoebox, PCI carrier assembly, PCI cardcage, Origin 2000 PCI XIO board,
`PCI_XIO` (the PROM's board name), `PCI-XIO` (the `hinv -mv` board name), `pci_xio` (the IRIX hardware-graph node),
`Origin PCI XIO board` (the IRIX `hinv` line), `pciiox` (the IRIX driver), `KLTYPE_PCI` (the IRIX board type), part
`030-1062`. The PROM types it as board type `0x26`, the PCI shoebox type, through the `030-1062-`
prefix ([the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board)). The Bridge
contract is on [the Bridge page](../bridge/README.md), and the IRIX kernel's `pciiox` routines that register the
prefix and set up the board are in the same page's kernel-routine section.

The Octane's three-slot PCI card cage is a different assembly. It has its own Crossbow port and its own IRIX name.
Its page is [the Octane PCI module page](../octane-pci-module/README.md).

Status: draft, not independently reviewed. It adds no register contract.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Composition and identity

| Property | Grade | Evidence |
|---|---|---|
| The carrier assembly houses up to three third-party PCI boards, two full-size and one half-size, with up to 75 watts of power | established | SGI 007-3456-003, *Origin2000 Rackmount Owner's Guide*, "PCI Carrier Assembly" and Figure 2-11 (printed page 34), re-read. The page calls it the "PCI carrier assembly", not the shoebox. |
| The carrier takes one XIO slot and is built around one Bridge | inferred | the carrier page does not say either. The Bridge follows from the kernel's `pciiox` routine and the real `hinv` listings cited elsewhere in this repository; the single XIO slot follows from the board being an XIO board. |
| The guide's "PCI module" goes in XIO slot 2 (`io2`), which the PROM calls widget 12 | established for the guide's rule, for `io2` (both listings) and for widget 12 (the PROM listing) | SGI 007-3456-003, "XIO Board Slots", printed page 98: "Have the PCI module installed in XIO slot 2". Both real listings below put the board at `io2` and the PROM names its Bridge widget 12. That the guide's "PCI module" is this carrier is inferred, as in the row above; the QEMU model fits the carrier at `io2` on this basis. |
| The PROM types the board as `0x26` through the `030-1062-` prefix | established | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board); the IP27 `pciiox_init` routine registers the same prefix ([the Bridge page](../bridge/README.md)) |
| Part `030-1062-002` is the board named `PCI-XIO` on the `hinv -mv` board line | established | IRIXnet post 32252 (an Onyx2 on IRIX 6.5.30, PROM 6.156), quoted under What real captures show. That it is the Origin 2000 PCI cardcage (`PCI_XIO`) is inferred from the third-party part list alone. The community PCA table transcribes it (see [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board)). The import source calls this "SGI's part-number table", but no SGI primary part list was held here. |
| SGI's driver guide calls the Origin 2000 board at `io2/pci_xio` the "PCI shoebox" | established | SGI 007-0911-180, *IRIX Device Driver Programmer's Guide*, printed page 83, Example 4-1: the comment reads "Path assumes O2000/Onyx2 PCI shoebox installed in first CPU module" above `/hw/module/1/slot/io2/pci_xio/pci/2/base/0`. Re-read: the comment matches, but the example's own text puts the device in PCI slot 1 of an Origin200, so it is a programming example with a path in it, not a statement about this board's hardware. The IRIX source row below is the firmer basis. |
| The `030-1062-` part prefix is the Origin 2000 PCI shoebox | established | the public IRIX 6.5.7 source: the board-part-number table labels the `030-1062-` prefix "O2K PCI Shoebox", a kernel board-type comment calls that board type "PCI shoe box", and the kernel's own PCI-board driver registers its callback for exactly this prefix. The source's board-type name is an internal one and is not repeated here. The kernel's `pciiox` routine ([Bring-up and identity](#bring-up-and-identity)) is the shipped-binary side. |
| That the owner's guide "PCI carrier assembly" is this shoebox | inferred | the guide uses its own name and gives no part; it describes no other PCI option for the module, and part `030-1062-002` is the board at `io2` on a real machine. |
| The IP27 kernel's board list names PCI shoebox for `IP27_BRD_PCI1` and PCI shoehorn for `IP27_BRD_PCI3` | established | OpenBSD `sys/arch/sgi/include/mnode.h` comments. The shoehorn is a separate product; see [the interconnect naming page](../../references/interconnect-naming.md) for the names. |
| The three slots are Bridge PCI devices 0, 1 and 2 | established | the IRIX `pciiox` driver states it and sizes its response buffers for those three devices ([Bring-up and identity](#bring-up-and-identity)). IRIX `hinv` numbers a card's "PCI slot" by its device number on the `pci_xio/pci/N` path. |
| The bus is 64-bit at 33 MHz; LOCK#, SBO# and SDONE are ignored | established | SGI 007-0911, *IRIX Device Driver Programmer's Guide*, "PCI Implementation in Origin Servers" (stated for the Origin and Onyx2 PCI adapter in general) |

## The QEMU model

QEMU builds the carrier as `sgi-pci-carrier` on `sgi-origami` (manual page `docs/system/mips/sgi/hardware/pci-expansion.rst`,
anchor `sgi-pci-expansion-carrier`). It puts one Bridge behind the XIO slot and leaves the three slots empty; the user fits
cards with `-device`. It takes cards at devices 0 to 2 and refuses the rest, which matches the driver, although the model's
comment and manual page still call that an approximation and the shoebox name *inferred*. It reports the part, revision `C`
and name `PCI-XIO` with Bridge revision 3, one of the two pairs seen on real machines ([What real captures show](#what-real-captures-show)).
The barcode is synthetic. The model's Bridge uses its revision only for the identification register, so revision 3 behaves like
the later part; the differences IRIX allows for are under [Revision 3 behaviour](#revision-3-behaviour). Nothing is fitted
on the external flash or SSRAM port: a flash-window read fails and an SSRAM-window read returns ones.

## Not the Octane PCI module

The Octane module and this carrier share a shape (three slots, one Bridge) and not an attachment.

| Property | Grade | Evidence |
|---|---|---|
| Part `030-0952-005` is the Octane PCI card cage, named `XTALKPCI`, on Crossbow port 13 | established, per [the Octane page's identity table](../octane-pci-module/README.md#identity-and-revisions) (37 of 40 public `hinv -mv` barcodes); port 13 from the same captures (`/hw/node/xtalk/13`) | The Octane page owns this row. The shoebox page does not re-read those listings. |
| The two assemblies carry different hinv names | established | `XTALKPCI` for the Octane module ([the Octane page](../octane-pci-module/README.md#identity-and-revisions)), `PCI_XIO` for the Origin 2000 carrier ([What real captures show](#what-real-captures-show)). |
| Components transfer between machines, topology does not | project rule, not a hardware fact | the project's component rule, stated in the import source's terminology. Nothing here transfers the carrier's Bridge revision or device wiring to the Octane module. |

## What real captures show

All rows are **established** on the machines captured; a generalisation to other carriers is inferred.

| Surface | What it prints | Source |
|---|---|---|
| IRIX `hinv -mv` | `Location: /hw/module/1/slot/io2/pci_xio`, then `PCI-XIO Board: barcode EMR505 part 030-1062-002 rev C` | IRIXnet forum post 32252 (an Onyx2 on IRIX 6.5.30, PROM 6.156) |
| IRIX `hinv` | `Origin PCI XIO board, module 1 slot 2: Revision 3`; each card as `PCI Adapter ID (vendor V, device D) PCI slot N` | the same post |
| IRIX `hinv -mv` and `hinv` | `PCI_XIO Board: barcode KDG223 part 030-1062-002 rev E` at `/hw/module/1/slot/io2/pci_xio`, and `Origin PCI XIO board, module 1 slot 2: Revision 4` | Higher Intellect wiki, "SGI Onyx2", sample `hinv` of a three-module Onyx2 |
| PROM `hinv -v` | `PCI_XIO IO Board, Module 1, Slot io2`, then `ASIC BRIDGE Rev 3, (widget 12)`, then one `adapter ID (Vendor V Device D class C subclass S)` line per populated device, here `(pci id 0)` for a Broadcom part and `(pci id 1)` for an Emulex part; no line for an empty position | Nekonomicon thread 16727716 |

The three listings are from different machines, and every carrier sits at `io2`. The IRIXnet and Nekonomicon carriers print
`Revision 3`; the wiki's Onyx2 prints `Revision 4`. Only the Nekonomicon listing also has the PROM line, `ASIC BRIDGE Rev 3`
at widget 12 (the widget number follows from the XIO slot, not from the carrier). In that listing the IRIX board-line number
equals the PROM's Bridge revision for all three board types ([MSCSI page](../mscsi/README.md#bridge-revision-on-the-board)),
so the other board lines are inferred to give the Bridge revision too: part revision C with Bridge 3, part revision E with
Bridge 4. Only the Nekonomicon PROM listing ties cards to a carrier: Broadcom at PCI id 0 and Emulex at id 1. The IRIX
`hinv` adapter lines are not grouped reliably under their board lines. Part revision C is from the IRIXnet listing; the
Nekonomicon listing prints no part for the carrier.

## Bring-up and identity

- The IP27 PROM types the board through the part-number prefix `030-1062-`
  ([classification table](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board)). In IRIX,
  `pciiox_init` registers the callback `pciiox_vmc` for the same prefix. The callback asks the Bridge driver to leave the
  response-buffer split alone and stores whole words `0x00999888` and `0x888` at Bridge widget offsets `+644` and `+652`, the
  even and odd [response-buffer registers](../bridge/README.md#bridge-block-offsets-0x80-to-0x298). **Established** (6.5.30 IP27
  `pciiox.o` and the public IRIX source; [the routine](../bridge/README.md#routines-in-the-ip27-io6o-pciioxo-and-xbridgeo-builds)).
- In the [field layout](../bridge/README.md#bridge-block-offsets-0x80-to-0x298) each word enables three buffers on virtual channel 0
  for each slot: even register, fields 0 to 2 for device 0 and 3 to 5 for device 2; odd register, fields 0 to 2 for device 1.
  Fields 6 and 7 of the even word and 3 to 7 of the odd word are free. The Bridge attach that follows frees the buffers of
  every position with no card. **Established** (decode of the words; the freeing is from the public IRIX source).
- Slot number: the board's slot name (`io2`) and the Bridge's widget number (12) come from where the carrier is plugged in; the Bridge answers at its widget like any XIO widget
  ([the Bridge page](../bridge/README.md#what-identifies-the-chip-and-what-irix-does-with-the-answer)).
- Identity record: the carrier's name, part and revision are inferred to sit on the Bridge's one-wire part, whose record fields are in [the one-wire record section](../bridge/routing-and-diagnostics.md#one-wire-nic-register-fields-commands-and-record-contents). That the carrier's record holds `030-1062-002` rev C is inferred, as [the Octane module page](../octane-pci-module/README.md#identity-and-revisions) also infers for its module: the captures print the name and part, and no dump of the carrier's record is held.
- Interrupts: IRIX's Bridge interrupt-bit routine maps pin A or C of device N to Bridge input N and pin B or D to input `N ^ 4`, **established** ([Octane PCI module page](../octane-pci-module/README.md#interrupt-wiring)
  records the same routine). The shoebox's callback sets no interrupt-bit hint, so this default routine applies to it (**established** from the IRIX source, below). OpenBSD and Linux use the same rule. The carrier's own traces are not held, so the wiring is **inferred** from software that runs on it; a card that uses INTB (an add-in IOC3's SuperIO) is where a wrong rule would show.
- Bridge driver hints: the shoebox callback sets exactly one hint, "fix the read response buffers", so the Bridge driver leaves the callback's buffer split alone. It sets no dual-slot, sub-device, interrupt-bit or hands-off hint
  (the BaseIO, multi-port Ethernet and VME board callbacks do set some of those). No other IRIX 6.5.7 source routine registers a hint for the `030-1062-` part. **Established** from the public IRIX 6.5.7 source; the 6.5.30 `pciiox.o` stores above are the shipped-binary side.

## Workarounds that apply to this board

- **Block transfers on old Hubs.** IRIX stops the Hub's block transfer engines on a node that brings up an XIO board of type
  `0x26` when that Hub is older than register revision 5 (chip revision 2.3). The tunable `bpush_source1` ships as `0x26` and
  `bpush_war_enable` as 1. **Established** (public IRIX source; both values read from the 6.5.30 IP27 kernel; the
  [routine](../hub/README.md) is `bte_bpush_war`). The source comment names the PCI shoebox and shoehorn and a Hub of revision
  2.1. It gives no hardware mechanism.

## Revision 3 behaviour

What IRIX does differently on a Bridge below revision 4, as a carrier of part revision C reports. All are **established** as
software behaviour from the public IRIX source; the hardware fault behind each is stated only where the source states one.

- The direct PIO windows cannot be switched to byte-stream order, so IRIX treats them as word-value order.
- The direct XIO window onto PCI I/O space is unusable (the source calls it broken until revision D), so I/O space is reached
  through the per-device windows.
- Attach clears the PCI retry count in the bus time-out register, to avoid dropping stores.
- Write gathering stays off. Prefetch is honoured when a driver asks for it (the shipped tunables enable prefetch from
  revision 3 and write gathering from revision 4).

## Not yet settled

- **Connector to device number.** Software fixes the set as devices 0 to 2 but no held source says which physical connector,
  including the half-size one, is which. What would settle it: `hinv` from a real carrier with one card, noting its connector.
- **External SSRAM and flash.** Whether the board fits either is not in any held source. IRIX sizes SSRAM by probing, so it
  accepts a board with none ([Bridge page](../bridge/README.md)). What would settle it: a photograph of the carrier's board.
- **Part revisions.** What changed between part revisions C and E, beyond the Bridge revision inferred above, is unknown.
  What would settle it: an SGI change notice or photographs of both boards.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the carrier has no register of its own; its Bridge's map is [the Bridge register page](../bridge/registers.md). Its identity record is in [Bring-up and identity](#bring-up-and-identity) |
| reset values | Not applicable to the carrier, which has no register of its own: the Bridge's [reset expectations](../bridge/README.md#reset-expectations) apply. Board straps are under board wiring |
| bring-up sequence | [Bring-up and identity](#bring-up-and-identity) |
| interrupts | Pin rule in [Bring-up and identity](#bring-up-and-identity) |
| DMA and descriptor formats | Cards DMA through the Bridge and the carrier adds no descriptor of its own: [the Bridge DMA translation section](../bridge/README.md#how-irix-6523-picks-a-dma-translation) |
| byte order | The Bridge's swap rules apply unchanged: [the Bridge byte-order page](../bridge/byte-order.md) |
| error behaviour | The PROM's `hinv -v` lists no adapter for an empty device position ([What real captures show](#what-real-captures-show)); bus time-out and abort errors are the Bridge's ([register inventory](../bridge/README.md#bridge-block-offsets-0x80-to-0x298)) |
| timing and ordering | 64-bit 33 MHz bus ([Composition and identity](#composition-and-identity)); three response buffers a slot ([Bring-up and identity](#bring-up-and-identity)). The driver guide (007-0911) promises that an interrupt handler runs only after the device's earlier writes complete, and no order between other transactions |
| revision differences | Part revision C with Bridge 3 and E with Bridge 4 ([What real captures show](#what-real-captures-show), [Revision 3 behaviour](#revision-3-behaviour)). Unknown: other changes between C and E; would be settled by a change notice ([Not yet settled](#not-yet-settled)) |
| software expectations | [Bring-up and identity](#bring-up-and-identity) and [Composition and identity](#composition-and-identity) |
| pixel formats and arithmetic | Not applicable: a passive PCI carrier has no pixel data |
| algorithms | Not applicable: a passive PCI carrier computes nothing |
| errata and driver workarounds | [Workarounds that apply to this board](#workarounds-that-apply-to-this-board), [Revision 3 behaviour](#revision-3-behaviour), and the fixed response buffers ([Bring-up and identity](#bring-up-and-identity)) |
| board wiring | Devices 0 to 2 (established), interrupt pins by the Bridge default (inferred). Unknown: which connector is which device, and whether SSRAM or flash is fitted; would be settled by a one-card `hinv` and a board photograph ([Not yet settled](#not-yet-settled)) |

Checklist: complete

## Cold read

Last read at af792bb48c49 on 2026-12-28, against this page and QEMU `sgi-origami` 0530deaf1b40. The six earlier
differences between page and model are answered: the slot devices and interrupt rule from the IRIX source and drivers, the
Bridge revisions and identity records from the captures, the revision 3 behaviour from the IRIX source, and the barcode is a
per-board serial that the captures show only being printed.

Hardware-only gaps:

- Which physical connector is which PCI device.
- The carrier's interrupt traces (the rule is inferred from software).
- Whether external SSRAM or flash is fitted, and so what those windows return.
- What changed between part revisions C and E.
