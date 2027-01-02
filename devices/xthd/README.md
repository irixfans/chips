# XT-HD (XT-HDIO): the HD I/O option board for Onyx2 and Origin

Status: **first pass. A second reader sampled the identity, attach, DMA, interrupt and DM3-comparison claims against the
binaries on 2027-01-01 and corrected what differed; the PROM and guide claims and most video register values were not rechecked. The board's own XT-HD 1.2 software set for IRIX 6.5.10 has been read for
the kernel driver, the video library module and the diagnostic's register table. Its FPGA images were only measured for length, and its
diagnostics programs were not analysed.** No physical board was used.

Also known as: XT-HD, XTHD (the name in the PROM, the kernel headers and Discreet), XT-HDIO (the `hinv` name), XT-HDTV, HD I/O option board, HD I/O Board, HDTV1 (part 030-1282-001), `XT-HDIO Video`.

The DM2 and DM3 (inventory name `XT-DIGVID`) are a different board; their start-up contract, which this unit used to
describe under the name "XT-HD", is now [xt-digvid-startup.md](xt-digvid-startup.md).

| Page | Contents |
|---|---|
| this page | the HD I/O board: identity, placement, software chain, Discreet's use |
| [attach.md](attach.md) | widget identity and driver attach |
| [dma.md](dma.md) | map RAM, the two pipes and the status ring |
| [interrupts.md](interrupts.md) | interrupt sources and status-ring flags |
| [registers.md](registers.md) | the register map, generated from `registers.toml` |
| [start-up.md](start-up.md) | XG initialisation, FPGA loading and reset |
| [genlock.md](genlock.md) | what the software asks of the genlock daughtercard |
| [dm3-comparison.md](dm3-comparison.md) | what the board shares with the DM3 |
| [questions.md](questions.md) | every unknown with the smallest test |
| [xt-digvid-startup.md](xt-digvid-startup.md) | the DM2 and DM3 start-up contract (a different board) |
| [the placement note](../../software/video/discreet-hd-video-boards.md) | how this board relates to the TVO, the DM5 and the DM2 and DM3, and what each repository holds |

## Grades

| Grade | Meaning |
|---|---|
| **established** | stated by a published SGI document (title, number, revision, printed page), by the IRIX source, or read in full from a shipped binary. A software source says what software does, not what hardware does |
| **inferred** | reasoned; the reasoning is given |
| **unknown** | not settled; the route that would settle it is given or is in [questions.md](questions.md) |

## Sources

| Tag | Source | Used for |
|---|---|---|
| G2 | SGI *HD I/O Option Owner's Guide*, 007-3968-002 (release 1.1), by printed page; Library techpubs (PDF page = printed page + 16) | features, block diagram, connectors, VL interface, UST and MSC |
| G3 | the same guide, revision 007-3968-003 (release 1.2), by printed page (Library techpubs mirror; PDF page = printed page + 18) | host list, format table, the sample `hinv` and `hinv -m` listings |
| X3 | SGI *Origin 3000 Series Owner's Guide*, 007-4240-002, Table 7-1 on printed page 154 (PDF page 186) | the marketing code `XT-HD` |
| IS | the public IRIX 6.5.7 source | the PROM's board discovery, the XG identity, the configuration-graph and inventory names |
| PR | the Origin 2000 CPU PROM 6.156 (`ip27prom.img`), by address | the same discovery as shipped |
| KN | the IRIX 6.5.30 IP27 kernel (`unix.IP27`), by address | what the graphics driver does with the board |
| HV | `sbin/hinv` of the IRIX 6.5.30 release examined, sha256 `4f430d6c4da7365641ded906428ba4fa6ad9ee52f420025c9c75043f3841d7e7` (N32, stripped) | the inventory line and the inventory type |
| XD | `usr/cpu/sysgen/IP27boot/xtdigvid.o` of the SGI DMediaPro DM2 and DM3 software 1.1.3ml set | strings that show the DM2 driver's lineage |
| SW | Discreet application notes: the hardware map, the release hardware list, the video board usage note and the note on Inferno's video set-up | which Discreet releases name the board and how. The Discreet programs were not re-read, so every such row is **inferred** here |
| S | sibling pages in this repository | the DM2 and DM3 reading of the same XG front end and block family |

