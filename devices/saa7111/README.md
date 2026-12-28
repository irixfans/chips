# Philips SAA7111A video decoder (analogue video input of the SGI Visual Workstation 320 and 540)

The analogue video input of the Visual Workstation is an I2C-controlled video decoder. SGI's `sgijack.sys` ("Jack Video
Interface") programs it; the video DMA engine is described in [software/visws/video-io.md](../../software/visws/video-io.md).
Register meanings below come from Philips's *SAA7111A Enhanced Video Input Processor* product specification of
15 May 1998, cited as [A] with its printed page. The preliminary specification of the plain SAA7111 (30 October 1996),
cited as [prelim], differs in a few places noted below.

Also called: the VIP, "Video Decoder", `chip_7111A` (SGI's driver names), the Visual Workstation's analogue video input decoder, the Philips SAA7111A or EVIP (Enhanced Video Input Processor). The Visual Workstation 320 and 540 carry this chip too. The O2 analog video module carries a SAA7111-family decoder as well, per the driver's chip number and addresses (inferred); its register writes are on [the SAA7111 on the O2 module](av-module.md) and the module's identification is on [O2 media modules](../../platforms/ip32/media-modules.md).

## Identification

| Fact | Label | Basis |
|---|---|---|
| The decoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x48` | established | `sgijack.sys` 5.2.2 chip table, entry "Video Decoder"; same table gives register range `0x00` to `0x1f` |
| The driver names the chip record `chip_7111A` (nickname `VIP`) | established (a name in the driver) | [analog-video-option.md](../../software/visws/analog-video-option.md) |
| The part is a Philips SAA7111 family decoder | established | SGI's library names it: `sgival.dll` 5.2.2 has a function `SAA7111IsGenlockSource` (address `0x6006abea`), from its symbol file |
| The part is the **SAA7111A** rather than the SAA7111 | inferred | The driver names it `7111A`, and the registers it marks reserved (`0x01`, `0x0f`, `0x14`, `0x18`, `0x19`, `0x1d`, `0x1e`) are exactly the ones [A] page 42 reserves. [prelim] also reserves `0x13` to `0x19`, and the driver uses `0x13` and `0x15` to `0x17`. No part marking has been seen |

## Registers SGI's driver exposes

From the driver's table (name, three-letter code where it has one, register number, write mask). Each entry in the driver's table is a word whose low byte is the write mask and whose bits 11:8 are flags: flags `6` marks a byte read from the bus and read-only (word `0x6ff`), flags `2` a read-write byte (word `0x2ff` for a full mask, `0x2bf` for a mask of `0xbf`), flags `1` a reserved byte (`0x100`). The Mask column prints the write mask of the read-write bytes and says read-only for flags `6` (established; the flag meanings follow the expander entry read in [the driver page](../../software/visws/analog-video-option.md)). Names are the driver's strings.

| Reg | Driver name | Code | Mask | Reg | Driver name | Code | Mask |
|---|---|---|---|---|---|---|---|
| `0x00` | chip version | REV | read-only | `0x11` | output control 1 | OC1 | `0xbf` |
| `0x02` | analog input control 1 | AIC1 | `0xff` | `0x12` | output control 2 | OC2 | `0xdf` |
| `0x03` | analog input control 2 | AIC2 | `0x7f` | `0x13` | output control 3 | OC3 | `0xff` |
| `0x04` | analog input control 3 | AIC3 | `0xff` | `0x15` | V_GATE1_START | VGS | `0xff` |
| `0x05` | analog input control 4 | AIC4 | `0xff` | `0x16` | V_GATE1_STOP | VGSTP | `0xff` |
| `0x06` | horizontal sync start | HSS | `0xff` | `0x17` | V_GATE1_MSB | VGM | `0xff` |
| `0x07` | horizontal sync stop | HSTP | `0xff` | `0x1a` | text slicer status | TSS | read-only |
| `0x08` | sync control | | `0xef` | `0x1b` | text slicer byte 1 | TSB1 | read-only |
| `0x09` | luminance control | LCR | `0xff` | `0x1c` | text slicer byte 2 | TSB2 | read-only |
| `0x0a` | luminance brightness | | `0xff` | `0x1f` | status | STAT | read-only |
| `0x0b` | luminance contrast | LCST | `0xff` | | | | |
| `0x0c` | chroma saturation | | `0xff` | | | | |
| `0x0d` | chroma hue control | CHC | `0xff` | | | | |
| `0x0e` | chroma control | | `0xff` | | | | |
| `0x10` | format/delay control | FDC | `0xff` | | | | |

Established, read from the table in `sgijack.sys` (the `.data` section from `0x13188`, the Video Decoder record at `0x13388`).

## Register fields

Bits from the left are D7 to D0; `-` is unused and must be written 0 (established, [A] pages 42 to 57). Subaddresses
`0x01`, `0x0f`, `0x14`, `0x18`, `0x19`, `0x1d` and `0x1e` are reserved. The start value is what [A] page 64 tells a
host to load; it is not a reset value.

| Reg | D7 to D0 | Start |
|---|---|---|
| `0x00` | `ID07`..`ID00`, chip version; write 0 before reading | read only |
| `0x02` | `FUSE1:0 GUDL2:0 MODE2:0` | `0xc0` |
| `0x03` | `- HLNRS VBSL WPOFF HOLDG GAFIX GAI28 GAI18` | `0x33` |
| `0x04`, `0x05` | `GAI17:10`, `GAI27:20`, static gain of the two channels | `0x00` |
| `0x06`, `0x07` | `HSB7:0`, `HSS7:0`, horizontal sync begin and stop, step 8/LLC | `0xeb`, `0xe0` |
| `0x08` | `AUFD FSEL EXFIL - VTRC HPLL VNOI1:0` | `0x88` |
| `0x09` | `BYPS PREF BPSS1:0 VBLB UPTCV APER1:0` | `0x01` |
| `0x0a` to `0x0d` | brightness, contrast, saturation, hue | `0x80`, `0x47`, `0x40`, `0x00` |
| `0x0e` | `CDTO CSTD2:0 DCCF FCTC CHBW1:0` | `0x01` |
| `0x10` | `OFTS1:0 HDEL1:0 VRLN YDEL2:0` | `0x40` |
| `0x11` | `GPSW CM99 FECO COMPO OEYC OEHV VIPB COLO` | `0x1c` |
| `0x12` | `RTSE1:0 TCLO CBR RGB888 DIT AOSL1:0` | `0x00` (the binary column of the same table shows `0x01`) |
| `0x13` | `VCTR1:0 CCTR1:0 BCHI1:0 BCLO1:0` | `0x00` |
| `0x15`, `0x16` | `VSTA7:0`, `VSTO7:0`, start and stop of the vertical gate | `0x00` |
| `0x17` | `- - - - - - VSTO8 VSTA8` | `0x00` |
| `0x1a` | `- - - - F2VAL F2RDY F1VAL F1RDY` | read only |
| `0x1b`, `0x1c` | parity error flag, then seven data bits of the first and second line-21 byte | read only |
| `0x1f` | `STTC HLCK FIDT GLIMT GLIMB WIPA SLTCA CODE` | read only |

## What a model needs

The video drivers reach the decoder only through the board's I2C master. The shipped driver needs the master (see
[video-io.md](../../software/visws/video-io.md#the-analogue-front-end-sgijacksys)) and a decoder that acknowledges write
address `0x48`, accepts writes to its writable registers and answers register reads. It checks no chip version or status
value, so a decoder whose registers `0x00` and `0x1f` read 0 loads and the control panel opens
([the driver page](../../software/visws/analog-video-option.md#minimal-model); established).

On the real part, bits 7:4 of register `0x00` are the version: `0001` for V1 and `0010` for V2 (established, [A] page 43,
which lists no other; its feature list also speaks of behaviour from version 3). [A] calls bits 3:0 reserved. Linux
`drivers/media/i2c/saa7115.c` writes each index 0 to 15 to register `0x00` and reads it back; the low nibble after index
`n` is character `n` of the chip's name, and Linux requires `f`, `7`, `1`, `1` for indices 1 to 4 and the family digit
`1` at index 5 (established). It tells the A part from the plain one by a non-zero high nibble after index 0. A model
that must pass that probe returns `0x1` or `0x2` in the high nibble and the name digit for the last index written in the
low one. The low nibble after index 0 and after indices above 5 is unknown; reading them on a real part would settle it,
and nothing held depends on them.

## What the user library does

Two builds of `sgival.dll` were read: the 1999 OEM CD's (72,976 bytes, SHA-256
`8a6da6ad329184e0787b2fec0ed035398471c5435b67be2b3fdb6ea6636124b8`) and Digital Media 5.2.2's for NT 4.0 (66,320 bytes,
SHA-256 `90ed79ac99d702985f016e1e9e97668aabe3c7ea6ce0b4075f65cbb155ec8419`). Both carry the same control table, byte for
byte (register, mask and shift for controls 1 to 62; `0x6006fbe8` in 1999, `0x6006ec98` in 5.2.2), and reach the chip
through two `sgijack.sys` requests, get register (`0x222a80`) and set register (`0x222a84`), wrapped in a masked read and
a read-modify-write (`0x6006c310` and `0x6006c1b0`; `0x6006afcc` and `0x6006aeba`).

- **Input selection.** `AnalogSetSourceJack` (`0x6006c660`; 5.2.2 `0x6006b184`) writes `MODE` (register `0x02` bits
  2:0) and `BYPS` (register `0x09` bit 7): 0 and 0 for the composite input, 7 and 1 for S-Video (established). Mode 0
  takes CVBS from `AI11`; mode 7 takes Y from `AI12` and C from `AI22` ([A] pages 43 to 45). So the composite jack is
  wired to `AI11` and the S-Video jack to `AI12` and `AI22` (inferred).
- **Signal presence.** Both builds read all of register `0x1f` and report 0 when `CODE` is clear, otherwise 1 when
  `FIDT` is set (525 lines) and 2 when it is clear (625 lines) (established). No other bit is tested. In 1999 this is
  `HardwareGetSignalPresent` (`0x6006c440`), which on one branch first selects the queried jack as above, so a query can
  write registers `0x02` and `0x09` (established; that the other branch means the decoder is already in use is
  inferred). In 5.2.2 `HardwareGetSignalPresent` (`0x6006b0d6`) reads nothing for an analog input. The exported
  `valUpdateAnalogSignalPresent` (`0x6006d144`) does the read, after reading `MODE` to decide which jack the answer
  belongs to (below 4, composite; otherwise S-Video) (established).
- **Input channel.** The decoder is not tied to one video channel: `valOpenPath` (`0x60069500`; 5.2.2 `0x60068a6b`),
  for an input path, opens `SGILIVI2` and, if that open fails, `SGILIVI1` (established). So either input channel can take
  the decoder's stream (inferred; see [video-io.md](../../software/visws/video-io.md)).

## Behaviour

- **Reset.** Power-on, a low `CE` pin, a failed clock or a supply below 2.7 V reset the chip. The video outputs and
  `HREF`, `VREF`, `HS` and `VS` go to 3-state, `SDA` becomes active again after an internal sequence, and the outputs
  stay off until the host programs them (established, [A] pages 13, 35 and 36). The sheet gives no power-on register
  contents. They are unknown; a first read of real silicon before any write would settle them. It only matters to a host
  that reads a register before writing it.
- **Bring-up.** The host loads the start values in [register fields](#register-fields); "a complete I2C-bus transmission
  is required" after reset ([A] pages 36 and 63). Register `0x00` is written 0 before it is read ([A] page 41). The
  driver resets the I2C master twice and then loads its register table from registry values, with `0xff` as the default;
  a failed write fails its load ([presence and load](../../software/visws/analog-video-option.md#presence-and-load);
  established).
- **I2C.** Write address `0x48` or `0x4a` and read address `0x49` or `0x4b` by the `IICSA` pin; the sheet's read is a
  subaddress write followed by a repeated start. Several data bytes auto-increment the subaddress, and the chip may
  stretch `SCL` low while it transmits (established, [A] page 41). SGI's address `0x48` is `IICSA` low.
- **Interrupts.** None: no interrupt pin is listed, and status and the text slicer are polled over I2C (established,
  [A] pages 6, 7 and 13). The driver connects no interrupt (established).
- **DMA.** None: the chip is not a bus master. Its video output bus feeds the input video channel, which does the DMA
  ([video-io.md](../../software/visws/video-io.md#dma-model)).
- **Byte order.** Registers are single bytes. `OFTS1:0` picks the output: RGB (565 or 888 by `RGB888`), YUV 4:2:2 16-bit,
  YUV 4:1:1 12-bit or CCIR-656 8-bit (established, [A] page 51). SGI's choice is a per-standard preset in the driver.
- **Status and errors.** `CODE` means a colour signal of the selected standard was found, `SLTCA` slow time constant
  active, `WIPA` white-peak loop active, `GLIMB` and `GLIMT` gain at its bottom or top limit, `FIDT` 60 Hz, `HLCK`
  horizontal lock **lost** and `STTC` VTR time constant (established, [A] page 57).
- **Line-21 text slicer.** `F1VAL` and `F2VAL` say the field carries caption data, `F1RDY` and `F2RDY` that new bytes
  have arrived. Reading the data clears the field's ready bit until more arrives (established, [A] page 13). Which of
  the reads of `0x1a` to `0x1c` clears it is unknown; trying each on a real part would settle it. No driver read here
  uses the slicer.
- **Timing.** One 24.576 MHz third-overtone crystal; the digital delay from ADC to output is 179 line-locked clocks with
  `YDEL` at 0 (established, [A] page 26; [prelim] page 22 says 139 for the plain part).
- **Pixel arithmetic.** `Y = Int(CONT / 71 x (Y - 128)) + BRIG` and `UV = Int(SATN / 64 x (C - 128)) + 128`, both limited
  to 1 to 254 (established, [A] page 37). The start values `0x47`, `0x80` and `0x40` make these identity. The contrast
  table on [A] page 49 labels `0x40`, not `0x47`, as gain 1.0.
- **Algorithms.** Gain control with white-peak limiting, clamping, chroma demodulation with four bandwidths, the
  luminance filters and the slicer are described and their response curves plotted ([A] pages 11 to 13 and 58 to 62).
  Filter coefficients and the gain loop's constants are unknown; measuring a real part would settle them.
- **Revisions.** The version nibble is V1 or V2 (above). Which version SGI fitted is unknown; reading register `0x00`
  on a Visual Workstation would settle it, and neither SGI's driver nor Linux depends on the number. The plain SAA7111
  reads 0 there and lacks `0x13` and `0x15` to `0x17`.
- **Errata.** Unknown: no erratum sheet is held and the drivers read here name no workaround. A Philips errata notice
  for the SAA7111A would settle it.
- **Reserved space.** What reserved registers and unused bits read back is unknown; a read of a real part would settle
  it.
- **Board wiring.** I2C write address `0x48` on the master at `0xff005000` (established, the driver's chip table). Jack
  wiring is inferred, from [the input selection](#what-the-user-library-does). See also
  [what the board is](../../software/visws/analog-video-option.md#what-the-board-is).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) and [register fields](#register-fields) |
| reset values | Unknown: power-on register contents; settled by a first read of real silicon before any write. Reset conditions are in [behaviour](#behaviour) |
| bring-up sequence | [Behaviour](#behaviour) and [presence and load](../../software/visws/analog-video-option.md#presence-and-load) |
| interrupts | [Behaviour](#behaviour): none |
| DMA and descriptor formats | [Behaviour](#behaviour): the chip is not a bus master |
| byte order | [Behaviour](#behaviour) |
| error behaviour | [Behaviour](#behaviour) (status byte) |
| timing and ordering | [Behaviour](#behaviour) and [the I2C master](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000) |
| revision differences | [Identification](#identification), [what a model needs](#what-a-model-needs) and [behaviour](#behaviour) |
| software expectations | [What a model needs](#what-a-model-needs) and [what the user library does](#what-the-user-library-does) |
| pixel formats and arithmetic | [Behaviour](#behaviour) |
| algorithms | Unknown: filter coefficients and gain loop constants; settled by measuring a real part ([behaviour](#behaviour)) |
| errata and driver workarounds | Unknown: settled by a Philips errata notice for the SAA7111A |
| board wiring | [Behaviour](#behaviour) and [what the board is](../../software/visws/analog-video-option.md#what-the-board-is) |

Checklist: complete

## Cold read

Last read at 49fdb469 on 2026-12-28, against QEMU `sgi-origami` b9ee65669ee1
(`rust/hw/i386/sgi-visws-io/src/jack.rs` and the analog video manual page). This page is enough to implement or review
the decoder's register behaviour.

The model differs from the page here:

- Every register resets to 0; the real power-on contents are unknown.
- Register `0x00` reads back what was last written, so there is no version nibble and no name digit, and Linux's probe
  does not identify the chip. See [what a model needs](#what-a-model-needs).
- Writes to the read-only registers `0x00`, `0x1a` to `0x1c` and `0x1f` are stored; the part treats them as read only.
- Reserved registers and unused bits are stored and read back. [A] only says to write them 0, and SGI's write masks
  limit what its driver writes, not what the part stores.
- `0x1f` reads 0 unless written: no signal on either analog input, and horizontal lock held.

Left open, all needing a real part or a document nobody holds: power-on register contents, the fitted chip version, the
low nibble of register `0x00` outside indices 1 to 5, which read clears a slicer ready bit, what reserved bits read,
filter and gain loop constants, and errata.
