# Crosstown, KTOWN, Ktown2 and Xtown2: the XIO-over-cable conversion boards

What these four names are, which is a protocol, which a board, which a cable, how an XIO link
changes when it leaves the enclosure, which machines and graphics pipes use them, and what shipped
software can see of them. Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**,
**unknown**; what shipped software does or expects, read from its code or strings, is **established**, and a
claim resting on a single forum post says so and is at most **inferred**. A published `hinv` capture is established for the machine it came from. Each fact names its source. IRIX binaries are named by release, file and offset.
Shipped IRIX headers and scripts are named as provenance only; nothing is copied from them.
Manuals are cited by SGI document number and printed page. Public forum captures are cited by
title or URL.

Names you may be looking for: Crosstown, Xtown, XTOWN, Crosstown2 and Xtown2, "XIO over a cable"; KTOWN or
Ktown, KTOWN2 or Ktown2; the XC chip (Crosstown Converter); the Origin 200's `XBOX_EXT` board; the Octane
"Xtown card"; `VME_XTOWN_9U` and `vme_xtown` for the VME cage cabled the same way.

Facts marked "public IRIX source" come from the public IRIX 6.5.7 tree, in this page's own words. The other
IRIX facts come from the shipped 6.5.30 and 6.5 base media, their headers and their binaries. The public Linux and
OpenBSD trees were searched for `crosstown`, `ktown` and `xtown` (Linux `arch/mips`, OpenBSD
`sys/arch/sgi`) and have no hit. They do carry the widget and board-type scaffolding used below
(Linux `asm/sn/klconfig.h`, `asm/xtalk/xwidget.h`; OpenBSD `xbow/xbowdevs`).

## Summary