| K35X, K27X | `usr/cpu/sysgen/IP35boot/xthd.o` (sha256 `c837e79b8e179f4113cab43fee738749d04424fb256175571a66d4296acdaf69`) and `IP27boot/xthd.o` (`a67dea73f14cb962b3197583c6856885398ea9e2a7f12db0eb094e7956c5a5a1`) of the XT-HD 1.2 product | the kernel driver, by `.text` offset |
| L | `usr/lib32/dmedia/video/XTHD.so` of the same product (`7f9d46ef9dc5cf6b186b2e0e1993e78b88bebf9dc749598a8667d42ac0c723d4`) | FPGA loading and video register programming, by address |
| HT | `usr/diags/XTHD/bin/htvtst` of the same product (`121092a07f17049bb8b610eeb4be820b7305e0af34d93883c5ae99cce001ae6e`) | its register offset and mask table only |
| CAL | `usr/dmedia/bin/XTHD/calibrate` of the same product (`86616dcd4763451d6fcdb122bf33879229c7bc64916e961bbb355562320dae59`) | daughtercard registers and EEPROM layout, by address |
| CK | the ICS1523 datasheet (revision 020811, `bb33b2b402966d87e1b4bc303afa44051c810cc5e4e1160e1238d880f6e12d8c`) and the Philips PCF8584 datasheet (1997 Oct 21, `481c7ea1eacd8d92fc23be4c92f8feb600dee057e51316747783a37e106db365`) | identifying the daughtercard's I2C parts |
| DLA, DTV, DLS, DLV, DLU | the Inferno 6.2.5 libraries `libDlVIOapi.so` (`dd3332abb071811793d800a3fded01edd68e23bf3fe3f5221e0b72b9ad685815`), `libDlVtrIO.so` (`b89b0d4b4c8cd4f1762eaec5a39631547baaa7bc74cf233dc969a2d43d97e51a`), `libDlVideoDevice.so` (`4599ac396ea5ffc30a80e3addd1a1dd786bd20ac50b61e976906c45c8b17e37f`), `libDlVideoDeviceVl.so` (`66f8f810931ef5a8b6ae11675e2ceb814aff92772cd3282ffaac224a760d3523`) and `libDlVideo.so` (`10840544cf16245d85af465cc3a0090fd764f820c841fa9907f9096b9a171b6b`), from an installed system | how Inferno learns of a lost reference |
| IP | the XT-HD 1.2 install product for IRIX 6.5.10, archive `6.5.10_xthd_1.2.tar` (`208b5eccf7b4a3ede32d46bb71ec0da2ab56f59f11802a8875c84b59d119803e`): `xthd` (`3744e1d60104e47889b9b6b99f660d3a11983c793c0ba68d4373fa49a135f000`), `xthd.sw` (`d09d120d542b8f134551f8d3fe2c43847c3dd50d9acc724e9a3c3240978dd881`), `xthd.idb` (`946ac08ce793719c022d1995b9ec9d798a7afc52966ca736a1d69126611eb4ba`), `xthd.man`, `xthd.books`, `xthd_dev` | the files above; microcode under `usr/dmedia/ucode/xthd/`, `vl_xthd.h`, diagnostics and tools |

## 1. What the board is

