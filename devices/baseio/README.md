# BaseIO and BaseIO-G: the XIO I/O board of the Origin 2000 and Onyx2

Status: **research draft, not independently reviewed.** The board is an XIO board, not an ASIC, so this page
holds no register contract of its own. It records the board's composition, PCI placement, interrupt wiring,
panel connectors and the one-wire identity records that IRIX reads, and it says which of those facts the
[IOC3 page](../ioc3/README.md) and the [Bridge page](../bridge/README.md) already hold.

Names askers use: BaseIO, BASEIO (the `hinv` board name), BaseIO-G, IO6, IO6G (the IRIX and PROM board names), Origin 2000
base I/O board, Onyx2 base I/O, MediaIO or MIO (the daughtercard), `baseio` (the IRIX hardware-graph node).

A BaseIO connects to a Crossbow through a Bridge. A 32-bit PCI bus behind the Bridge carries one IOC3 and two
SCSI controllers. The BaseIO-G, the Onyx2 variant, adds a MediaIO daughtercard (MIO) with a second IOC3 and a
RAD1 audio ASIC. The Origin 200 has no BaseIO card: its System Board is integrated, and nothing here applies to it.

Scope: the Origin 2000 and Onyx2 XIO boards, BaseIO (IO6) and BaseIO-G (IO6G). Boards that carry the same IOC3 and ISP1040 parts
but are not these cards are on other pages: the Origin 200 IP29 system board (part 030-1244-001; its IOC3 interrupt input and
board record are on the [IOC3 boards page](../ioc3/boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses)
and the [Bridge routing page](../bridge/routing-and-diagnostics.md)), the Origin 300 IO-8, the Origin 3000 I-brick IO7 and the Fuel
base I/O (an IOC3 and other parts behind an XBridge head: [IOC3 boards](../ioc3/boards.md), [IP35 platform](../../platforms/ip35/address-map.md)), and the
optional XIO boards [MENET](../menet/README.md) and [MSCSI](../mscsi/README.md).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. What a driver or kernel does, read
from its code or disassembly, is **established**: it says what software expects of the hardware, not
what the hardware does, and a kernel reading not yet re-read in this repository stays at that rating
(reference [8]).

## Sources

Numbered references are at the end of the page. The most-cited ones are the SGI Origin and Onyx2 Theory of
Operations (007-3439-002, cited as [1]), the Onyx2 Deskside owner's guide (007-3454-005, [2]), the Hardware
Quick-reference Booklet (HMQ-380-C, [3]), owner `hinv` and PROM listings ([4], [5], [14], [15]) and the public
IRIX 6.5.7 source ([16]).

## Assemblies and part numbers

| Assembly | Part and revision seen | Grade | Notes |
|---|---|---|---|
| Plain BaseIO, server version | base board 030-1124-002 rev J | established ([5]) | The Origin 2000 server board. One `hinv` board line, name `BASEIO`. The IRIX kernel and Linux also match the prefix `030-1023-` for the same plain board; no `hinv` line with that part is held, so which boards carry it is unknown (a published `hinv -m` with a `030-1023` board settles it). |
| BaseIO-G (IO6G), graphics version | base board 030-0734-002 rev N | established ([4]) | Carries the MIO connection. Revisions K and N are both seen, with an earlier base board 030-0734-001 listed in a parts catalogue (community list, not a vendor document). |
| MediaIO (MIO) daughtercard | 030-0880-003, rev G on one owner's unit; silkscreen rev F and rev E on two photographed units | rev G established ([4]); the photographed revisions inferred | Fits only the BaseIO-G. Standard BaseIO has an MIO expansion connector but no MediaIO is fitted to it [1]. |
| Genlock daughtercard | 030-1101-001 | inferred (photograph) | Fitted on some units; the photographed stack carries one. |

The plain BaseIO and the BaseIO-G differ in more than the MIO: the plain board has no keyboard or mouse port
[3], so an Origin 2000 that runs a graphics pipe with a local console needs the BaseIO-G. Owner reports of
Origin 2000 IMPACT systems that fit a BaseIO-G beside the graphics board are inferred from those reports and
from the plain board's missing ports ([6]). One owner reports soldering PS/2 connectors onto a plain board
instead, which is a field modification and not a board revision.

Plain boards of revision J ([5]) and revision M ([14]) are both listed. The Bridge on a BaseIO reads revision 3 or 4:
IRIX prints `Origin BASEIO board ...: Revision 4` for two rev M plain boards [14] and `Revision 3` for another BaseIO
[17], and the PROM prints `ASIC BRIDGE Rev 4` for a BaseIO-G [15] (established for those machines). Other revision
differences between boards are unknown.

## Slot and Crossbow widget

A BaseIO sits in XIO slot IO1. The Crossbow widget number of IO1 depends on the chassis (established, IRIX 6.5.7
source [16]; the PROM and kernel name slots from these tables):

| Chassis | IO1 widget |
|---|---|
| Origin 2000 and other modules whose first Crossbow is numbered 0 | `0x8` |
| Onyx2 deskside | `0xf` |
| Origin 200 GIGAchannel cabinet | `0x9` |

A BaseIO-G listing with `widget 15` at `io1` agrees for the Onyx2-style enclosure [15].

## PCI placement on a BaseIO-G

The owner's `hinv -v` output for a BaseIO-G on an Origin 2000 gives the Bridge's PCI slots [4]:

