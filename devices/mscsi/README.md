# MSCSI: the four-channel SCSI XIO board

The MSCSI is an XIO board for the Origin 2000 and Onyx2, and for the GIGAchannel of the Origin 200. It carries one
Bridge and four QLogic ISP1040 SCSI controllers on the Bridge's PCI bus. The PROM types it as board type `0x22`, the
SCSI type, which the [Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board) lists
with the other classifier prefixes. The controller contract is on [the ISP1040 page](../isp1040/README.md) and the Bridge
contract is on [the Bridge page](../bridge/README.md). This page holds the board's composition, its listed
revisions and placements, what IRIX prints for it and what is unknown.

Also searched as: MSCSI, MSCSI/A, MSCSI B, 030-0872, 030-1243, 030-1281, "four-channel SCSI XIO board", Ultra SCSI
XIO, XT-SCSI-4P, GIGAchannel SCSI, KLTYPE_MSCSI, QL1040B board.

Status: the board's software contract is read from the public IRIX source and the 6.5.30 IP27 and IP30 `ql` objects.
The wiring that only a schematic or a board can show is listed under [Unknown](#unknown).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Composition and part numbers

| Property | Grade | Evidence |
|---|---|---|
| One XIO board: a Bridge and four ISP1040 SCSI controllers on the Bridge's PCI bus | established | real `hinv` listings: an Origin 2000 PROM `hinv -v` shows an `ASIC BRIDGE` and `adapter PCI-SCSI` at `pci id` 0 to 3 under one `MSCSI IO Board` |
| Part `030-0872-004` is the PCA MSCSI, and part `030-1243-001` is the PCA MSCSI B | established | SGI HMM-408-B, *Origin2000/Onyx2 Illustrated Parts Catalog*, printed and PDF page 33, "XIO Options" |
| Part `030-0872-002` is the board of the Ultra SCSI XIO option (marketing code XT-SCSI-4P) | established | SGI 108-0157-001, *Ultra SCSI XIO Board Installation Instructions*, "About This Guide" (printed page xi) and "Option Components" (printed page 1-1); its "Testing the New Installation" example names the board `mscsi` in the hardware graph (printed page 2-15) |
| Part `030-1281-001` is also an MSCSI board part, and it is the part the Octane's MSCSI carries | established | Origin 200 GIGAchannel `hinv -vm` on the Higher Intellect wiki's Origin 200 page, board at `io2`; two Octane `hinv -mv` listings print `MSCSI Board` with this part at `/hw/node/xtalk/10`, rev D and rev G. That the IRIX driver treats this prefix as the Octane board is under Bus type per channel. Part `030-1243-002` rev A also prints as MSCSI, in one Origin 2000 listing |
| The PROM types all three part prefixes `0x22` (`KLTYPE_MSCSI`) | established | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board), prefixes `030-0872-`, `030-1243-` and `030-1281-` |
| Revisions seen: `030-1243-001` revs A, C, F, G, H, J, L and M; `030-1243-002` rev A; `030-1281-001` revs D and G | established, as a set of specimens; other revisions (for example K) unknown | the project's archive of public `hinv` listings (state of 2026-12-17), including the wiki's Origin 200 `hinv -vm` (rev F at `io4`, rev D at `io2`), the Origin 2000 owner's `hinv -vm` (rev M at `io4` and `io6`), the 2016 two-module Origin 200 `hinv -vm` (Nekochan thread 16731033, rev M) and the December 2001 comp.sys.sgi.hardware owner's inventory (rev G). The first two are retained and re-read in the Library; the others were read in the archive |
| Four SCSI controllers at PCI devices 0, 1, 2 and 3 | established | the Origin 2000 PROM `hinv -v` above, and the wiki's Origin 200 listing |

## Placement and printed names