| Fact | Value | Grade |
|---|---|---|
| Product | the SGI "HD I/O option board" (release 1.1 guide) or "HD I/O Board" (release 1.2 guide): an XIO card that generates and receives uncompressed high-definition television in real time | established (G2 p. xiii; G3 p. xv) |
| Hosts | release 1.1: Onyx2, also Origin 2000 servers. Release 1.2: "SGI 2000 and 3000 series workstations and servers and the Origin200 GIGAchannel server", also "certain other SGI workstations and servers", none named | established (G2 p. xiii; G3 pp. xv, 1) |
| IRIX | 6.5.4 or later; earlier releases do not recognise the board | established (G2 p. xiii; G3 p. xv) |
| Marketing code | `XT-HD`, described "High-definition video", in the table of XIO cards the Origin 3000 X-brick supports, between `XT-DIVO-DVC` and `XT-VME-6U` | established (X3 p. 154) |
| API | the Video Library only. The guide names no OpenML (ML) interface | established (G2 pp. xiii, 7) |
| Video connection | one 200-pin parallel ECL connector on the front panel for input and output links A and B, two genlock BNCs, one GPI connector (two channels in, two out), genlock LOCKED and VALID LEDs, and link LEDs. The two multi-headed cables each end in four 50-pin connectors (input A, input B, output A, output B) in Panasonic or Philips pinouts. No video breakout box is described | established (G2 pp. 5, 6; G3 p. 6) |
| Daughtercard | a genlock daughtercard on the board | established (G2 p. 4 block diagram; G3 p. 96 listing) |
| Link usage | Release 1.2 (G3 p. 7): dual-link 4:4:4:4 with link A carrying Y:Cr0:Cb0 (even samples) and link B A:Cr1:Cb1 (odd samples); single-link 4:2:2 with link A carrying Y, Cr and Cb, link B unused and alpha ignored; RGBA 4:4:4:4 with link A carrying G:R0:B0 and link B A:R1:B1 (odd R and B). Release 1.1 (G2 p. 6) also has 4:2:2:4 (A Y/Cr/Cb, B alpha only) and puts B and G on A and R and alpha on B for RGBA. Release 1.2's link list omits 4:2:2:4, though its format control still names it (G3 p. 20), and it gives RGBA differently | established (G2 p. 6; G3 pp. 7, 20) |
| Formats | release 1.1: 1920x1080i at 59.94 Hz and 1280x720p at 59.94 Hz, 4:2:2, 8 or 10 bit. Release 1.2 adds 1920x1080 at 50i, 24p, 23.98p, 25p and 24, 25 and 23.98 PsF, and 1920x1035i at 59.94 Hz. Pixel clock at most 74.25 MHz | established (G2 p. 2; G3 p. 2) |
| Other features named | genlock to analogue tri-level (HD) or bi-level (SD) reference or to the digital input clock, free-run at 25 ppm uncalibrated; gamma look-up tables 13 bits wide; colour-space conversion and key scaling; board-internal loopback; user-programmable horizontal and vertical phase adjustment of the output video (G2 p. 3; G3 p. 4); automatic adjustment of input phase between links A and B, up to eight input clocks (G2 p. 2; G3 p. 3, "+/- eight"); UST on input and output; RGB in memory: release 1.1 says "up to 13 bits" (G2 p. 3), release 1.2 says "up to 48 bits/pixel" (G3 p. 3). The guides do not say how the two relate; they agree if each 13-bit component sits in 16 bits, which is how Appendix C draws the 13-bit word (inferred) | established (G2 pp. 2, 3; G3 pp. 3, 4); inferred (that the two wordings describe the same packing) |
| Block diagram | a simplified figure shows an XG block on the XIO side, a GIF block with IDMA, ODMA, PIO and "IOCTL bus controller" units, a packer and an unpacker, a video input formatter (VIF) and a high-definition output controller (HDOC), input and output colour-space converters (iXCC, oXCC), gamma look-up tables with SSRAM, TRS analyser and insertion, a loopback path, and the genlock daughtercard. The figure is not a register or chip list | established as a figure (G2 p. 4) |
| Pixel packings | the guide's Appendix C draws every memory packing the board transfers natively in real time (16, 20, 24 and 32 bit patterns, 4:2:2 and 4:4:4, RGBA and VYUA, the 10 and 10_10_10_2 words and the 12 and 13 bit words in 16 bits), bytes rising in address and bits most significant first. The layouts are tabulated in [the DM2 pixel formats](../dm2/pixel-formats.md) section 2 and summarised in [the DM2 start-up page, section 8](xt-digvid-startup.md#8-pixel-formats-and-their-relation-to-the-dm2); the board's packer and unpacker images were not analysed | established (G2 pp. 57 to 72, layouts); unknown (the packing hardware) |
| Same family of blocks as the DM3 | the board's Crosstalk front end is the XG chip, and its GIF has the same design at partly different offsets ([comparison](dm3-comparison.md)) | established (software use) |