| Bridge PCI slot | Function | PCI vendor:device | Grade |
|---|---|---|---|
| 0 and 1 | QLogic QL1040B SCSI controllers, rev 2, single-ended | `0x1077:0x1020` (ISP10x0 family) | established ([4]) |
| 2 | Board IOC3 | `0x10a9:0x0003` | established ([4]) |
| 4 | no function listed | none | established ([4]) |
| 6 | MediaIO IOC3 | `0x10a9:0x0003` | established ([4]) |
| 7 | RAD1 digital audio ASIC | `0x10a9:0x0005` | established ([4]) |

The "rev. 2" in the SCSI row is IRIX's version name for the chip, not the PCI revision byte. The IP27 PROM's `hinv`
prints the byte, and on a BaseIO-G it lists `adapter PCI-SCSI Rev 5` at PCI ids 0 and 1 and `adapter IOC3 Rev 1` at
ids 2 and 6 [15] (established for those machines; the PROM's line is read on the
[MSCSI page](../mscsi/README.md#controller-labels)). A plain BaseIO's IRIX `hinv` line `ef0, version 1, module 1,
slot io1, pci 2` [14] gives the same IOC3 revision (inferred that `version` is the PCI revision).

The IOC3 has no subsystem ID register of its own: its window repeats the first 32 configuration bytes at `0x20`
([IOC3 boards page](../ioc3/boards.md#configuration-space-and-the-chip-window); inferred for this board from the Octane2
reading). The IDs Linux reports are made up by its Bridge driver. The SCSI controllers' subsystem IDs are unobserved
(unknown; a PCI configuration dump of a real board settles them).

RAD1 sits at slot 7 on this listing. The register contract in `devices/rad1/registers.toml` names PCI device 5, but that
is the device number the IP30 driver registers for its own PCI audio board. It is not a slot number, and this
page does not change it.

The owner's `hinv` does not show a PCI function for the genlock card, so the listing does not say whether that
unit had one fitted. The listing shows no function at slot 4. The [IOC3 page](../ioc3/README.md) covers
the chip's own functions behind each slot.
The `hinv -v` lines print each function's PCI adapter vendor and device in decimal: vendor 4215, device 4128 for the SCSI controllers (`0x1077:0x1020`, the QLogic ISP10x0 family), vendor 4265 device 3 for the IOC3s (`0x10a9:0x0003`) and vendor 4265 device 5 for RAD1 (`0x10a9:0x0005`). The second listing in the owner's thread covers only this board's Bridge and shows no other function, so the five slots above are the whole of it (established, [4]).

## PCI placement on the plain BaseIO

The two QLogic SCSI controllers are at Bridge PCI devices 0 and 1 and the board IOC3 is at device 2. A `hinv -v` of a
system with two plain BaseIOs (part 030-1124-002 rev M) lists that set twice and no other function for them [14]
(established for that machine, matching the lines to the two boards). The plain board has no genlock position, MediaIO
IOC3 or RAD1, so devices 4, 6 and 7 are empty (inferred). IRIX's set-up for the standard board also names device 2
(established, [16]).

## Chips on the board

These come from published photographs of two MediaIO-bearing units and one base board [7]. Chip markings
read from photographs are inferred until a board is read directly.

- Board IOC3: LSI L2A0366, marked SGI 099-0126-003 rev C. The MediaIO carries a second IOC3 with the same mark.
- RAD1: LSI L2A0470, marked RAD1 REV B, SGI 099-0142-002. It sits beside the MediaIO's IOC3, not on the base board.
- Audio section on the MediaIO: a Cirrus Logic CS8412-CS AES3/S-PDIF receiver, a Texas Instruments TLC320AD58
  stereo codec, and a Cirrus Logic CS3310-KS digital volume control. One unit shows a single CS3310; a claim of
  three is not confirmed.
- Time-of-day part on the base board: ST M48T35Y Timekeeper NVRAM (the SNAPHAT SOIC variant, read from board photographs; 32 KiB, which matches the figure's "TOD/32KB NVRAM" [1]).
- Flash on the base board: AMD AM29LV800B, 1 MiB, marked so on one photographed unit [7] (the figure draws a 1 MB flash EPROM with a serial-number region on the Bridge's flash port [1]). The speed grade is **unknown**. The boot-sector arrangement follows from the software, below.
- Flash parts software accepts: IRIX's flash code takes a 16-bit AMD part with ID `0x01`/`0x22da` and 8-bit 1 MiB parts
  (AMD `0x01`/`0xd5` or `0xad`, Hyundai `0xad`/`0xd5`, ST `0x20`/`0xf1`) [16]. For `0x22da` it erases fifteen 64 KiB
  sectors and then, for the last 64 KiB, sectors starting at `0xf0000`, `0xf8000`, `0xfa000` and `0xfc000`: 32, 8, 8 and
  16 KiB, a top-boot layout (established as what software expects). The shipped IP27 PROM accepts a longer list of
  identities ([Bridge page](../bridge/README.md)).
- Board IOC3 support parts drawn in Figure 2-25 [1]: a 64K by 18 SSRAM, the Timekeeper above, a Super I/O that carries the
  two serial ports (SERA and SERB), the IOC3's one-wire part, and the MII link to the MC34440 PHY. No photograph shows the
  base board's Super I/O marking, so its part is **unknown** (a close photograph of the base board settles it). The Bridge has
  its own one-wire part.
- An 18.432 MHz oscillator is drawn beside the IOC3 in Figure 2-25 [1] (established for the drawing; that it clocks the serial ports is inferred).
- Two HV51-100 crystal oscillators near the audio section, at 11.2896 MHz and 12.288 MHz. These are 256 times
  44.1 kHz and 256 times 48 kHz, so the pair covers both audio families (arithmetic; the oscillators' use is inferred).
- An earlier revision of this section named a Cirrus CS4297 AC'97 codec on the MediaIO. No such marking is
  legible in any photograph, and that identification is wrong.
- Two Analog Devices SSM2142 balanced line drivers are claimed in one source but are not visible in either set of
  photographs. **Unknown.**
- The split of the AES3 and ADAT paths among RAD1, the CS8412 and the TLC320AD58 is **unknown**.

- SCSI: the controllers are QLogic parts, as in the placement table above, each with its own SRAM. Figure 2-25 of [1] draws one controller
  through a differential transceiver, but the owner's `hinv` and the Onyx2 guide [2] both give single-ended. The
  difference may come from the standard BaseIO's drawing versus the BaseIO-G's hardware. No guest-visible effect
  of it is known. **Unknown.** The manual's feature list gives one external single-ended wide SCSI port and one internal
  Fast-20 SCSI port ([1] printed page 67, established), and Figure 2-25 draws two SCSI controllers, so one controller per port is inferred. PROM listings
  of BaseIO-G machines put the module's disks (target 1 upward) and CD-ROM (target 6) under PCI id 0 [15], so device 0
  drives the internal bus and device 1 the external connector (inferred).
- **Board layout (Theory of Operations, Figure 2-26; inferred from the figure).** One SCSI controller is cabled to the midplane connector and the other to a board-edge connector; the BaseIO-G variant also draws the MIO connector. The figure does not name the SCSI parts.
- **MIO block diagram (Figure 2-27 of [1]; inferred from the figure).** The MIO daughtercard's connector joins the 32-bit parent PCI bus to the MIO IOC3 and to the RAD1 audio ASIC. The MIO IOC3 fronts a Mach5 Super I/O the same way the board IOC3 fronts its own Super I/O: the keyboard and mouse leave the IOC3, and the parallel port and both serial ports leave the Mach5. RAD1 drives the audio ports through the TLC320AD58 stereo codec and the CS8412-CS AES3 receiver, and a one-wire board-identity part sits on the MIO IOC3. SGI's text gives most of the audio functions to RAD1. The Linux table's PCI subsystem ID for the MIO IOC3 is `0xc301` (serial ports and PS/2, no Ethernet or clock; inferred from software, [the IOC3 page](../ioc3/README.md)). No photograph shows a legible Mach5 marking, so the Mach5 rests on Figure 2-27 alone. No shipped code read here reads the one-wire part drawn on the MIO IOC3: the PROM skips the MediaIO IOC3 when it reads an IOC3's part, and IRIX reads an IOC3's own record only outside `baseio` paths (established, [16] and the [IOC3 boards page](../ioc3/boards.md)).
- **Audio-section photographs.** RAD1 is marked `RAD1 REV B / SGI 1996 / made in Korea` on one unit and, at higher resolution on a second, `LSI L2A0470 RAD1 REV B / SGI 099-0142-002`, the same chip. A second, higher-resolution photograph shows the CS8412-CS, the TLC320AD58 and at least one CS3310-KS, and no CS4297 anywhere (inferred from the photographs).

## Attach-time Bridge set-up (IRIX)

Beyond the Bridge's own bring-up ([Bridge page](../bridge/README.md#software-expectation-sequences)), the kernel's board
routines for these cards do the following (established, IRIX 6.5.7 source [16]; the same constants are in the shipped
6.5.30 IP27 `io6.o` and `mio.o`).

- Base board (`030-0734-`, `030-1023-`, `030-1124-`): declare device 2's second interrupt as input 4 and its
  [subdevice word](#subdevice-enable-word-irix), then set the response-buffer registers. The even register keeps its top
  nibble and gets `0x0ca98888` below it; the odd register keeps its top twelve bits and gets `0x000c8888`.
- MediaIO (`030-0880-`): declare device 6's subdevices, then set the top nibble of the even register to `0xb` and the
  top twelve bits of the odd register to `0xbbb`. The two routines may run in either order, and each leaves the other's
  bits alone.

The IO PROM flash sits on the Bridge's external flash window at widget offset `0xc00000`. Software sets widget control
bit 31 (flash write enable) before it touches the part, and the flash code reads the 16-bit part 64 times before it
starts polling for the end of a program or erase [16].
The IP27 PROM's loader, its unlock addresses and the image header it checks are on the
[Bridge page](../bridge/README.md).

## Interrupt paths

The Theory of Operations [1] draws the board's interrupt connections. Reading the figure gives these paths.

- The board IOC3's external-interrupt output (`INT_OUT`) goes to the Bridge directly. Grade: inferred (figure).
- The real-time interrupt input jack feeds the Bridge's interrupt input through an opto-isolator. Grade: inferred (figure).
  IRIX does not take it there: its external-interrupt driver gets the incoming pulse as SuperIO status bit 28, the
  IOC3's generic interrupt input 1, enables it with the other SuperIO sources and connects no Bridge input of its own
  (established, IRIX 6.5.7 source [16]). Software therefore expects the jack to reach that IOC3 input
  ([IOC3 pin table](../ioc3/README.md)). How the trace runs past the Bridge is unknown; a board trace settles it.
- The Bridge drives the real-time interrupt output jack at the board edge. Grade: inferred (figure).
- The IOC3's real-time output is also a local source. A one-pulse strobe posts SuperIO status bit 27 on the rising
  edge of the outgoing signal, whether or not the external input is connected. Grade: inferred (IRIX driver
  expectation, [8]).
- On the board, the IOC3 presents its SuperIO sources on PCI interrupt pin D. Which numbered Bridge input standard
  BaseIO wires that pin to is **unknown** from the figure and text. IRIX's interrupt setup uses input 4 for the
  board IOC3 and input 6 for the MediaIO IOC3 [8]. Grade: inferred (kernel disassembly); the pin-to-input wiring
  itself is not measured. Linux's Bridge setup overrides the same two inputs to 4 and 6 and uses 3 for the Origin 200 system board
  ([IOC3 boards page](../ioc3/boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses)), so two
  software sources agree; both are software expectations, not a board measurement. The IRIX source states the base
  board's choice as input 4, and leaves the MediaIO IOC3, which has no Ethernet, on its slot's line A, input 6 [16].
- The two SCSI controllers' interrupt: the IRIX driver connects only PCI INTA ([ISP1040 page](../isp1040/README.md)), and the Bridge
  maps line A of slot n to input n, so slots 0 and 1 reach inputs 0 and 1 (established, IRIX source and Linux's default
  mapping; the board's own wiring is unmeasured). The same rule puts the IOC3's line A (Ethernet) on input 2.
- A loop-back cable from the output jack to the input jack makes the outgoing pulse reappear on the input side,
  visible on its falling edge. Internal-only use enables the IOC3 output-pulse source and disables the
  external-input source. Grade: inferred (figure and IRIX behavior, [8]).
- The jacks are 3.5 mm tip-ring-sleeve jacks. They are not BNC connectors. Grade: established ([2]).

IRIX creates an `ei` child below the IOC3's PCI vertex when real-time support is enabled, so the full path on a
standard BaseIO is `/hw/module/<module>/slot/io1/baseio/pci/2/ei`. The real-time tool takes the parent path that
ends in `/pci/2` and appends `/ei`. The interface next to the system console also has an alias at
`/hw/external_int/1`. Grade: inferred (IRIX names read from kernel disassembly [8]).

The IOC3 page holds the register, acknowledgement and pulse-timing contract for the IOC3 side of these paths.
The Bridge page holds interrupt aggregation and crosstalk delivery.
The external return is a separate source from the local output event. With a cable looping the output to the input, the BaseIO opto-isolator makes the incoming pulse visible on its falling edge one 23.4-microsecond pulse width after the local rising-edge event (inferred from the figure and the IOC3's pulse rule, [8]).

## Subdevice enable word (IRIX)

IRIX attaches each IOC3 function only when a bit in an eight-byte "subdevice-enable" word, kept with the IOC3's
PCI slot, is set. An absent word defaults to all ones, so every function attaches. The attach routines test
these bits [8]:

| Bit | Function |
|---|---|
| 0 | Ethernet |
| 3 | PS/2 keyboard and mouse, one bit for both |
| 4 | serial port A |
| 5 | serial port B |
| 7 | real-time (external) interrupt |

No attach routine tests bits 1, 2 or 6 by themselves. The interrupt check tests the word against `0xfa`, which
covers bits 1 and 3 to 7, so bits 0 and 2 fall outside it. A slot with no word counts as needing the interrupt.
Bit 6 appears only in the MediaIO value and is an unconfirmed candidate for the parallel port.

The word comes from the board's one-wire identity [8]:

- `0xbf` for the standard BaseIO's IOC3 at PCI device 2 (`0xb7` without the keyboard and mouse option). The
  [Bridge page](../bridge/README.md) records the same two values as they reach the subdevice routine.
- `0x7a` for the MediaIO's IOC3 at PCI device 6, when the one-wire identity carries the `030-0880` part number.
  So device 6 does not get Ethernet, and IRIX attaches serial, keyboard and mouse there.
- A separate override writes `0x91` when the IOC3's vertex path matches `Ibrick/xtalk/15/pci/4`, the path of the Origin 3000 I-brick's IO7 IOC3. The [IOC3 boards page](../ioc3/boards.md) reads that match from IRIX's `ioc3_attach`. A BaseIO path such as `.../baseio/pci/2/ioc3` does not match it, so the override does not reach a BaseIO (inferred from the path shape).

The word lives in kernel memory, not in a register, and the values above are software expectations. No hardware
read confirms them.
Public drivers choose the population differently (established, not a hardware statement). Linux mainline `db2ddb871435`: `arch/mips/pci/pci-xtalk-bridge.c` (`bridge_setup_ip27_baseio6g`, selected by Bridge board part `030-0734-` or `030-0880-`) gives PCI device 2 the BaseIO6G identity and device 6 the MIO identity, and `drivers/mfd/ioc3.c` (`ip27_baseio6g_setup` and `ip27_mio_setup`) both call `ioc3_kbd_setup`, so Linux enables keyboard and mouse on both. OpenBSD `2df91d80c104` (`sgi-is-alive-at-7.9`), `sys/arch/sgi/pci/ioc.c`: on an Origin 2000 Bridge it attaches the keyboard controller only on device 6 and chooses by PCI device number without reading the board part, so a BaseIO-G's base IOC3 gets the standard BaseIO set.

## Board identity on the Bridge one-wire bus

Each board's Bridge carries a one-wire bus that IRIX reads. The owner's `hinv -vm` on a BaseIO-G lists two records at
the Bridge's location: the MIO board (030-0880-003 rev G) and the BASEIO board (030-0734-002 rev N) [4]. On the plain
BaseIO, one record names the base board (030-1124-002 rev J) [5]. IRIX reads the manufacturing record from parts of
family `0x0b` (the DS2505 family) or `0x09`, as two 32-byte pages (established, IRIX 6.5.7 source [16]). The part family
on a real BaseIO is unknown; a one-wire search of a real board settles it.

| Bytes | Field | Contents | Grade |
|---|---|---|---|
| 0 | format | `0x01`; any other value and no fields are read | established [16] |
| 1-10 | serial | per-unit barcode; this page records no unit's barcode | established [16] |
| 11-29 | part number, first part | `030-0734-`, `030-0880-` or `030-1124-`, space padded | established [16] |
| 30-31 | check value | CRC-16 check of bytes 0-29 | established [16] |
| 32-37 | part number, dash number | `002` or `003`; appended to the first part | established [16] |
| 38-41 | revision | one letter | established [16] |
| 42 | group | `0xff` on the listed boards | established (field), inferred (value) |
| 43-46 | capability | `0xffffffff` on the listed boards | established (field), inferred (value) |
| 47 | variety | `0xff` on the listed boards | established (field), inferred (value) |
| 48-61 | name | `BASEIO` or `MIO` | established [16] |
| 62-63 | check value | CRC-16 check of bytes 32-61 | established [16] |

The check is a CRC-16 with reflected polynomial `0xa001` and initial value 0 over a whole page including its two stored
bytes, which must leave `0xb001`. The stored value is therefore the ones' complement of the CRC of the first thirty
bytes, low byte first. In text fields IRIX drops spaces and `0xff` bytes, so the padding and the alignment of the
revision letter make no difference to it (established, [16]). The values a real board stores are unknown; a raw page
dump settles them.

IRIX prints a record as the board line of `hinv -mv`: the name right-aligned in sixteen columns, then `Board: barcode`,
the barcode left-aligned in ten columns, `part`, the part number and `rev` with the revision, for example
`BASEIO Board: barcode <serial> part 030-0734-002 rev  N` (the column widths are inferred from about ten real lines).

The record's name, lower-cased, becomes the slot's hardware-graph name. The PROM rewrites any name that starts `io6`,
`mio` or `media_io` to `baseio` (established, IRIX 6.5.7 source [16]; the shipped IP27 PROM holds the strings), so a
BaseIO-G's slot is `baseio` whichever record comes first. `BASEIO` lower-cases to `baseio` directly. The IO PROM's
inventory code assumes the base board's record comes before the MediaIO's [16], while the owner's `hinv -vm` lists MIO
first [4]. What order a one-wire search finds them in on a real board is unknown; a dump of its ROM numbers settles it.

The PROM types the board from the part prefix: `030-0734-` and `030-1124-` are a BaseIO, and `030-0880-` marks a second
daughter record rather than a board of its own (established, [16]).

### Writes to the time-of-day part (IRIX)

The part sits behind the board IOC3's byte bus, at the IOC3's NVRAM window offset ([IOC3 page](../ioc3/README.md)).
The NVRAM write routines of the IRIX IP27 kernel find the Timekeeper through a hardware-graph path that contains
the slot name, `module/<M>/slot/io1/baseio/pci/2/ioc3`, falling back to a `MotherBoard` path. A module whose
lookup fails is skipped. The clock-write routine also updates a leap-cycle marker at NVRAM offset `0x3883`. Grade:
inferred (IRIX kernel disassembly [8]). The reads use a base address saved at boot and do not depend on the lookup.
A board whose slot name is not `baseio` would therefore skip NVRAM writes, but no real board has been tested this way.

## The Ethernet address on the IOC3 one-wire bus (Origin 200, Origin 2000)

Read in the IRIX 6.5.30 `unix.IP27` (`nic_eaddr` `0xc000000000069ab0`) and the IO6 PROM (`io6prom.img`, load `0x11c00000`, the same routine around `0x11c32a44`). **Established** for the sequence (kernel and PROM disassembly); the part behind family `0x91` is **unknown**.

- The routine enumerates the bus with Search ROM (`nic_next` `0xc000000000069128`) and takes the first part whose family byte is `0x04`, `0x06`, `0x08`, `0x09`, `0x0a`, `0x0c`, `0x89` or `0x91` (the compare chain at `0xc000000000069b4c` to `0xc000000000069b74`; PROM `0x11c32a44` to `0x11c32a70`).
  The IP30 PROM accepts the same set ([IP30 PROM environment](../../software/firmware/ip30/prom-environment.md)). For family `0x91` the path sets the serial pointer and goes to the common read.
- **The read command is `0xf0` with address bytes `0x00` and `0x00`** (three byte writes, `0xc000000000069ba4`, `0xc000000000069bb4`, `0xc000000000069bc4`; PROM `0x11c32aa0`, `0x11c32ab0`, `0x11c32ac0`), the same for every accepted family,
  then 14 byte reads. The routine does not send Skip ROM (`0xcc`) or Match ROM (`0x55`) here; the part selected by the search is read directly. On the DS2502 `0xf0` is Search ROM before a part is selected and Read Memory after it ([DS2502](../ds2502/README.md)); that family `0x91` follows the same command is an assumption from the code, because no datasheet for family `0x91` is held.
- Checks: byte 0 must be `0x8d` (`0xc000000000069c28`), byte 1 must be `0x0a` (`0xc000000000069c44`), and a CRC-16 over bytes 1 to 13 must come out `0xb001` (`0xc000000000069c38`, `0xc000000000069c78`).
  The six address bytes are bytes 11 down to 6 of the 14, in that order (`lbu 11(buf - i)` for i = 0 to 5, `0xc000000000069c88` to `0xc000000000069ca8`).

## Panel connectors

These are the connectors of the BaseIO-G panel, as the Onyx2 Deskside owner's guide [2] and the theory manual [1] list them.
The plain BaseIO's panel, from the Origin2000 Deskside Owner's Guide [13] (Figure 2-12 and Table 2-3, printed pages 26 and 27, and the serial port figure on page 47), has these connectors and no others (established, from the figure and the table):

| Connector | Count and kind | Driven by | Grade |
|---|---|---|---|
| 10/100 Ethernet | one RJ-45 jack, with two activity LEDs on the jack and four LEDs above it (SCSI activity, 100 Mb/s, duplex, link) | Board IOC3 | established ([13]); chip inferred |
| Serial | two 9-pin D-shell ports, RS-232 or RS-422: `tty_1`, marked Console, and `tty_2`, the additional serial port | Board IOC3 UART | established ([13]) |
| SCSI, external | one 68-pin, single-ended, Ultra SCSI or SCSI-2 | one of the two SCSI controllers | established ([13]) |
| Real-time interrupt in and out | two jacks, labelled Interrupt in and Interrupt out | Bridge, see Interrupt paths | established ([13]) |

The plain panel shows no keyboard, mouse or parallel connector, which agrees with [3]. The guide's table prints only the Ethernet, serial and SCSI connectors and calls the serial connector a 9-pin DIN; the figure shows 9-pin D-shell connectors, which is what this page records. The real-time jacks come from the figure, not the table.

The BaseIO-G (IO6G) panel, from the Onyx2 guide [2] (Table 2-1, printed page 27) and the theory manual [1]:

| Connector | Count and kind | Driven by | Grade |
|---|---|---|---|
| 10/100 Ethernet, RJ-45 | one | Board IOC3 Ethernet, through an MII link to an MC34440 PHY [1] | established (connector, [2]); inferred (PHY) |
| Serial, `tty_1` (console) and `tty_2` | two | Board IOC3 UART | established ([1], [2]); which connector is which is inferred |
| Serial, `tty_3` and `tty_4` | two | MIO IOC3 UART through the MIO Super I/O | established (the connectors); inferred (the chip) |
| PS/2 keyboard | two six-pin mini-DIN | one on the MIO IOC3; the other on the board IOC3 | established (two connectors); inferred (which chip drives each) |
| PS/2 mouse | two six-pin mini-DIN | as the keyboard | as the keyboard |
| Parallel, IEEE 1284-C | one 36-pin half-pitch connector | MIO IOC3 parallel context, through the MIO Super I/O | established ([1], [2]); the connector is IEEE 1284-C, not DB25 |
| SCSI, external | one 68-pin, single-ended | one of the two SCSI controllers | established ([2]) |
| Audio, analog | stereo line in and line out (RCA-type left and right pairs), one microphone input jack, one headphone or speaker output jack (3.5 mm), one 2.5 mm speaker power jack (+10 V) | RAD1, with the TLC320AD58 as above | established (connectors, [2] Table 2-1); inferred (the split) |
| Audio, digital | AES3 digital in and out on two 75-ohm BNCs labelled "Digital", ADAT optical in and out (eight-channel) | RAD1, with the CS8412 as above | established (connectors, [2]); inferred (the path) |
| BNC, video sync loop-through | two | genlock daughtercard, where fitted | established (connectors, [2]); inferred (the reach to RAD1) |
| Real-time interrupt in and out | two 3.5 mm jacks | Bridge; see Interrupt paths | established (connector type) |

The IO PROM's Ethernet diagnostic reads the PHY at MII address 31 and expects a National DP83840's identity: register 2
`0x2000`, register 3 `0x5c00` or `0x5c01`, register 22 `0` or `1` (it only warns on other values) [16]. The shipped
`io6prom.img` carries the same messages and writes the MII command for address 31 (`0xc000000011c332d0` in the
decompressed image) (established as what software expects of this board and the Origin 200, which shares the code).
The IRIX kernel driver scans all 32 addresses. That the board's PHY is a DP83840A at 31, as on the Origin 200
([IOC3 boards page](../ioc3/boards.md#pci-revision-and-the-phy)), is inferred. The theory manual's figure names an
MC34440; what that part is in the MII path is unknown, and a photograph of the PHY area settles it.

The keyboard and mouse ports are two pairs, with the primary pair on the right of the panel [2]. An IO6G in XIO
slot 1 supports two keyboard and mouse connections [3]. The MediaIO adds one keyboard port and one mouse port [1].

Owner reports fill in how the pairs behave in use [12]. One owner of a rack Onyx2 with three pipes ran three
keyboards as separate X server inputs from two assemblies. Using all four pairs worked for only one or two of
them, with keyboards and mice crossing between ports. Which chip drives which connector is not settled by any source, so the mapping
of the second keyboard and mouse pair to the board IOC3 is inferred.

The panel LEDs have no register: two on the Ethernet jack (transmit and any-packet activity) and four above it
(SCSI activity, 100 Mb/s, full duplex, link) [2]. Nothing in the sources gives them a software-visible contract.

The panel shows four BNC connectors, and none of them is a real-time interrupt path. The real-time interrupt jacks
are the two 3.5 mm jacks.

Both SCSI controllers report single-ended, as noted above.

## Facts this page leaves open

All of these need a physical board, a photograph or a drawing; no shipped software or published document held settles
them.

- The board's copper wiring of the SuperIO, SCSI and RAD1 interrupt lines. **Unknown.** Software's choices are under
  [Interrupt paths](#interrupt-paths); RAD1's IRIX driver connects no interrupt ([RAD1 page](../rad1/README.md)). The
  Bridge wiring drawing or an interrupt trace on a real board settles it.
- The order a one-wire search finds the BaseIO-G's two records, the part family and the stored check bytes. **Unknown.**
  A raw dump of a real BaseIO-G's Bridge one-wire bus settles all three.
- The SSM2142 drivers and the AES3/ADAT split among RAD1, the CS8412 and the TLC320AD58. **Unknown.** A board trace or
  SGI's schematic settles it.
- The package-suffix characters of the CS8412 marking (read as "-CS" at the photographs' resolution), how many CS3310
  parts a unit carries (one is seen on each photographed board; three are claimed), and the flash speed grade.
  **Unknown.** Closer photographs settle them.
- Which keyboard and mouse connector is wired to which IOC3. **Unknown.** `ls -l /hw/input*` on a real BaseIO-G with a
  keyboard in one port settles it.
- The SCSI controllers' PCI subsystem IDs. **Unknown.** A configuration-space dump of a real board settles them.
- The fitted PHY and flash part on a given board, and the MC34440's job. **Unknown.** A photograph or a PCI and MII dump
  settles them.
- Which boards carry the part prefix `030-1023-`, which IRIX and Linux treat as a plain BaseIO. **Unknown.** No held
  listing or parts page names one; a published `hinv -m` with that part settles it.
- The part behind one-wire family `0x91` in the Ethernet-address read. **Unknown.** A search-ROM dump of a board that
  has one, or its data sheet, settles it.
- Whether the standard board's differential transceiver drawn on one SCSI bus in [1] is fitted. **Unknown.** A
  photograph of a plain board's SCSI section settles it.

How many BaseIOs a multi-enclosure system has is a configuration choice: at most one per deskside enclosure and as few
as one for the whole system, with other XIO cards in the empty BaseIO slots ([1] printed page 69, established).

## References

[1] Silicon Graphics, *Origin and Onyx2 Theory of Operations Manual*, document 007-3439-002, revision 002.
    BaseIO on printed page 67, Figures 2-24 and 2-25 (pages 68 and 69), physical layout Figure 2-26 (page 70),
    MediaIO and Figure 2-27 (pages 71-72).

[2] Silicon Graphics, *Onyx2 Deskside Workstation Owner's Guide*, document 007-3454-005. The IO6G connector list
    (printed page 7), the panel figure and the connector table (pages 26-27), the keyboard and mouse pairs
    (page 61), the panel LED figure and descriptions (pages 55-56), and the loop-through and digital audio
    connectors (page 71).

[3] Silicon Graphics, *Hardware Quick-reference Booklet (Origin and Onyx2 Series)*, HMQ-380-C. The IO6G
    keyboard and mouse connections, the plain board's lack of a PS/2 port, and the IO6G pin assignments.

[4] An owner's `hinv` output for a populated BaseIO-G Origin 2000, quoted in a public forum thread on the
    Origin and Onyx2 hardware (nekonomicon forum, thread 17194). It gives the base board part and revision, the
    `hinv -v` PCI adapter lines and the `hinv -vm` board records.

[5] An owner's Origin 2000 `hinv -m` posted to comp.sys.sgi.hardware, December 2001, message
    `<9uhh6o$j75@dispatch.concentric.net>`. Its board lines include the plain BaseIO part 030-1124-002 rev J.

[6] Public forum threads on Origin 2000 IMPACT owners fitting a BaseIO-G (nekonomicon forum, threads 17194 and
    5749). They describe the replacement and the added PS/2 connectors.

[7] Published auction photographs of two BaseIO-G units with MediaIO daughtercards, and one photographed genlock
    stack. Chip markings and silkscreen read from these are inferred.

[8] IRIX 6.5.30 IP27 kernel disassembly: the subdevice-enable word and its attach tests, the board-identity
    dispatch that selects `0xbf`, `0xb7` and `0x7a`, the IOC3 interrupt setup with Bridge inputs 4 and 6, the
    `ei` hardware-graph child and the NVRAM write routines. The word-to-prefix pairs, the `0xfa` interrupt test and the
    pin choice are re-read on the [IOC3 boards page](../ioc3/boards.md), which rates them established. The `ei` name and the NVRAM write routines have not been re-read here, so treat them as software expectations.

[9] Linux mainline `db2ddb871435`, `arch/mips/pci/pci-xtalk-bridge.c` (`bridge_setup_ip27_baseio6g`, selected by
    the Bridge board part `030-0734-` or `030-0880-`) and `drivers/mfd/ioc3.c` (`ip27_baseio6g_setup`,
    `ip27_mio_setup`). Established.

[10] OpenBSD `2df91d80c104` (`sgi-is-alive-at-7.9`), `sys/arch/sgi/pci/ioc.c`. Established.

[11] A public Origin 200 `hinv -vm` on the SGI preservation wiki's Origin 200 page, listing `xbox_dualxtown`, `mscsi`
     and `menet` slot names.

[12] Public Usenet post on comp.sys.sgi.graphics, July 1998, message `<35AB0320.794B@kyb.tuebingen.mpg.de>`,
     an owner's report of keyboard and mouse pairs on two BaseIO assemblies.

[13] Silicon Graphics, *Origin2000 Deskside Owner's Guide*, document 007-3453-002. The BaseIO panel figure and
     connector table (printed pages 26 and 27) and the serial port figure (page 47).

[14] An owner's `hinv -mv` and `hinv -v` of an Origin 2400 with two plain BaseIOs, quoted in a public forum thread
     (nekonomicon forum, thread 16731252).

[15] PROM and `hinv -vm` listings of BaseIO-G machines in public forum threads (irixnet thread 4337; nekonomicon
     thread 16723250).

[16] Public IRIX 6.5.7 source: the IP27 kernel's board routines, one-wire reader and Crossbow slot tables, the IP27 and
     IO PROMs' board discovery, flash code and Ethernet diagnostic. Facts only, in this page's words.

[17] An owner's `hinv` of an Origin 2000 series system with a BaseIO, quoted in a public forum thread (nekonomicon
     forum, thread 16285).

## Behaviour checklist

The board has no register of its own; the chips on it carry the contract.

| Section | Answer |
|---|---|
| register map | The board adds none. Its chips' maps: [IOC3 register inventory](../ioc3/README.md#register-inventory) and [the Bridge register inventory](../bridge/README.md#register-inventory); the chip list is [Chips on the board](#chips-on-the-board) |
| reset values | [IOC3 reset expectations](../ioc3/README.md#reset-expectations) and [Bridge reset expectations](../bridge/README.md#reset-expectations); the board adds none |
| bring-up sequence | [Attach-time Bridge set-up (IRIX)](#attach-time-bridge-set-up-irix), [Subdevice enable word (IRIX)](#subdevice-enable-word-irix) and [Board identity on the Bridge one-wire bus](#board-identity-on-the-bridge-one-wire-bus) |
| interrupts | [Interrupt paths](#interrupt-paths) |
| DMA and descriptor formats | The board's IOC3 and SCSI controllers master the PCI bus behind the Bridge ([PCI placement on a BaseIO-G](#pci-placement-on-a-baseio-g)); the Bridge's translation is [on its page](../bridge/README.md#how-irix-6523-picks-a-dma-translation) and the IOC3's ring formats [on the IOC3 page](../ioc3/README.md#short-answers) |
| byte order | [the Bridge byte-order page](../bridge/byte-order.md) and the IOC3's byte swap in [IOC3 short answers](../ioc3/README.md#short-answers); the board adds no swap |
| error behaviour | No board-level error path: IRIX's board routines for the base card and MediaIO register no error handler, so errors are the [Bridge's](../bridge/routing-and-diagnostics.md) and the chips' (established, [16]). The PROM skips the IO PROM load with a message when no console BaseIO is found, traps a bus error on the flash window, and checks each loaded segment's sum; a record page with a bad CRC is rejected |
| timing and ordering | The real-time output pulse timing is the IOC3's ([IOC3 short answers](../ioc3/README.md#short-answers)); [Interrupt paths](#interrupt-paths) gives the board's side. No other board-level timing is documented |
| revision differences | [Assemblies and part numbers](#assemblies-and-part-numbers) and the flash parts under [Chips on the board](#chips-on-the-board) |
| software expectations | [Subdevice enable word (IRIX)](#subdevice-enable-word-irix), [Board identity on the Bridge one-wire bus](#board-identity-on-the-bridge-one-wire-bus) and [Writes to the time-of-day part (IRIX)](#writes-to-the-time-of-day-part-irix) |
| pixel formats and arithmetic | Not applicable: the board has no pixel path; its audio section is on [Chips on the board](#chips-on-the-board) |
| algorithms | Not applicable: the board computes nothing beyond its chips |
| errata and driver workarounds | Software's board-specific workarounds, none tied to a documented erratum: the fixed response-buffer split and the 64 dummy reads of the 16-bit flash ([Attach-time Bridge set-up](#attach-time-bridge-set-up-irix)), and rewriting odd record names to `baseio` ([Board identity](#board-identity-on-the-bridge-one-wire-bus); the source says early boards shipped with trailing junk after `IO6`). Chip errata are on the [Bridge](../bridge/README.md) and [IOC3](../ioc3/README.md) pages |
| board wiring | [Interrupt paths](#interrupt-paths), [Panel connectors](#panel-connectors) and [Facts this page leaves open](#facts-this-page-leaves-open) |

Checklist: complete

## Cold read

Last read at e333b37e on 2026-12-28: 18 gaps fixed, 10 hardware-only (listed under
[Facts this page leaves open](#facts-this-page-leaves-open)), 4 model approximations listed below (QEMU `sgi-origami`
at a92743acb4c0, `hw/mips/sgi/baseio.c`, `xio-baseio.c` and the base I/O manual page). This page is enough to implement
or review the board's composition; the chips' registers are on their own pages.

- The real-time interrupt jacks are not modelled. Software takes the input at the IOC3's generic interrupt input 1.
- The MediaIO IOC3 has no one-wire part, though Figure 2-27 draws one. No shipped code read here reads it.
- A blank flash part reads as zeros, not the `0xff` of an erased chip.
- The model lists the BASEIO record before the MIO record; the owner's BaseIO-G listing has MIO first.