| Property | Grade | Evidence |
|---|---|---|
| `hinv` prints `Origin MSCSI board, module N slot M: Revision R` | established | the wiki's Origin 200 listing (slots 2 and 4, revision 3, parts rev D and rev F); the Origin 2000 owner's listing (slots 4 and 6, revision 4, both parts rev M). The 2016 two-module Origin 200 listing prints `Revision 4` for rev M boards at `module 2 slot 5` and `slot 6`. Across the archive, the 20 distinct barcodes whose listing prints both the part line and this line show `Revision 3` for revs A, C, F, G, H and J of `030-1243-001`, rev A of `-002` and rev D of `030-1281-001` (10 barcodes), and `Revision 4` for rev L (1) and rev M (9) of `030-1243-001`; the 2016 listing's two redacted-barcode rev M boards also print 4 |
| Origin 200 GIGAchannel placements: `io2` and `io4` in one module | established | the wiki listing. The `io5` and `io6` placements in a two-module system are from the 2016 thread |
| Origin 2000 placement: `MSCSI IO Board, Module 1, Slot io7` | established | the Origin 2000 PROM `hinv -v` in the Nekochan thread "Origin is sick", thread 16727716. Other archived Origin 2000 listings place it at `io3` to `io8` and `io12`; no Origin 2000 listing puts it at `io2` |
| An Origin 2000 never takes a SCSI board in XIO slot 2, which is the PCI module's slot | established for the rule; observed for the placements | SGI 007-3456-003 printed page 98: "Never have a SCSI board installed in XIO slot 2". The Origin 200 GIGAchannel is a different cabinet and takes the MSCSI at `io2` to `io6` (listings above) |
| The Octane's MSCSI sits at Crossbow port 10 | established | the two Octane listings above print `/hw/node/xtalk/10` |

## Bridge revision on the board

| Fact | Value | Grade and evidence |
|---|---|---|
| Bridge revision on the Origin 2000 board | Revision 3 | established: the same listing prints `ASIC BRIDGE Rev 3, (widget 14)`. That thread's IRIX `hinv` prints `Origin MSCSI board, module 1 slot 7: Revision 3` for the same slot |
| Board line equals Bridge revision | the number after `Revision` on the board line is the revision field of the board's widget identification word, which on an MSCSI is its Bridge | established (public IRIX 6.5.7 source): the widget walk reads that word, files the revision field as the board's inventory state, and `hinv` prints the state after `Revision`. The PROM and IRIX listings of one Origin 2000 agree on MSCSI at `io7` (3 and 3), BASEIO at `io1` (4 and 4) and PCI XIO at `io2` (3 and 3) |
| Bridge revision on the rev L and rev M boards | 4, which IRIX calls Bridge revision D | established for the boards listed: the Origin 2000 owner's rev M pair, the 2016 Origin 200 rev M boards and one rev L board print `Revision 4`. That every rev L or rev M board carries it is inferred |
| Bridge revision on the wiki's Origin 200 boards | 3 | established (their board lines) |

IRIX treats a revision 4 Bridge differently from 3 (established, public IRIX 6.5.7 source): below 4 it sets the PCI retry
count to zero at attach and forces word byte order for programmed I/O, and only at 4 does it use the direct Crosstalk
window onto PCI I/O space. These are the Bridge's rules, on [the family page](../bridge/family.md#differences-in-one-place);
nothing MSCSI-specific hangs on them.

## Controller labels