## 2. Identity as the software prints it

| Fact | Value | Grade |
|---|---|---|
| `hinv` line | `XT-HDIO Video: controller %d, unit %d, version 0x%x`. The string is at file offset `0xd0a8` (virtual address `0x1000d0a8`) of HV; it is a separate line from `XT-DIGVID Multi-standard Digital Video: controller %d, unit %d, version 0x%x` (offset `0xd058`) | established (HV) |
| Inventory class and type | the inventory display routine of HV, `display_item` (`.text` 0x100030e4), switches on the class word at +4 of the record through the class dispatch table at `0x1000c274`; class 12 (video, entry at table index 12, code 0x100034ac) enters a separate type sub-table at `0x1000cd48`, indexed by the type word at +8. Entry 13 reaches the code at `0x10004c88`, whose `printf` format is the XT-HDIO line; entry 14 reaches `0x10004c64`, whose format is the XT-DIGVID line. The DM2 package's own `ioconfig` line independently gives class 12, type 14 for XT-DIGVID, which anchors the table. So XT-HDIO is class 12 (video), **type 13** | established (HV, read as disassembly; entry 14 cross-checked against the DM2 package) |
| Fields printed | the record's words at +12, +16 and +20 as controller, unit and version | established (HV `0x10004c88` to `0x10004ca0`) |
| Sample listing | `XT-HDIO Video: controller 2, unit 0, version 0x0` after the Origin BASEIO line, from an IP27 system with two 180 MHz processors and 256 MB | established as a published sample (G3 pp. 95, 96) |
| Inventory names | the kernel headers name class 12 type 13 `INV_VIDEO_XTHD`, "XIO XT-HDTV video". `hinv -t xthd` selects it | established (IS) |
| Part numbers | `HDTV1` `030-1282-001` rev A (the board) and `HDTV_GENLOCK` `030-1382-003` rev A (the genlock daughtercard). That `HDTV1` is the I/O board and `HDTV_GENLOCK` the daughtercard is read from the names and the guide's block diagram | established as printed (G3 p. 96); inferred (which is which) |
| Suffix the 1.2 library needs | main board `030-1282-002` or higher: it asks for image files the product does not ship when the suffix is below 2. Daughtercard suffix below 4 only warns ([start-up](start-up.md#the-one-wire-text)) | established (L) |
| Controller number 2 | assigned by the system's I/O configuration pass through a driver ioctl, so it depends on the system ([attach](attach.md#attach)) | established (K35X); unknown (the order of assignment) |
| Version word 0x0 | `hinv` prints the inventory record's state word; the driver stores 0 ([attach](attach.md#attach)) | established (K35X) |
| Naming lineage | the DM2 driver (XD) carries `XTHD_MAGIC1`, `XTHD_VERTEX_TYPE_BOARD`, `XTHD_VIDEO_DMA_DEPTH`, `XTHD_GIF_IDMA_CONTROL_DMA_VALID_MASK`, an `ioconfig` message "can't find video/xt-hd path" and a module configuration comment "xthd -> XIO-based systems only", while it registers `video/xt-digvid`. The strings read as leftovers of the older HD I/O driver | established (the strings); inferred (that they are inherited) |
| Linux names | the public Linux klconfig header (5.3, `arch/mips/include/asm/sn/klconfig.h`) defines board type `KLTYPE_XTHD` as class `KLCLASS_PSEUDO_GFX` (0x60) with number 9, so 0x69, and structure type `KLSTRUCT_XTHD` 31. The class comment says HDTV cards that reach Crosstalk through a graphics hardware interface and are not graphics-class for software. The structure `klxthd_t` is the common component header plus one offset to the manufacturing NIC string, with no board-specific field. Linux 2.4.37 `include/asm-ia64/sn/invent.h` names inventory video type 13 `INV_VIDEO_XTHD`, "XIO XT-HDTV video", the same 13 that section 2 derives from `hinv`. The OpenBSD SGI port (`references/code/openbsd` pin `7011342f6a72`, `sys/arch/sgi/include/mnode.h` and `sgi/sginode.c`) carries the same structure type 31 only as the debug name "xthd"; it defines the HDTV board class (0x60) but no board type in it, and its I/O class 2 list has DIVO, TPU, GSN, GSN aux, PCI3, HIPPI and ATM but no HD I/O board. The NetBSD tree (pin `0747dc050541`) has no Origin or Onyx2 code in `sys/arch/sgimips` (no klconfig, hub or crosstalk files among its 244 files), so it carries nothing for this board. No BSD table gives a widget part or manufacturer number | established (public headers, read in this unit) |
| Widget identity | part `0xc102`, manufacturer `0x2aa` (682): the XG chip. The driver registers for the same pair ([attach](attach.md#identity)). The PROM sends a widget with that part to `xg_widget_discover`, which treats the board as XTHD when the XG configuration word says subsystem 1 (section 4). The InfiniteReality (subsystem 0) and the DM2 and DM3 (subsystem 1) present the same part, so the part number alone does not name the board | established (IS, PR) |
| Widget revision | no held source gives it, and the PROM does not test it | unknown; a read of the widget identification register on a board |
| One-wire identity text | the PROM takes the `Laser` field (serial number, parsed as hexadecimal) and the `Name` field (at most 31 characters) from the board's one-wire part. The kernel driver requires `Name:HDTV1` ([attach](attach.md#attach)) | established (the fields, PR; the name the driver requires, K35X) |

## 3. Placement

| Host | What is known | Grade |
|---|---|---|
| Onyx2 and Origin 2000 | the board is an XIO card and the guide pairs it with these systems. Which XIO slot or slots take it is not stated: the guide ends with a software installation appendix and has no hardware installation chapter. The sibling DIVO board has per-chassis slot exclusions (see [DIVO](../divo/README.md)); none is known for this board | established (G2 p. xiii); unknown (slots) |
| Origin200 GIGAchannel | named as supported by the release 1.2 guide | established (G3 p. xv) |
| Link set-up on IP27 | behind a Crossbow the XG link gets 4 credits. With the XG wired straight to a Hub, the PROM warm-resets the Hub's link, sets direct mode and 4 credits and enables the link protocol | established (IS) |
| Origin 3000 X-brick | supported; the X-brick has four XIO slots numbered 1 to 4, each with 50 W at most. Marketing code `XT-HD`. See [xbrick](../../platforms/bricks/xbrick.md) | established (X3 p. 154) |
| Onyx 350, Tezro, Fuel | not named by any held document. The IP35 driver build of the DM3 is a separate board's driver | unknown |
| `hinv` position | in the sample the line follows the BASEIO line. The `hinv -m` part list shows the board next to the BASEIO board in a module whose midplane and node board are listed first | established as a sample (G3 pp. 95, 96) |
| Widget number | no held capture of an HD I/O board's hardware-graph path or widget number | unknown |

## 4. Hardware contract

The board's front end is the XG widget. The identification sequence below was traced in IP27 PROM 6.156 (PR) only; in it
the PROM touches these registers and no others to identify the board. All widget registers are offsets in the board's XIO
widget window.

| Offset | Access | What the PROM does | Grade |
|---|---|---|---|
| `0x00` to `0x07` (identification, value word at `0x04`) | read | part `0xc102` (bits 27:12) selects the XG path; manufacturer `0x2aa` (bits 11:1) is the XG's | established (IS; the field layout is the common Crosstalk one) |
| `0x24` (widget control) | read, then 32-bit write | clears bits 15:12 and 3:0, writes the widget's own number to 3:0 and 3 to 15:12 | established (PR `0xc00000001fc42b80` to `0x1fc42ba0`); inferred (that 15:12 is a link credit field, as in other widgets' control words) |
| `0x64` (XG configuration) | 32-bit read | bits 2:0, the subsystem: 0 is a graphics pipe, 1 is XTHD, any other value prints `Note: Found gfx widget with unknown subsystem` and records nothing | established (PR `0xc00000001fc42ba8` to `0x1fc42bc0`; IS) |
| `0x98` (one-wire port) | the PROM's one-wire reader | reads the identity text. The DM2 driver drives the same chip's one-wire control as a 32-bit register at `0x9c` ([DM2 GIF registers](../dm2/gif-registers.md)); `0x9c` is **inferred** to be the low word of this port | established (the address; PR `0xc00000001fc42bec` to `0x1fc42bfc`); inferred (`0x9c`) |

For subsystem 1 the PROM (`xg_widget_discover`, PR `0xc00000001fc42b64` in this image) then adds a configuration-graph board of
type `KLTYPE_XTHD` (`0x69`) with one `KLSTRUCT_XTHD` (31) component holding the widget number and the one-wire text. The board is
recorded even if the text cannot be read; its name is then empty. No XG reset, firmware load, DMA or interrupt step happens at
this stage. The PROM's own `hinv` lists an XTHD board among the I/O boards (IS).

To pass PROM discovery a model therefore needs the identification word, a control register that accepts the write and
subsystem 1 at `0x64`. The PROM parses `Name` and `Laser` from the one-wire part, and records the board without them.

The IP35 PROM 6.210 also stores the control word, `0x0f003200` ORed with the link number, to `+0x800024` of each widget
behind a crossbar of part `0xd100` (`ip35-prom-6.210` `0x1fc4d2f0`, [DM3 firmware loading](../dm3/firmware-load.md#the-proms-early-store-to-offset-0x800024)).
The routine is **established** from the image; that it reaches this board is **inferred**. On this board the offset is
pipe 0's raster word, written before the GIF is loaded, and what the board does with it is **unknown**.

| Item | State | Grade |
|---|---|---|
| Other XG registers, the GIF and video registers | [registers.md](registers.md) | established (software use) |
| Reset values | initialisation overwrites what it sets; no reset value is shown | unknown; a read before firmware on hardware |
| Interrupt and DMA programming | [interrupts.md](interrupts.md) and [dma.md](dma.md) | established (software use) |
| Firmware or FPGA load | the kernel loads nothing; the video library loads FPGA images ([start-up](start-up.md#fpga-loading-library)) | established (L) |
| UST and MSC | the guide says the UST and MSC pairs "are maintained in software and are valid only during a transfer"; `vlGetUSTMSCPair` and `vlGetFrontierMSC` block until at least one buffer has transferred; MSC advances by 1 per field for interlaced timings and per frame for progressive ones | established (G2 p. 37) |
| Genlock | external references are tri-level analogue for HD and bi-level for SD; digital input clock; free-run at 25 ppm uncalibrated, better than 10 ppm after calibration and as good as 1 ppm when recalibrated for local references | established (G2 p. 2; G3 p. 3) |

## 5. The guest software chain

| Step | What | Grade |
|---|---|---|
| Install | the inst product `xthd` (HD I/O 1.2, IRIX 6.5.10 or later), with `xthd_dev` for the header. After installation and a reboot `hinv` must print the XT-HDIO line | established (IP; G3 p. 95) |
| Kernel driver | `xthd.o` for IP27 and IP35 in the product; the base kernel trees (6.5.22, 6.5.30) carry none | established (IP) |
| Graphics driver | the base kernel's `kona_init` (KN `0xc000000000415cd4`) registers for part `0xc102`, manufacturer 682, so `kona_attach` (`0xc000000000416ba8`) is offered this board. It reads `0x64` and, when bits 2:0 are not 0, returns without setting anything up (`0xc000000000416c30` to `0x416c38`, exit at `0x416f30`) | established (KN) |
| DM2 and DM3 driver | `xtdigvid`, if installed, registers for the same part and refuses a board whose one-wire text does not name `XT-DIGVID` ([start-up page, section 3](xt-digvid-startup.md#3-probe-what-the-driver-reads-at-attach)). So without the HD I/O product no held driver runs the board, and no `XT-HDIO Video` inventory line is expected | established (the check); inferred (the missing line) |
| User API | Video Library. A program includes `dmedia/vl.h` and `dmedia/vl_xthd.h`, links `-lvl`, needs `dmedia_dev` and `dmedia_eoe`, and uses DMbuffers | established (G2 p. 7, 9) |
| Nodes | one video source (the video input), one video drain (the video output), one memory source and one memory drain; each transfer path has exactly one video node and one memory node | established (G2 p. 9) |
| Device controls | device-dependent controls have the prefix `VL_XTHD_`: `EE_MODE`, `INTERFACE_PRECISION`, `LOOPBACK`, `OUTPUT_REPEAT` appear in the index, and the guide's examples set the sync source to `VL_XTHD_SYNC_HOUSE` | established (G2 index, pp. 33, 34) |
| Tools | the control panel `vcp` supplies the default values of the video controls; example programs `sdhd_memtovid` and `sdhd_vidtogfx` are installed under the `dmedia/video/XTHD` source directory | established (G2 pp. 11, 77) |
| Device node and hwgraph path | the driver creates `video/xt-hd` with one node per pipe; the library opens `/hw/video/xt-hd/<unit>p0` and `p1` | established (K35X, L) |
| Video daemon | the product installs the Video Library module `XTHD.so` beside `DIVO.so`, with video daemon defaults files | established (IP) |

## 6. How Discreet selects the board

Everything in this section is carried from the Discreet application notes and is **inferred** here. The Discreet programs of Inferno 5.x and 6.x were
not read for this unit and are not among the media examined (which hold the Stone+Wire kernel pieces only).

| Release | What the sources say | Grade |
|---|---|---|
| Inferno 5.0 and 6.0 guides | "DIVO or XTHD on Onyx2; XT-DIGVID on Onyx 3200 and Onyx 350" | inferred (SW; see [the placement note](../../software/video/discreet-hd-video-boards.md)) |
| Inferno 5.5 and 6.2.5 samples | the shipped `init.cfg` carries `Video DIVO, Default, Serial1`; its comment names `DIVO` or `XTHD` as the choices on Onyx2. The HD alternative to DIVO is XTHD | inferred (SW) |
| Detection | the `Video` keyword names the device; the Video Library lists boards (`vlinfo`), and Discreet's code searches the list by name ("Found no video device named ...") | inferred (SW, Inferno 4.7.2 reading) |
| Program classes | Inferno 4.7.2's video code holds function families for `Divo` and `XTHD` devices (capture and playback sub-systems, ring buffers, per-board event masks); the class for XTHD sets the lock type and maps its sync-source control to a Video Library sync source; `Hires` rates with the `f` suffix (framelocked) are required with XTHD | inferred (SW) |
| Flame 9.0 | `DlVideoImp::deviceInit` loads `libDlVideoDeviceXthd` for device type 5, which links `libvl` and the Video Library device library; it cannot open an OpenML board. Flame is an Octane2 and Tezro product and has no HD I/O board to open | inferred ([the DM2 start-up page, section 6](xt-digvid-startup.md#6-how-the-discreet-video-layer-selects-the-board)) |
| Without the board | the program starts without a device; the banner prints a `VIDEO` line and the video daemon logs "no devices found" | inferred (SW) |

What Inferno 5.x and 6.x on an Onyx2 therefore ask of the board, by the guide and by Discreet's descriptions, is the Video Library
view: a video source and drain node, the timing, colour-space, packing and sync-source controls, DMbuffer transfers and the UST and
MSC pairs. Which controls the programs set at start-up, and whether any call fails without a physical board, is **unknown**.

## 7. Where to stop

A model can follow [attach.md](attach.md), [start-up.md](start-up.md), [dma.md](dma.md) and [interrupts.md](interrupts.md) for the
driver and library paths. Not read: the FPGA images' contents, the diagnostics programs beyond one register table, and the library's
colour-converter, lookup-table and timing arithmetic. [questions.md](questions.md) lists what is open.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md) and [the hardware contract](#4-hardware-contract) |
| reset values | Unknown: initialisation overwrites what it sets; would be settled by a read before firmware on a board |
| bring-up sequence | [start-up.md](start-up.md), [attach.md](attach.md) and PROM discovery in [the hardware contract](#4-hardware-contract) |
| interrupts | [interrupts.md](interrupts.md) |
| DMA and descriptor formats | [dma.md](dma.md) |
| byte order | registers, map RAM and ring are 32-bit big-endian words with no swapping, [dma.md](dma.md#map-ram). Memory pixel order is in the pixel packings row of section 1. Unknown: what the packer images do to bytes; would be settled by a capture |
| error behaviour | [interrupts.md](interrupts.md), [dma.md](dma.md#completion-and-errors), [attach.md](attach.md#error-paths) |
| timing and ordering | [hardware contract](#4-hardware-contract) (UST and MSC rules and genlock, from the guide) |
| revision differences | [identity as the software prints it](#2-identity-as-the-software-prints-it) and [what the board is](#1-what-the-board-is) (release 1.1 and 1.2 formats and the genlock daughtercard) |
| software expectations | [the guest software chain](#5-the-guest-software-chain) and [how Discreet selects the board](#6-how-discreet-selects-the-board) |
| pixel formats and arithmetic | [what the board is](#1-what-the-board-is) (link usage, formats, 13-bit gamma tables); packing layouts are in the guide's Appendix C (see the pixel packings row of section 1); the packer hardware is unknown, would be settled by the board's Video Library module |
| algorithms | Unknown: the library's colour-converter, lookup-table and timing arithmetic was not read; would be settled by reading `XTHD.so` |
| errata and driver workarounds | the XG error handler resets the widget before it reads the cause, [interrupts.md](interrupts.md#xg-error-interrupt). Unknown: others; would be settled by reading the library's revision-dependent paths |
| board wiring | [placement](#3-placement) and [what the board is](#1-what-the-board-is) (connector, genlock BNCs, GPI) |

Checklist: complete

## Cold read

Last read at e1ab10fbc815 on 2026-12-28: 5 gaps fixed, 3 hardware-only, 0 model approximations listed below.

Read against this page, its companions and the `sgi-xt-hdio` manual page in `sgi-origami` (there is no device model). Fixed:
the widget identity, how the PROM tells this board from the other XG boards, the PROM's register sequence, what the base
kernel's graphics driver does with the board, and the inventory type name.

Hardware-only:

1. The widget revision number.
2. What bits 31:8 of the XG configuration word read on this board.
3. The board's one-wire text beyond the field names the PROM parses.

The driver and library pages were added after that read and have not been cold read. The slot rules wait on a hardware guide;
[questions.md](questions.md) names each open item.