| Name | What it is | Grade | Source |
|---|---|---|---|
| XIO | SGI's name for the I/O link. Crosstalk is the same link under SGI's other name. | established as software usage: the public IRIX source's platform-independent crosstalk interface calls its ports and addresses XIO ones. XIO is defined in 007-3439-002 p53 and 007-4311-002 p8, Crosstalk in 007-4311-002 p4; no manual page read equates the two in so many words (007-4311-002 p9 calls Crosstalk an I/O system "compatible with some XIO boards"). Public Linux calls it xtalk | public IRIX source; 007-3439-002 pp28, 53; 007-4311-002 pp4, 8, 9 |
| Crosstown | The XIO protocol carried outside an enclosure: STL levels converted to differential 3.45 V PECL and run over a cable of up to 3 m. Also the name of the board that does it. | established | 007-3439-002 pp53, 73, 93 |
| Crosstown Converter board | A host-side XIO-slot board: an XC chip plus external cable connectors. | established | 007-3439-002 p93 |
| XC (Crosstown Converter) chip | An ASIC that converts STL to PECL and back. | established (existence and function, first generation: 007-3439-002 p92; the IP27 PROM's design notes in the public IRIX source also name it as the converter on a Star Router's external link). No shipped software or public source reads or writes an XC register, so there is no register map to give; routes tried are under [Registers](#registers-on-the-conversion-boards). Whether the Xtown2 converter is an XC part or the Xbridge's own port logic is unknown (see the glossary section) | 007-3439-002 p92 |
| XTOWN | Short name, in the Onyx2 rack guide, for the compute-module XIO board that carries a pipe's cable out. | established | 007-3457-005 pp5, 14, 48 |
| KTOWN | The board in the graphics module that receives the cable and feeds the pipe boards. Origin2000/Onyx2 generation. NIC name `KTOWN`, part 030-1067. | established | 007-3457-005 pp14, 48; irsaudit; captures |
| Ktown2 | The same role for the Origin 3000 / Onyx 3000 / Onyx 350 generation. One per G-brick, two connectors, one per pipe. NIC name `KTOWN2`, part 030-1593. | established | 007-4264-001 pp8, 17, 20; 007-4264-002 pp10, 39; irsaudit |
| Xtown2 | The second-generation cable and port: a differential channel that carries the Crosstalk protocol between a C-brick and an I-, P-, X- or N-brick, and between those and a G-brick. Pronounced "Crosstown two". | established | 007-4311-002 p8; 007-4264-001 p20 |
| Crosstown2 | SGI's longer spelling of Xtown2 in the Origin 3000 and Origin 300 owner's guides. | established | 007-4240-002 pp125, 135; 007-4365-002 pp1, 8 |

The words split cleanly by kind. **Protocol:** none of the four is a new protocol. Crosstown carries XIO and Xtown2 carries the Crosstalk
protocol unchanged (the two names are one link, per the first row); the difference is the physical layer. **Board:** XTOWN
(host side) and KTOWN, Ktown2 (graphics side). **Cable:** the Crosstown cable (first generation) and the
Xtown2 cable (second). **Chip:** XC. The page keeps the manuals' spellings where it quotes them
and uses Xtown2 for the cable and Ktown2 for the board.

## The glossary entries in full

Established, 007-3439-002 printed pages 92 and 93 (glossary):

- "Crosstown Converter (XC) chip" is an ASIC that converts STL protocol to PECL, and vice versa.
- "Crosstown Converter board" is an XIO board that connects the XIO interface to an external
  chassis, "required, for instance, to connect an Origin2000 module to a graphics chassis", and
  it contains an XC chip and connectors for external cabling.
- "Positive ECL (PECL)" is the differential signal level used in external cables for CrayLink
  Interconnect and XIO (Crosstown) interconnections (p98).

Established, 007-4311-002 printed page 4 (glossary): "Crosstown" is listed as "See Xtown". The
same glossary defines Crosstalk as a protocol name and as a single-ended channel that "transfers
data between Xbridge ASICs or between Xbridge and XC chips within a brick". That entry puts an XC chip
inside Origin 3000 bricks, on the single-ended side of Xtown2. It is the only place the second
generation names XC chips. 007-4240-002 p248 (the `ioport` command text) also says "the word XBridge refers to
the crosstown ASIC in the I-, P-, or X-brick", so SGI's own text calls the brick-side Xbridge a
"crosstown ASIC". Whether the Xtown2 converter is a separate XC part or is the Xbridge's own port
logic is therefore **unknown**: the glossary says XC, the owner's guide says Xbridge. 007-4311-002 p8 defines Xtown2 as "a differential I/O channel that uses the
crosstalk channel protocol", 1.2 GB/s one direction and 2.4 GB/s both directions, "pronounced
Crosstown two".

## Electrical and encapsulation difference from in-enclosure XIO

### First generation (Origin 2000, Onyx2, Origin 200)

| Property | In-enclosure XIO | Crosstown | Grade and source |
|---|---|---|---|
| Signalling | STL, SGI's low-swing single-ended CMOS signalling, 2.5 ns cycle, ASIC to ASIC across a midplane | differential 3.45 V PECL on a cable | established, 007-3439-002 pp57, 73 |
| Converter | none | an STL-to-3.45 V PECL converter plus a cable attachment on an XIO board | established, p73 |
| Reach | one midplane | XIO devices "up to 3 meters away" | established, p73 |
| Protocol and width | XIO, 8 or 16 bits programmable per port | the same protocol; the converter changes levels, not the message format. A cable link runs 16 bits at full rate | width programmable: established, p53. "Not reframed": inferred (p57 says STL links "can be buffered with differential ECL transmitters and receivers" to drive cables, and the loopback test below shows packets arriving with their destination unchanged). 16 bits: inferred from the loopback test below |
| Use | any XIO widget | "primarily used to support graphics configurations" | established, p73 |

007-3439-002 p53 says "the electrical interface for XIO is the same as that used by CrayLink
Interconnect", and the PECL glossary entry (p98) says PECL is the differential level used in the
external cables of both CrayLink Interconnect and XIO (Crosstown). Both established as printed. Neither says a
Crosstown cable can be plugged into a router port or the reverse.

Encapsulation. **Inferred** (from the glossary and the Onyx2 rack guide's block diagrams): the XC
chip appears on both ends. The compute-side XTOWN board converts STL to PECL for the cable; the
graphics-side KTOWN converts PECL back to STL for the pipe's boards. The glossary says an
XC chip converts both ways (007-3439-002 p92), but no page says which board does the reverse conversion
on the pipe side. That the KTOWN does it is inferred: the cable plugs into it, and the pipe boards sit in a midplane enclosure of their own.
The manual's word is buffering (007-3439-002 p57), so a level conversion with no new framing is **inferred**.
**Unknown:** how much latency a converter adds; no software depends on it, since the IRIX kernel writes the same
link control value to every live Crossbow port ([Crossbow](../xbow/README.md)).

### The Octane loopback test

**Established** as what the diagnostic does (public IRIX source, the IP30 field diagnostic command `dxb`, "Xtown
card (frontplane) testing"):

- Xtown cards sit in Octane XIO slots at Crossbow ports 9 to 12, joined in pairs by loopback cables. They must be
  in place before power-on. The test also accepts port 13.
- A port is taken to hold a card when its link is alive and the widget-present bit is set. The test resets such
  links through the port's link reset register, sets their link credits to 5, and writes two 64-bit patterns
  uncached-accelerated into the port's widget window. The packets cross the cable, enter the Crossbow at the paired
  port, are routed back to the same destination and circulate until the test ends.
- Performance counter A in destination-link mode counts the micropackets the port sends (the mode adds one per
  micropacket, admin packets excluded: Crossbow specification, link control bits 29:28). The test passes a port
  only if it reaches 90% of one micropacket per 20 ns with no receive errors and no transmit retries.

**Inferred:** one 128-bit micropacket per 20 ns is the 16-bit rate of 800 MB/s, twice what an 8-bit link can
carry, so a first-generation cable link runs 16 bits wide at the in-enclosure rate. The card and cable answer
nothing themselves and pass the destination widget number through, or the packets could not circulate. That an
Octane Xtown card is the same converter as the Origin 2000 XTOWN adapter is also inferred, from the name.


### Second generation (Origin 300/350, Origin 3000, Onyx 350, Onyx 3000)

| Property | Value | Grade and source |
|---|---|---|
| Signalling | differential; carries the Crosstalk protocol | established, 007-4311-002 p8 |
| Cable | a NUMAlink 3 style cable. The Origin 300 guide says the Crosstown2 connection "is made with a NUMAlink 3 cable"; the Onyx 3000 guides draw Xtown2 and NUMAlink as separate cable kinds in the same figures. | established as printed. Interchangeable: **inferred**. 007-4311-002 p39 says a G-brick pipe connects to an I- or X-brick Xtown2 channel "via a NUMAlink cable", and 007-4365-002 p8 says "a NUMAlink 3 cable"; 007-4264-001 p20 and the figure labels of 007-4311-002 p43 call the same connection an Xtown2 cable, and the figures draw the two as separate cable kinds. A text search of 007-4311-002, 007-4240-002, 007-4264-001, 007-4264-002 and 007-4365-002 finds no cable part number, so the part-number comparison cannot be made from them; a cable parts list or a one-wire cable record would settle it |
| Speed | 800 MB/s or 1.2 GB/s each direction. Ports "support two speeds, 800 MB/sec and 1200 MB/sec, which can be selected with software" | established, 007-4240-002 p135 |
| Speed selection | each XBridge port's speed is an L1 NVRAM setting of 400 or 600 MHz, 400 by default; a C-brick takes its Bedrock port's speed from the attached I/O brick; a change prints "reset required"; a brick modified in hardware for a fixed speed refuses it | established, L1 firmware 1.6.0 (`l1.bin` of 6.5.13), `ioport` handler at `0xffe15b88` |
| Speed readout | the L1 `ioport` command reports an I/O port at 400 MHz or 600 MHz; the C-brick (Bedrock) port falls back to 400 MHz when no I/O is attached | established, 007-4240-002 p248. 400 MHz and 600 MHz against 800 MB/s and 1200 MB/s is the inferred pairing (two bytes per clock) |
| Extra signals | the system-control figures label Xtown2 as carrying RS-422 signals: the L1 controllers of the C-brick and the I-, P- or X-brick talk over the same cable | established, 007-4240-002 p71, pp83-84; 007-4311-002 p43 |
| Hot plug | do not plug or unplug while the system runs; "this can hang or crash the entire graphics rack system" | established, 007-4264-001 p21 |
| Ground | a ground-potential difference above 0.5 V between chassis joined by NUMAlink or Xtown2 cables can cause severe damage | established, 007-4264-002 p99 |
| Host interface card | in the P-brick and X-brick a host interface card sits between the Xtown2 connector and the XBridge. Its function is not described. | established (presence, 007-4311-002 p34 figure 3-16); function unknown, see below. Settling test: the card's description in the P-brick and X-brick service chapters of 007-4311-002, or its part number in the one-wire record of a P-brick or X-brick capture; neither is held, so the function stays unknown |

The speed is not one number, and two guides for the same product disagree. The Origin 300 guide
(007-4365-002 p8) quotes 800 MB/s each direction for the Crosstown2 connector that serves a pipe.
For the Onyx 3000 I-brick, the graphics systems guide (007-4264-002 p8) gives two 800 MB/s ports (in each
direction) that reach a C-brick, G-brick or V-brick, while the owner's guide (007-4264-001 p2) gives
two 1200 MB/s Xtown2 ports. The Origin 3000 guides
give 1.2 GB/s for the C-brick and I-brick ports (007-4240-002 pp125, 135), and 007-4311-002 gives
the P-brick 1.2 GB/s and the X-brick 800 MB/s (pp31, 34). The IX-brick block diagram (007-4377-001 p67, Figure 6-2) says
three PIC ASICs support "two 1200- or 800-MB/s Xtown2 XIO ports" and six PCI-X buses, so on that brick the Xtown2 port
logic sits on a PIC, not an Xbridge. All established as printed. The
software-selected 800 or 1200 is a property of the port (p135 above).

## Which machines and pipes use them

| System | Host side | Graphics side | Grade and source |
|---|---|---|---|
| Origin 2000 / Onyx2 rackmount (one to eight pipes, "RealityMonster" multirack) | one XTOWN XIO board per pipe, in a compute-module XIO slot | a graphics module holding a KTOWN with two connectors for pipe 0 and pipe 1 (the upper connector serves the right-hand pipe seen from the rear, the lower the left-hand: 007-3457-005 pp14, 20-22, 31), GE, RM/TM and DG boards | established, 007-3457-005 pp5, 12-14, 29, 47-48. The slot rules are from the Hardware Quick-reference Booklet HMQ-380-C, "Configuring Xtown on Onyx2 Systems", printed pp130-131: XTOWN and IO6G control are spread evenly over the nodes of an 8P/12 module and their Crossbows; in a two-node module N1 controls XIO slots 1 to 6 and N2 slots 7 to 12, in a four-node module N1 takes slots 1, 3 and 5, N2 7, 9 and 11, N3 2, 4 and 6, N4 8, 10 and 12; slot 2 is reserved for the PCI expansion option; at most one pipe per node |
| Onyx2 deskside | none | the pipe sits in the deskside's own graphics slots; no Ktown | the manual's block diagram labels "Graphics slots" (007-3454-005 p9) and neither name occurs in that guide: established. No Ktown record in a deskside capture: inferred, only the guide was read |
| Origin 200 with a GIGAchannel cabinet | a Crosstown board (part 030-1264) plugged into the Origin 200 motherboard; the cabinet's own Crossbow carries a second XIO feed | The cabinet upgrade is an SGI kit (installation instructions 108-0187-001, see [Part numbers](#part-numbers)). No SGI document read here offers a pipe on it. An enthusiast build adds an Xtown XIO board and a KTOWN to an InfiniteReality2 module and reports the pipe in the PROM and IRIX `hinv` | the O200 Crosstown board and the cabinet: established by two public `hinv -vm` captures. The graphics build: inferred (one forum thread), not reproduced |
| Origin 2000 / Onyx2 VME option | an XIO slot, cabled to a VME card cage | a 6U or 9U controller board in the cage, carrying a Bridge chip and a PCI-to-VME bridge; IRIX names it `.../slot/io<n>/baseio/vme_xtown/pci/7/vmebus` | established, IRIX Device Driver Programmer's Guide 007-0911-090 printed pp347-349 |
| Octane | Xtown cards in XIO slots | another Xtown card over a loopback cable, for the frontplane test | established, public IRIX source ([The Octane loopback test](#the-octane-loopback-test)) |
| Origin 300 | a rear connector labelled XIO, the "Crosstown2 connector" | an InfiniteReality pipeline, "at 800 MB/s in each direction" | established, 007-4365-002 pp1, 8 |
| Onyx 350 | an Origin 350 compute module with the same style of external XIO connector | a graphics module with a Ktown2 board; the capture below shows the pipe behind an IX-brick | Ktown2 behind an IX-brick: established by the capture. That the compute module's connector is the Origin 300 one: inferred, no Onyx 350 manual was read |
| Origin 3000 / Onyx 3000 | C-brick `XIO (II)` Crosstown2 connector to an I-, P- or X-brick (or an N-brick) | a G-brick Ktown2 with two Crosstown2 connectors, one per pipe | established, 007-4240-002 pp125, 135; 007-4264-001 pp2, 17, 20; 007-4264-002 pp10, 39, 60, 62 |

Graphics pipes behind a Ktown: the InfiniteReality family (InfiniteReality, 2, 2E, 3 and 4). The
Onyx2 theory-of-operations figure (007-3439-002 p73) shows GE14 and RM7/TM7 boards behind the
KTOWN. The captures below show GE14-4 with KTOWN part 030-1067, GE16-4 (an InfiniteReality3 pipe)
with the same KTOWN, and GE16-4 with KTOWN2 part 030-1593. So the Ktown generation seems to follow the
host generation, not the pipe generation (inferred from those two captures): an InfiniteReality3 pipe has been seen behind either
(**established** for those captures; nothing was read for an InfiniteReality4 pipe on the older board).
`irsaudit` (below) accepts either part for any pipe. The InfinitePerformance V-brick is not a G-brick: 007-4264-002 p8 says the C-brick connects
to it directly and that an I-brick port can reach a C-brick, G-brick or V-brick. **Established**
that no Ktown2 is mentioned for it; **unknown** whether it uses an XC chip (a V-brick `hinv -vm` or L1 capture that lists its interface board settles it).
The Hardware Quick-reference Booklet (HMQ-380-C, printed p251) lists the first-generation path from the host as the host midplane, the XIO
board, the Crosstown cable, the Ktown board, a midplane it calls KCAR and the GE14's XG ASIC (established as printed; that KCAR is the
graphics-module midplane is inferred from its place in that list). The MGRAS, Odyssey and other XIO graphics boards plug straight into an XIO slot and do not use
Crosstown (**inferred**: no manual or capture read ties them to a KTOWN).

### One-wire records and the board tree

**Established** (public IRIX source, the hardware-configuration library `icrash` uses): the KTOWN board plugs into
the GE14-4, and both boards' records are read from the one-wire line on the GE14-4. The records come in no
particular order, and IRIX sorts parent from child by name, so an emulator may put them in either order.

### Captures read

- Onyx2 rack, InfiniteReality3, public forum thread "Onyx2: 24CPU: 8 x 500 MHz 16 x 400 MHz 37Gb of
  RAM" (<https://nekonomicon.irixnet.org/forum/14/16285/1.html>): `Location: /hw/module/1/slot/io3/kona`
  with records `GE16-4` (030-1398-001 rev E) and `KTOWN` (030-1067-001 rev F). **Established** for that
  machine's capture; the board numbers are what the one-wire memory reports.
- Origin 200 with GIGAchannel and an InfiniteReality2 module (two public `hinv -vm` listings, a
  vintage wiki page for the Origin 200 and the forum thread "Building an Onyx 200. Success",
  17 June 2012): `/hw/module/1/slot/io1/MotherBoard` lists `XBOX_EXT` (030-1264-001 rev C) beside the
  `IP29` board; the cabinet at `io7/xbox_dualxtown` lists `XBOX_DUALXTOWN` (030-1252-001 rev F);
  the pipe at `io6/kona` lists `GE14-4` (030-1129-002 rev H) and `KTOWN` (030-1067-001 rev F).
  **Established** for those machines' captures.
- Onyx 350 with an IX-brick, public thread "What to do with some lonely O350's?"
  (<https://forums.irixnet.org/thread-3009.html>): the pipe is
  `/hw/module/001c01/IXbrick/xtalk/10` with a `KTOWN2` record (030-1593-001 rev H). A second public
  Onyx 3000 capture, "Onyx 3000, 12x600MHz, 6GB, dual-pipe IR3 with HD-GVO" (Nekonomicon thread 16719632,
  2008-12-05, <https://nekonomicon.irixnet.org/forum/14/16719632/1.html>), puts the pipe at
  `/hw/module/001c07/Ibrick/xtalk/11` with `KTOWN2` (030-1593-001 rev H) and the second pipe at
  `/hw/module/001c10/Xbrick/xtalk/11`; see [onyx3000-graphics-topology.md](../../platforms/bricks/graphics-topology.md). The second pipe's listing carries no
  `KTOWN2` record at all, though a Ktown2 serves both pipes of a G-brick (007-4264-002 pp39, 62). **Established** for those
  machines' captures: the pipe is a Crosstalk widget at port 10 or 11 of an I/O brick. 007-4240-002 p135
  labels the I-brick's two Crosstown2 connectors `XIO 10` and `XIO 11`, which fits those port numbers
  (inferred; the guide does not say the connector label equals the widget number).

## Part numbers

| Part | Name on the board | What it is | Grade and source |
|---|---|---|---|
| 030-1067-001 (rev F seen) | `KTOWN` | graphics-module Crosstown board, Origin2000/Onyx2 generation | established: the one-wire record in two captures; the prefix is in `irsaudit` 6.5.30 only (the 6.5 base `irsaudit` has the `KTOWN` name messages but no part string) and in a shipped graphics header (`sys/SN/SN0/klhwinit_gfx.h`, 6.5.30) |
| 030-1593-001 (rev H seen) | `KTOWN2` | G-brick Ktown2 board | established: two captures; the prefix is in `irsaudit` 6.5.30 offset `0x188968`. The 6.5 base `irsaudit` does not carry it |
| 030-1264-001 (rev C seen) | `XBOX_EXT` | Origin 200 motherboard's Crosstown (extension) board for a GIGAchannel cabinet | established: two captures. A public part list calls it "XBOX extension board, Gigachannel". The prefix is in the IP27 PROM (6.5.30 and 6.5 base) and a shipped header |
| 030-1252-001 (rev F seen) | `XBOX_DUALXTOWN` | the cabinet's XIO interface board (Bridge, four PCI openings, XIO A and XIO B connectors) | established: captures; part list "XBOX XTALK interface". Meaning of "DUAL": inferred (two Crosstown connectors; the cabinet photographs label XIO A and XIO B) |
| 030-1250 | not seen | the Origin 200 expansion cabinet's "bridge" part in the shipped IP27 header (`XBOX_BRIDGE_PART_NUM`); a seller's Origin 200 parts list and a community part-number table call `030-1250-001` "XBOX PCI backplane" | prefix established (the PROM classifies it as `0x26`, the same board type as 030-1252; the header carries the same three XBOX names for 030-1250, 030-1251 and 030-1252). Role: the header says bridge, the two lists say PCI backplane. **Unknown** which; neither is a capture |
| 030-1251 | not seen | the cabinet's midplane in the shipped IP27 header (`XBOX_MIDPLANE_PART_NUM`); the community table lists `030-1251-002` "XBOX midplane" | named in the header only; it is not in the PROM's prefix list and no capture shows a record. Established that the header names it; role as stated is from the name |
| 030-1380-002 | not seen | `PCA XBOX MIDPLANE O200` in two seller listings; the community table lists it as "? XBOX midplane, O200" | third-party listings only. Two numbers (030-1251 and 030-1380-002) are given for the cabinet's midplane and no source read ties them together. Whether they are two revisions of one board, a replacement part, or two boards is **unknown**; a parts catalogue with supersession data, or the part number silkscreened on a cabinet midplane, would settle it |
| 030-0846-001, 030-1280-001 | not seen | host-side XTOWN: "PCA O2K Crosstown (Xtown) Adapter" (Origin 2000) and "PCA O2K Crosstown B (Xtown) Adapter" (Onyx2) | established: Illustrated Parts Catalog HMM-408-B (December 1999), XIO Options page, printed p35, lists both in its XIO Options table. Neither number appears in any shipped binary or manual read, and no capture shows a host-side XTOWN record |
| 030-1213-003, 030-1221-003 | not seen | Xtown to VME 9U and Xtown to VME 6U adapters | established: HMM-408-B printed p36 lists "PCA Crosstown to VME I/F VME 9U" as 030-1213-003 and "VME 6U" as 030-1221-003 (Origin 2000); the XIO-to-VME option install guide 108-0177-001 lists the 6U board as 030-1221-xxx and the 9U board as 030-1213-xxx. The IP27 kernel's VME bridge data carries the prefixes `030-1213-` and `030-1221-` next to its "PCI Bridge on XIO-VME board is downrev" message (strings found by byte search; the code that uses them was not read), and the IRIX board name `VME_XTOWN_9U` (below) fits the 9U role |
| 030-1566-002 | not seen | "X brick, Xtown" | third-party part list only: **unknown**. HMM-408-B is an Origin 2000 and Onyx2 catalogue and does not list it. Settling test: an Origin 3000 parts catalogue or a one-wire capture from an X-brick Xtown board; a byte search of the held PROM images and the IP27 and IP30 kernels finds it nowhere |
| 013-1839-001 | not seen | Onyx2 InfiniteReality (deskside) midplane | **unknown** beyond the list: one third-party source, and a byte search of the held PROM images and the IP27 and IP30 kernels finds neither this number nor its prefix. The list describes it as an Onyx2 InfiniteReality midplane, not a Crosstown part |
| 018-0579-001, 013-2230-001 | not seen | the first-generation cables: "Cable Assy, DIFF Protected 108in (Ktown to Xtown)" for graphics and "Cable Assy, Xtown 108in with Ground" for VME | established: HMM-408-B printed pp32 and 37 (both 108 inches, about 2.74 m, inside the 3 m reach quoted above) |
| 018-0575-001, 018-0649-001 | not seen | the Origin 200 GIGAchannel upgrade cables: two "CABLE ASSY DIFF PROTECTED 58" (CrayLink-style) cables, 018-0575-001, and one system-to-system ground cable, 018-0649-001, both in kit 561-CHAS-XBOX | established: Origin200 GIGAchannel Upgrade Installation Instructions 108-0187-001, Table 1-2, p. 1-2 (the other kit, HU-CONNECT-XBOX, holds the board and flex cable in its Table 1-1) |
| 030-1273-001 | not seen | the "PCA IP29 XTALK FLEX CABLE" that links the Origin 200 motherboard to the Crosstown board; it is part of kit HU-CONNECT-XBOX, with the 030-1264-001 board, two 040-1807-001 EMI gaskets and four screw locks. The upgrade removes the XTalk jumper board first (Figure 2-3) | established: 108-0187-001, Table 1-1, p. 1-2 and Figure 2-3, p. 2-4 |

The third-party list is the community PCA table at <https://happy-yapph.github.io/sgi-pca-numbers/>. It is a
transcription and nothing in it is graded above inferred without a second source.

## What software sees

### Widget identity and where the pipe appears

- **Established.** The graphics pipe, not the converter, is the widget. IRIX registers its pipe
  driver for the Crosstalk widget with part 0xc102 and manufacturer 0x2aa (the XG widget on the
  geometry board; `kona.a` `kona_init`, 6.5.30). OpenBSD's table names the same identity `KONA 0xc102`.
  Neither the Crosstown XTOWN board nor Ktown2 has a widget part of its own in any shipped source or table read.
- **Established** (captures): the pipe appears in the hardware graph at the slot the cable was
  plugged into (`/hw/module/1/slot/io3/kona`), or at the XBridge port of the I/O brick the cable reaches
  (`.../Ibrick/xtalk/11`, `.../IXbrick/xtalk/10`). A host-side Xtown board gets no inventory line of its own
  (none of the Onyx2, Origin 200 or Origin 3000 `hinv -vm` listings above show one).
- **Inferred** (one public forum post): in the Origin 200 build the BaseIO XIO feed goes through
  the cabinet's Crossbow and back, so a direct Origin 200 to pipe link was not usable there.
- **Inferred.** The link behaves as a transparent extension of one Crossbow or XBridge port: the
  widget behind the cable answers as if in the slot. The evidence is the missing inventory entry plus the
  widget identity above and the [Octane loopback test](#the-octane-loopback-test), where packets circulate through
  two converter cards and keep their destination.

### The one-wire (NIC) identity records

- **Established** (disassembly, 6.5.30 `kona.a` member `kona_edtinit_hip2.o`; the IP35 archive's copy
  carries the same string). The pipe's identity text (built by `nic_xg_vertex_info` from the XG
  one-wire port at widget offset `0x9c`) is a run of records with `Name:`, `Part:`, `Serial:`, `Group:`,
  `Revision:`, `Capability:`, `Variety:` and `Laser:` fields. The parser, `kona_extract_nic_info`
  (offset `0x69c`, 2104 bytes), compares each record's name against five characters `KTOWN` and, if
  it differs, two characters `GE`. A `KTOWN` match (the five-character compare also accepts `KTOWN2`)
  goes to its own slot, `0x788` bytes into the first argument; a `GE` match goes to a slot at `0x490`;
  every other record is skipped. The two slots hold the same field layout.
- **Inferred:** the first argument is the pipe's board state, so the Ktown record is kept next to the geometry-board record.
  In the `kona.a` of both IP27 and IP35, the only other use of that displacement is in the ioctl that copies in a replacement board structure of 1912 bytes: it saves the 76-byte Ktown slot and the 76-byte geometry slot and writes them back afterwards (**established**, disassembly; the purpose is inferred).
  `gfxinit` (which `gfxinfo` is a link to, 6.5.30 `usr/gfx`) carries a bare `KT` string at `0x27d18`, in a run of pipe board labels (`RM0`..`RM3`, `TM0`..`TM3`, `BP`, `DG`, `DGOPT`).
  **Established** (6.5.30 `gfxinit`, `kona_info` at `0x1000acbc`): it prints the record at offset `0x6bc` of the user-space board structure under that label when the `verbose` count is above zero and the board-set type is 1 to 6 (1 to 4 are the HiLo sets; type 0, the IP19/IP25 KONA, prints none). `icrash` prints it as `KT` for the HiLo sets too (public IRIX source). No code that steers behaviour from the record was found.
- **Established** (IP35 PROM, [Kona widget discovery](../../software/firmware/ip35/prom-kona-widget-discovery.md)): the PROM reads the pipe's identity text through the widget's one-wire port at `+0x98`, where the kernel uses `+0x9c`. That both offsets reach one chain is **inferred** from both yielding the same records; a read of both on a real pipe settles it.
- **Established** (`hinv`, `configmon`, `icrash`, 6.5.30): the `KTOWN` string is in `configmon`
  (`0xa3c80`) and `icrash` (`0x1cf8d8`) and in the `kona` archive (`0x52230`), but not in `hinv`.
  `hinv` holds only the lower-case `xbox_dualxtown` name and a generic board line format (name, barcode,
  part, revision). **Inferred:** any `KTOWN Board: barcode ... part ... rev ...` line comes from the
  board record's own name, not from a string in `hinv`.
- **Established** (`gfxtopology`, 6.5.30, a shipped Perl script): it reads `hinv` output, keeps the
  `KTOWN` record per pipe location and prints it among the pipe's boards. It builds the location
  from the same two path shapes the captures show (`/hw/module/N/slot/ioK` on Onyx2; the brick type, `Ibrick`,
  `IXbrick`, `Xbrick` or `Nbrick`, with an `xtalk/<port>` part on Origin 3000). It does not refuse on a missing Ktown.
- **Established** (`irsaudit`, a shipped InfiniteReality audit program, 6.5 base `0x173da0`-`0x173df0`;
  6.5.30 `0x188958`-`0x18a1b8`): it checks the board's one-wire record. The message
  "NIC part number field must be 030-1067-XXX (KTOWN) or 030-1593-XXX (KTOWN2)" lists the two
  acceptable part families; further messages report the record "not programmed correctly" and print
  family, serial, part and name. The 6.5 base program has the name and "not programmed correctly"
  messages but no part-number check string; the two-family check is in 6.5.30. In 6.5.30 the part check compares the first nine characters of the part against each of the two prefixes, and the record loop in `TEST_nicprobe` compares the first five characters of the name against `KTOWN`, so `KTOWN2` passes both (established, disassembly). The program also has a board-name classifier (`0x1003f64c`) that compares whole strings and asserts on a name it does not know. Its two callers (`0x1003fa00`, `0x10040b80`) are only ever passed names the program supplies itself (`GE`, `RM<n>`, `TM<n>`, `DG`, `Midplane`, the literal `KTOWN` and other option boards), never the name read from a record, so a `KTOWN2` record cannot reach it (established, 6.5.30).
- The Ktown board's record is on the geometry board's one-wire line (**established** as above, first
  generation; the captures agree). That the board carries a memory of its own is **inferred**. **Unknown:** its
  device family (the captures print only the family code `0b` for each memory).

### PROM classification of the Origin 200 Crosstown board

**Established** (disassembly, IP27 PROM 6.156 from the 6.5.30 media; the same strings are in the 6.5
base PROM 6.11). The routine at image address `0x1fc41538` (payload mapped at `0x1fc00000`, after
the 4 KB container header) parses a board's identity text record by record and compares each record's
part number against a list of nine-character prefixes. A match sets a board type and a later match overwrites an earlier one:

| Prefix | Board type returned | Meaning | Grade |
|---|---|---|---|
| 030-1250-, 030-1252- | `0x26` | PCI expansion cabinet board | established |
| 030-0734-, 030-1124-, 030-1025-, 030-1244-, 030-1291-, 030-1308-, 030-1389- | `0x21` | base I/O | established |
| 030-1264- | `0x21` | base I/O | established |
| 030-0872-, 030-1243-, 030-1281- | `0x22` | SCSI | established |
| 030-0873- | `0x23` | Ethernet | established |
| 030-0927- | `0x29` | Fibre Channel | established |
| 030-1062- | `0x26` | PCI shoebox | established |
| 030-9999- | `0x2a` | the LINC type (Linux `KLTYPE_LINC`) | established |
| 030-0956- | `0x27` | Linux `KLTYPE_VME` | established |
| 030-0880- | no type returned | the MIO part: flags that a second identity memory is present (public IRIX source) | established |

030-1250 and 030-1252 are two prefixes for one board type: both reach the same assignment (`0x26`), so the PROM does not tell the cabinet's bridge board (030-1250) from its XIO interface board (030-1252); the roles in the part table come from the captures and the shipped header, not from the PROM.

**Established** (public IRIX source): the PROM reads this text from a Bridge's own one-wire register and classifies
that Bridge by it, and the kernel attaches its GIGAchannel flash-PROM inventory to the Bridge whose text carries
030-1252. So software expects `XBOX_EXT` on the Origin 200 motherboard Bridge's line and `XBOX_DUALXTOWN` on the
cabinet Bridge's line. The captures put them at `io1/MotherBoard` and `io7/xbox_dualxtown`, which agrees.

The type values and names are the public Linux board types (`asm/sn/klconfig.h`: `KLTYPE_BASEIO` is
`0x21`, `KLTYPE_HAROLD` is `0x26`, `KLCLASS_IO` is `0x20`). The 030-1264 row is the Crosstown fact:
**established** that the PROM folds the Origin 200's Crosstown board into the base I/O board type, and that in the
captures its record (`XBOX_EXT`) arrives on the same hardware-graph vertex as the `IP29` motherboard record.
The routine compares 030-1264 on its own (IP27 PROM 6.156, from `0x1fc418c0`). **Inferred** why: a later record
overrides an earlier one, and a record that matches nothing on a board with no type yet can mark it as an unknown
I/O board (public IRIX source), so the entry keeps the base I/O typed as base I/O whatever order the two records
are in. A null or empty identity text also yields `0x21` (`0x1fc41568`, `0x1fc41748`). `0x2a` is the type of the
`030-9999-` placeholder part, which the public IRIX source calls the LINC part; it has nothing to do with Crosstown.

### Names in IRIX's board tables

- **Established.** `hinv` carries the lower-case hardware-graph name `xbox_dualxtown` (6.5.30
  offset `0xc140`); a capture shows the slot vertex named after the board record lowered
  (`/hw/module/1/slot/io7/xbox_dualxtown`).
- **Established.** `configmon` (offsets `0x96ab8`, `0x96b58`) and `icrash` (offsets `0x19bd70`,
  `0x19be10`) carry a `vme_xtown_9u` / `VME_XTOWN_9U` pair in the same lower/upper-case table as
  `xtalk_pci`, `quad_atm`, `fibre_channel`, `hippi_serial`. The name reads as a 9U VME chassis
  behind an Xtown link. **Inferred**: it is the VME cage's controller board, which carries a Bridge. The public IRIX source's VME
  driver registers for Bridge one-wire text holding `030-1213-` or `030-1221-`, the two Crosstown-to-VME part
  numbers in HMM-408-B, so the record is on that board's Bridge (established as what the driver expects).

### Kernel and PROM have no Crosstown-specific path

**Established** by string search over the whole 6.5.30 media tree (case variants of `xtown`, `crosstown`,
`KTOWN`): in the IP27 and IP35 kernel directories only `kona.a` matches. The two PROMs carry only the
part-number prefixes above. The 6.5.30 kernel objects also carry part-number prefixes: the VME adapter prefixes (030-1213-, 030-1221-) in `xiovme.o` (IP27 at file offsets `0x718` and `0x728`; IP35 has them too), and the cabinet's `XBOX_DUALXTOWN` prefix 030-1252- in IP27 `kernel.o` (`0x44090`), listed with base I/O prefixes. The code that uses the 030-1252- entry was not read. The public IRIX source agrees: its kernel and PROM have no Crosstown or Xtown state machine, no link-training
routine and no XC register; a port with a cable is probed and brought up like any other (**established** for
that tree).

## Registers on the conversion boards

- No shipped software reads or writes a register of an XC chip, the XTOWN board, KTOWN or Ktown2: none is named
  in a manual, header, binary or the public IRIX source (**established** for those). A Crossbow port's address
  space belongs to the widget at the far end of the cable ([The Octane loopback test](#the-octane-loopback-test)),
  so software has no address to reach a converter register at (**inferred**). A model needs no registers, reset
  values or interrupts for these boards.
- **Established, on the far end (not on the conversion board):** the pipe's XG widget holds the link
  statistics that the InfiniteReality diagnostics read. `irsaudit` (6.5.30 `0x1b50f0`) prints
  "XTalk LLP Statistics" with the operating LLP size ("8-bit" or "16-bit") and the sequence-number and
  check-bit error counts, and its strings show a clear-and-check test of the transmit, receive and
  retry counters. The diagnostic register table in `kpm` (6.5.30 `usr/gfx/KONA/bin/kpm`) puts the link status word
  (`XG_XT_STAT`, LLP-size field bit 5) at XG offset `0x0c`, the widget control word (`XG_XT_CTRL`) at `0x24` and the
  link sequence-number and check-bit error counts (`XG_XT_LLP_LOG`) at `0xa4` (established, `kpm` records at
  `0x100b30e8`, `0x100b32c8` and `0x100b4510`; field meanings are inferred from the names; see the kona repository,
  `devices/xg/registers.toml` at e67353d0). That `irsaudit` prints its statistics from these registers is inferred
  from the matching fields. These report the cable link as the pipe sees it.
- **Established:** the XTOWN or KTOWN identity memory is the only per-board state this page found a driver read (the one-wire records above).

## Unknowns and the test that settles each

None of these is something shipped software depends on.

| Unknown | Why it matters | Discriminating test |
|---|---|---|
| What the Crossbow port reads with a converter board fitted and no cable or no far end | Whether an empty Xtown slot looks empty. A model that shows an empty port is making a choice. | `hinv -v` and a PROM-monitor read of the port's status on an Onyx2 with an uncabled XTOWN. The public IRIX source and the captures were searched; none shows the state. |
| Converter latency in either generation | Timing only. | A published XC datasheet or SGI patent, or a timed uncached read through a cable pair against the same widget in a slot. |
| What the P-brick and X-brick host interface card does, and whether the brick-side converter is an XC chip or the Xbridge's own port logic | Whether a second-generation converter has state of its own. 007-4311-002 names XC chips; 007-4240-002 p248 calls the Xbridge the "crosstown ASIC". | A part number or schematic for the card. The X-brick L1 registers only `POWER` and `LOGIC` EEPROMs ([X-brick](../../platforms/bricks/xbrick.md)), so no software identifies it. The IX-brick's Xtown2 ports are on PIC ASICs (007-4377-001 p67), with no card named. |
| What the L1 drives onto the port from its stored speed | Only a brick-level model would care. | A trace of the L1's power-on use of settings `0x2a`, `0x2b`, `0x2e` and `0x2f` (L1 1.6.0, readers near `0xffe39590`), which was not done for this page. |
| Whether a second pipe's one-wire line lists the shared Ktown record (Onyx2 rack, two pipes on one graphics module) | The Ktown serves both pipes (007-3457-005 p14). | A `hinv -vm` of such a rack; none is held. On the Onyx 3000 capture only the first pipe lists `KTOWN2`. |
| Whether a direct Origin 200 to pipe link works | Topology of the unsupported Origin 200 graphics build. | A capture of an Origin 200 with a pipe cabled from the Crosstown board. The only report (one forum post) says the base I/O feed passes through the cabinet's Crossbow, so it does not. |
| Which cabinet board carries the Bridge, and so whether `030-1250` is the "PCI backplane" of the parts lists | Naming only: software expects `030-1250-` or `030-1252-` on the cabinet Bridge's line. | The cabinet Bridge's board silkscreen. |
| What the letters K and X stand for | Naming only. | A document that expands them. None read does, and no source read names them. |

## Disagreements between sources

- The Origin 300 guide (007-4365-002 p8) says the Crosstown2 connection "is made with a NUMAlink
  3 cable at 800 MB/s". The Origin 3000 guide (007-4240-002 p135) says Crosstown2 ports support 800 MB/s and 1200 MB/s,
  and 007-4311-002 gives the X-brick 800 MB/s and the P-brick 1.2 GB/s. The Onyx 3000 owner's guide (007-4264-001 p2)
  gives the I-brick two 1200 MB/s ports, while the Onyx 3000 graphics systems guide (007-4264-002 p8) gives the same
  brick 800 MB/s ports: two guides for one product disagree, and the software-selectable speed is the likely reconciliation (inferred).
- 007-3439-002 p73 prints "(KTOWN)" after "Crosstown" for the conversion board in a sentence about an XIO slot being occupied, and its figure puts KTOWN on the graphics side. The Onyx2
  rack guide (007-3457-005 pp5, 14) names two boards: XTOWN on the compute side, KTOWN on the graphics side. This page follows the rack guide.
  The manual's single "(KTOWN)" can be read as the whole link.
- 007-4311-002 spells the second-generation channel Xtown2, 007-4240-002 and 007-4365-002 spell it
  Crosstown2, and 007-4264-001 uses Xtown2 for the cable and Ktown2 for the board. All are SGI usage for the
  same thing (007-4311-002 p8).
- The [naming audit](../../references/interconnect-naming.md) table now rates `ktown` established as an SGI term.
  Published manuals (007-3439-002 p73, 007-3457-005 pp14, 48) and shipped binaries (`irsaudit`, `kona.a`,
  `configmon`, `icrash`) name it.

## Related pages

- [Crosstalk (XIO) link and widget](../crosstalk/README.md) for the link layer that Crosstown and Xtown2 carry.
- [Interconnect naming audit](../../references/interconnect-naming.md) for the names used here.

## Sources

Manuals (SGI document number, printed pages):

- 007-3439-002, Origin and Onyx2 Theory of Operations: 53, 57-58, 73, 75-76, 84-85, 92-93, 98.
- 007-3457-005, Onyx2 rackmount owner's guide: 5, 8-9, 11-14, 29, 31, 47-48, 52.
- 007-3454-005, Onyx2 deskside owner's guide: 9 (graphics slots).
- 007-4264-001, Onyx 3000 series owner's guide: 2, 4-5, 8, 11, 17, 20-21, 58.
- 007-4264-002, Onyx 3000 series graphics systems guide: 8, 10, 18, 39, 60, 62, 99.
- 007-4240-002, Origin 3000 series owner's guide: 71, 83-84, 125, 135, 248.
- 007-4311-002, Origin 3000 technical guide: 4, 8, 34, 39-40, 43.
- 007-4365-002, Origin 300 owner's guide: 1, 8.
- 007-4377-001, Altix 3700Bx2 User's Guide, IX-brick chapter: 67 (names the Xtown2 XIO ports and the PIC ASICs).
- HMM-408-B, Origin 2000, Onyx2, Cray Origin 2000, and MetaRouter Systems Illustrated Parts Catalog (December 1999): Graphics Boards p31, Graphics Board Cables p32, XIO Options p35, XIO-to-VME Adapter Options p36, XIO-to-VME Adapter Cables p37.
- 108-0177-001, Origin and Onyx2 VME option installation guide: the 6U and 9U interface board part numbers.
- 007-0911-090, IRIX Device Driver Programmer's Guide: 347-349 (VME on Origin2000).
- Crossbow ASIC specification (link control, performance monitor mode).
- HMQ-380-C, Hardware Quick-reference Booklet (Origin and Onyx2 Series): "Configuring Xtown on Onyx2 Systems", 130-131, and the XBOW-to-GE14 path, 251 (read from a clean text copy of the booklet; Tables 41 and 42 give slot-to-node ownership and the optimal XTOWN placement for an 8P/12 module, which this page does not reproduce).

IRIX 6.5.30 media (and 6.5 base where stated), by file: `sbin/hinv`, `usr/sbin/configmon`, `usr/bin/icrash`,
`usr/diags/IR/bin/irsaudit` (also 6.5 base), `usr/gfx/gfxtopology`, `usr/cpu/sysgen/IP27boot/kona.a` and
`IP35boot/kona.a` (member `kona_edtinit_hip2.o`), `usr/gfx/gfxinit` (SHA-256 `2eec8716`), `usr/cpu/firmware/ip27prom.img` (PROM 6.156; 6.5 base PROM 6.11),
`usr/cpu/firmware/ip35prom.img`, shipped headers `sys/SN/SN0/klhwinit.h` and `klhwinit_gfx.h` (part-number prefixes only).
L1 firmware 1.6.0 from the 6.5.13 media (`l1.bin`, SHA-256 `b69671dd`; addresses are at the image load address `0xffe00000`).
Public IRIX 6.5.7 source: the crosstalk interface, the SN PROM's board classification, the SN kernel's I/O graph, the
VME driver, the `icrash` hardware configuration library and the IP30 `dxb` diagnostic.

SHA-256 prefixes: `hinv` `4f430d6c`, `configmon` `10f3629b`, `icrash` `dbf12348`, `irsaudit` 6.5.30 `57830d1c`
and 6.5 base `00f0ddea`, `gfxtopology` `3ece1eb9`, IP27 `kona.a` `0b4e51c8`, IP35 `kona.a` `c2726515`, 6.5.30
`ip27prom.img` `0dbd5d5f`, 6.5 base `ip27prom.img` `2247a76e`.

Public trees: Linux `arch/mips/include/asm/sn/klconfig.h` (board types), OpenBSD `sys/arch/sgi/xbow/xbowdevs` (`KONA 0xc102`).

Public captures: the Onyx2 rack thread (Nekonomicon 16285), "Building an Onyx 200. Success" (Nekonomicon,
17 June 2012), the Higher Intellect vintage wiki page "SGI Origin 200", "What to do with some lonely O350's?"
(irixnet thread 3009), "Onyx 3000, 12x600MHz, 6GB, dual-pipe IR3 with HD-GVO" (Nekonomicon), the community
PCA list (happy-yapph.github.io/sgi-pca-numbers).

## Behaviour checklist

The four names are level-converting boards and a cable. They carry another device's protocol and have no registers of their
own that any shipped software reads, so most rows point at what software sees of the widget behind the link.

| Section | Answer |
|---|---|
| register map | [Registers on the conversion boards](#registers-on-the-conversion-boards) |
| reset values | No software-visible state: no shipped software or public source reads or writes anything on the boards ([Registers](#registers-on-the-conversion-boards)) |
| bring-up sequence | [Kernel and PROM have no Crosstown-specific path](#kernel-and-prom-have-no-crosstown-specific-path) |
| interrupts | None of their own that software handles; the pipe's and the VME board's interrupts arrive as the far widget's ([Registers](#registers-on-the-conversion-boards)) |
| DMA and descriptor formats | Not applicable: the conversion boards pass Crosstalk packets and hold no descriptors; the widget behind the cable owns any DMA ([Widget identity and where the pipe appears](#widget-identity-and-where-the-pipe-appears)) |
| byte order | [First generation](#first-generation-origin-2000-onyx2-origin-200): the converter changes levels, not the message format (inferred), so byte order is the Crossbow's and the widget's |
| error behaviour | [Registers on the conversion boards](#registers-on-the-conversion-boards) for the link statistics the pipe reports, and [Second generation](#second-generation-origin-300350-origin-3000-onyx-350-onyx-3000) for hot plug and ground limits |
| timing and ordering | [The Octane loopback test](#the-octane-loopback-test) for first-generation width and rate, [Second generation](#second-generation-origin-300350-origin-3000-onyx-350-onyx-3000) for speeds and their selection; converter latency is unknown and no software depends on it |
| revision differences | [Electrical and encapsulation difference](#electrical-and-encapsulation-difference-from-in-enclosure-xio) and [Part numbers](#part-numbers) |
| software expectations | [What software sees](#what-software-sees) |
| pixel formats and arithmetic | Not applicable: the boards forward packets and never interpret pixel data |
| algorithms | Not applicable: level conversion only; no computation is described for the XC chip |
| errata and driver workarounds | [Kernel and PROM have no Crosstown-specific path](#kernel-and-prom-have-no-crosstown-specific-path): no workaround exists in shipped software |
| board wiring | [Which machines and pipes use them](#which-machines-and-pipes-use-them) |

Checklist: complete

## Cold read

Last read at 332069ab46ec on 2026-12-28 against the QEMU model (`sgi-origami` `a92743acb4c0`), which has no
converter device: cables are wiring, and the boards show only as one-wire records. The XC register and reset
question, the cable's width and rate, speed selection, record order, the print conditions, the name classifier,
the cabinet's one-wire line and the VME board were closed from the public IRIX source, the L1 firmware,
`gfxinit` and `irsaudit`.

Hardware-only gaps: the port state of an uncabled converter, converter latency, the P-brick and X-brick host
interface card and converter part, a second Onyx2 pipe's Ktown record, a direct Origin 200 pipe link, which
cabinet board holds the Bridge, and the board numbers known only from parts lists.

Where the model differs from this page:

- The G-brick's Ktown2 presents no board record (`g-brick.yaml`); the Onyx 3000 capture lists `KTOWN2`
  030-1593-001 rev H on the first pipe's line.
- On the Onyx2 rack both pipes list the Ktown record (`onyx2-rack.json`); the page leaves the second unknown.