The Origin 2000 PROM listing prints each controller as `adapter PCI-SCSI Rev 5`. The PROM's I/O discovery records, for each
QLogic function it finds, the low byte of the configuration doubleword at offset 8 (the PCI revision ID) as the
component's revision, and the PROM `hinv` prints that byte in hex after `Rev` (established, public IRIX 6.5.7 source for the
IP27 PROM; the shipped 6.156 PROM was not compared). So each controller's PCI revision byte is 5. This is the PROM
line, not the OS `hinv` label `QL1040B (rev. 2)` that [the ISP1040 page](../isp1040/README.md#identity-and-revision) discusses, which names a
version. The two agree with that page's identification of PCI revision 5 as the 1040B version 2.

## Bus type per channel

Each ISP1040 has four GPIO pins that the MSCSI uses to pick a bus and a terminator. IRIX writes `3` to the pin enable
register (PCI `0xb6`), so GPIO0 and GPIO1 are outputs, then the mode to the pin data register (PCI `0xb4`). GPIO2 and
GPIO3 are read. Established: public IRIX 6.5.7 headers and driver, and the same writes and values in the 6.5.30 `ql.o`
(`qlattach` at `.text+0x4640` in the IP27 object and `.text+0x4714` in the IP30 one).

| Pin | MSCSI (A, `030-0872-`) | MSCSI B (`030-1243-`, `030-1281-`) |
|---|---|---|
| GPIO0 (out) | 0 internal bus, 1 external bus | low bit of the mode below |
| GPIO1 (out) | 1 fits the internal terminator | high bit of the mode below |
| GPIO2 (in) | the bus's differential sense | not connected |
| GPIO3 (in) | 0 when the board is in the slot the driver calls XIO1 | the same |

On MSCSI B, GPIO1 and GPIO0 together select: `0` internal single-ended, `1` external single-ended, `2` external
differential without termination, `3` external differential with termination. No shipped path read here writes `2`.

What IRIX writes, by machine and case (`is_channel0` means the controller's registers are mapped at Bridge offset
`0x200000`, the start of device 0's window; that this is PCI device 0 is inferred from that window layout):

| Case | MSCSI A | MSCSI B |
|---|---|---|
| IP27, channel 0, GPIO3 clear | `3`, probe; if no disk answers, `2` and probe again | `3` if differential else `1`, probe; if no disk answers, `0` and probe again |
| IP27, channel 0, GPIO3 set | `3` | `3` if differential else `1` |
| IP27, controllers 1 to 3 | nothing | nothing |
| IP30 (Octane), every controller | `3` | `3` if differential else `1` |

- MSCSI B and the Octane board are sensed before the pins are set. MSCSI A is never sensed in the attach path.
- The differential sense pauses the ISP1040's RISC, sets bit 3 of bus configuration 1 to switch register banks, and reads
  bit `0x0200` of register `0xf6`; set means differential ([the ISP1040 access
  sequence](../isp1040/completions.md#bus-mode-and-gpio-register-accesses-0xf6-0xb4-0xb6)). IRIX also records the sensed
  value for every controller, which `hinv` prints as `single ended` or `differential`.
- On an Origin 200, which includes an MSCSI in its GIGAchannel, the driver also writes enable `1`, data `0` and waits
  100 ms each time it brings a chip up, before the firmware starts (established, 6.5.7 source; [the 6.5.30
  sequence](../isp1040/completions.md)). Attach then writes the mode above. A later chip reset drives channel 0 back to
  the internal bus and attach does not run again (inferred from the two paths).
- The Origin 200 IO PROM does the same write to every QLogic adapter before its bus reset, and if GPIO2 or GPIO3 reads
  set on the adapter at PCI device 1 it limits that controller to fast narrow transfers (established, public 6.5.7
  standalone driver; the shipped PROM was not compared). On an MSCSI outside XIO1 that rule catches device 1
  (inferred). Elsewhere the PROM's driver writes no pin.

| Fact | Grade and evidence |
|---|---|
| On `030-0872-002`, channel 0 is differential or single-ended (autosensing) and channels 1, 2 and 3 are differential only; all four are Fast-20 | established: SGI 108-0157-001, "Option Components", printed page 1-1 |
| At least two of the MSCSI controllers on the wiki's Origin 200 are differential | inferred. That one-module listing prints nine of its fifteen QL1040B controllers as differential, and at most seven of the fifteen sit off the MSCSI boards (two on the IP29, four in the cabinet's PCI openings, one PCI card on the IP29 Bridge) |
| The BaseIO's own two SCSI controllers are single-ended | established, [the BaseIO page](../baseio/README.md#pci-placement-on-a-baseio-g). It is a different board and no evidence for the MSCSI |

## Where each behaviour lives

The board has no register set of its own: its programmable parts are the Bridge and the four ISP1040 controllers.

- **Register map, reset values, bring-up, DMA and byte order:** the controller's mailbox, reset and DMA contract is
  on [the ISP1040 page](../isp1040/README.md#bring-up-order-of-the-prom-driver) and its DMA and byte order on
  [DMA addresses and byte order](../isp1040/README.md#dma-addresses-and-byte-order). The Bridge's registers are on
  [the Bridge page](../bridge/README.md#register-inventory).
- **Interrupts:** each controller raises its PCI interrupt through the Bridge, described on
  [the ISP1040 interrupt section](../isp1040/README.md#interrupts). IRIX connects INTA of the controller at device `n` to
  Bridge interrupt bit `n`, its generic rule (established as what software expects, public IRIX 6.5.7 source; the MSCSI
  has no override).
- **Error behaviour, errata, software expectations:** the controller's, in the same ISP1040 page.

## Revisions

No held source compares the parts and revisions listed above, so what changed between them on the board is unknown. What
software can tell apart:

- The part prefix selects MSCSI A or B behaviour ([Bus type per channel](#bus-type-per-channel)). The revision letter is
  only printed.
- Boards up to rev J carry a revision 3 Bridge and rev L and rev M boards a revision 4 one; rev K is not seen
  ([Bridge revision on the board](#bridge-revision-on-the-board)).

## Board wiring

The four controllers sit at PCI devices 0 to 3 of the board's Bridge (established, listings above).

On the `030-0872-002` board (established, SGI 108-0157-001):

- Two keyed external connectors, the top one carrying channels 0 and 1 and the bottom one channels 2 and 3, with the
  hook actuator at the top (Table 1-1, printed page 1-2). Two Y cables split them into four buses (printed page 1-7),
  each ending in a 68-pin P connector whose differential pinout is Table A-1.
- Figure 1-2 (printed page 1-4) draws a mark `T` on each channel, switched on channel 0 (a terminator on the board,
  inferred: the figure has no legend), a 1 KB flash EPROM and the one-wire part on the Bridge, and 125 KB of SRAM beside
  each SCSI controller.

What the IRIX board code programs for an MSCSI (established, public IRIX 6.5.7 source; the 6.5.30 kernel was
not re-read for this):

- The PROM's board discovery only records a board of the four-channel SCSI type with its slot number. It writes no
  Bridge or controller register for the board.
- The only board-specific Bridge write comes from the QLogic driver's attach path. For every controller on an MSCSI A,
  MSCSI B or Octane MSCSI board it asks for high PCI priority, which sets the real-time bit (`0x200000`, bit 21) in that
  controller's Bridge Device(x) register. On a Bridge revision B the bit is left clear, and on an IP30 the GBR bit
  (`0x4000`) is set with it. Boards without the NIC prefix get no such write. Everything else per slot is the Bridge's
  generic device set-up, which [the Bridge page](../bridge/README.md#register-inventory) covers.
- The controllers' own pin settings are under [Bus type per channel](#bus-type-per-channel).

### Flash window

On an Octane, IRIX's Bridge flash driver probes every Bridge in PCI mode, so the MSCSI's too (established, public IRIX
6.5.7 source; the driver is configured only for IP30). It sets Bridge control bit 31, writes `0x9090` to widget offset
`0xc00000` and reads two halfwords, repeats at `0xe00000` if they are not manufacturer `0x00b0`, device `0x66a8`, then
clears bit 31. With any other answer it adds no flash device. It has no fault handler, so the accesses must complete
(inferred). No Origin path was found that reads an MSCSI's flash window: the IP27 PROM's loader reads the BaseIO's or the
Xbox's.

### Timing and ordering

IRIX orders each controller's set-up as: high priority, differential sense (MSCSI B), pin enable, pin data, then the bus
scan, with no added delay between the data write and the scan (established, 6.5.30 `ql.o`). The Origin 200 reset path's
100 ms wait is above. How long the board's bus switch and terminators take to settle is unknown; a schematic would give
the parts.

## Unknown

All of these need the hardware or its drawings.

- Which of channels 1, 2 and 3 each of PCI devices 1, 2 and 3 serves, and the channels' bus types on parts other than
  `030-0872-002`. The schematic, or an `hinv` listing four `Integral SCSI controller` lines of one MSCSI with its cabling,
  would settle it.
- Which physical XIO slot pulls GPIO3 low (the driver's XIO1). The midplane or board schematic would settle it.
- What the flash window answers. SGI 108-0157-001 draws a 1 KB flash EPROM on the Bridge of `030-0872-002` but gives
  neither contents nor address, and whether later parts keep it is unknown. A read of widget offset `0xc00000` would
  settle it.
- The state of the GPIO pins before software writes the enable register, and whether a chip reset releases them. A schematic
  (pull resistors) and the chip's manual would settle it.
- What changed between the part numbers and revisions, and whether `030-0872-004`, `030-1243` and `030-1281` keep the
  connectors and termination of `030-0872-002`. Install guides, schematics or photographs would settle it.

## Sources

Verification note: the parts catalog page, the Origin 2000 listing in Nekochan thread 16727716, the Higher Intellect wiki page and the Origin 2000 owner's listing (mimgfx) were re-read in their retained copies and match the rows above. The wiki listing's fifteen controllers (nine differential) split as eight on its two MSCSI boards, four on a PCI XIO board and three on the base I/O, which supports the differential-count row. Thread 16731033, the 2001 Usenet inventory and the Octane listings were read in the project's hinv archive (2026-12-17), where the 2016 thread's barcodes are redacted to a placeholder.

- SGI HMM-408-B, *Origin2000/Onyx2 Illustrated Parts Catalog*, printed and PDF page 33, "XIO Options".
- SGI 108-0157-001, *Ultra SCSI XIO Board Installation Instructions*.
- Real listings, each a public `hinv` output:
  - the Higher Intellect wiki's Origin 200 page, a one-module GIGAchannel `hinv -vm`;
  - the Nekochan forum thread 16727716, "Origin is sick", an Origin 2000 PROM `hinv -v`;
  - the Nekochan forum thread 16731033, a two-module Origin 200 `hinv -vm`, posted 9 September 2016;
  - a December 2001 comp.sys.sgi.hardware owner inventory with an MSCSI `030-1243-001` rev G.
- IRIX 6.5.30 `ql.o` for IP27 and IP30: `qlattach` read.
- The public IRIX 6.5.7 source: the `ql` kernel and standalone drivers, the Bridge support and `hinv`.
- The PROM classifier table in [the Crosstown page](../crosstown-ktown/README.md), which is established from disassembly of the IP27 PROM 6.156.
- Existing reviewed contracts: [ISP1040](../isp1040/README.md), [Bridge](../bridge/README.md) and [BaseIO](../baseio/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where each behaviour lives](#where-each-behaviour-lives) |
| reset values | The chips' pages, from [Where each behaviour lives](#where-each-behaviour-lives). The GPIO pins' state at reset: [Unknown](#unknown) |
| bring-up sequence | [Where each behaviour lives](#where-each-behaviour-lives) |
| interrupts | [Where each behaviour lives](#where-each-behaviour-lives), the interrupts bullet |
| DMA and descriptor formats | [Where each behaviour lives](#where-each-behaviour-lives) |
| byte order | [Where each behaviour lives](#where-each-behaviour-lives) |
| error behaviour | [Where each behaviour lives](#where-each-behaviour-lives) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revisions](#revisions) |
| software expectations | [Bus type per channel](#bus-type-per-channel), [Flash window](#flash-window) |
| pixel formats and arithmetic | Not applicable: a SCSI board carries no pixel data |
| algorithms | Not applicable: the board performs no computation of its own |
| errata and driver workarounds | [Where each behaviour lives](#where-each-behaviour-lives) |
| board wiring | [Board wiring](#board-wiring) and the pin table under [Bus type per channel](#bus-type-per-channel) |

Checklist: complete

## Cold read

Last read at 04c8f2ee0cd3 on 2026-12-28, against this page, the pages it links, QEMU `sgi-origami` 0530deaf1b40
(`hw/mips/sgi/baseio.c`, `xio-baseio.c`, `hw/scsi/qlogic-isp.c` and the MSCSI manual page). Answered in this pass: the
GPIO pins and what software writes to them, what MSCSI B changes, which revision IRIX prints and what Bridge revision 4
changes, the flash probe, the interrupt routing, and the Origin 200 pin writes.

Where the model differs from what this page supports:

- The ISP1040 model stores the pin registers as plain words that reset to zero, so GPIO3 reads clear and every MSCSI
  takes the XIO1 path: channel 0 is probed on the external bus, then on the internal one if nothing answers. Return
  GPIO3 set unless the board is in that slot.
- Register `0xf6` is not modelled and reads zero, so every channel is single-ended; `030-0872-002` channels 1 to 3 are
  differential only. The model presents an MSCSI B, on which either is valid.
- The board is always part `030-1243-001` rev F with a revision 3 Bridge. That is one observed board; a rev L or M board
  would need revision 4.
- No flash answers the window, which the Octane probe tolerates.
- The model lets the board into Origin 2000 slot IO2. The configuration rules forbid it; no software check for it was
  found (inferred), and what hardware does there is unknown.

Hardware-only:

- The device-to-channel map for devices 1 to 3.
- Which slot pulls GPIO3 low.
- What the flash window and its second select answer.
- GPIO pin state before the first write and after reset.
- Differences between the parts and revisions, and board-level settle times.
