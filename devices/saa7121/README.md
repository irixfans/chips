# Philips SAA7121-class digital video encoder (analogue video output of the SGI Visual Workstation 320 and 540)

The analogue video output is an I2C-controlled digital video encoder. SGI's `sgijack.sys` ("Jack Video Interface") programs it
and `sgival.dll` writes the NTSC and PAL set-up. The video DMA engine that feeds it is described in
[software/visws/video-io.md](../../software/visws/video-io.md). The chip facts come from the Philips SAA7120H; SAA7121H product
specification of 11 October 2002, whose register map matches SGI's driver table; the machine facts come from
the shipped drivers.

Also called: "Video Encoder", the ENC, `chip_7121` (SGI's driver names), the Visual Workstation's analogue video output encoder, an SAA7120 or SAA7121-family part (SAA7120H, SAA7121H; Philips calls the type ConDENC, others DENC). The driver evidence below is from the Visual Workstation 320 and 540. The O2's PROM also drives a chip at the same I2C address with the same register numbers; see [the O2 section](#the-o2-chip-at-0x88).

## Identification

| Fact | Label | Basis |
|---|---|---|
| The encoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x88`, registers `0x26` to `0x7f` | established | `sgijack.sys` 5.2.2 chip table, entry "Video Encoder" |
| The driver names the chip record `chip_7121` (nickname `ENC`), per [analog-video-option.md](../../software/visws/analog-video-option.md) | established (the name is in `sgijack.sys`; that it means this part is inferred) | `sgijack.sys` 5.2.2, chip record at `0x139a0` |
| The part is a Philips SAA712x-family encoder | inferred | Register names in `saa7127.c`: `0x2d` output port control, `0x38` and `0x39` RGB gains, `0x3a` input port control 1, `0x5a` chroma phase, `0x6b` receive port control and `0x6c` vertical trigger carry those names there. Names and numbers of the registers `0x5a` to `0x7c` (chroma phase, gains, black and blanking levels, burst amplitude, subcarrier bytes, closed-caption bytes, receive port control, trigger, multi control, first and last active line, MSB vertical) match Linux `drivers/media/i2c/saa7127.c` for the SAA7126 to SAA7129, and `saa7185.c` for the SAA7185B (`0x61` standard control, `0x62` burst amplitude, `0x63` to `0x66` subcarrier, `0x67` to `0x6a` caption bytes) |
| The part is an SAA7120 or SAA7121 (H or earlier) rather than a SAA7127 | inferred | The data sheet's bit allocation map matches SGI's table register for register, including copy guard at `0x2a` to `0x2e`, null `0x2f` to `0x39`, the V-sync shift at `0x75` (SGI writes 3, the sheet's standard value) and the two top vertical bits `0x50` at `0x7c`. The SAA7120H has Macrovision anti-taping and the SAA7121H does not; software cannot tell them apart from this table, and only the package marking would |
| Linux's drivers agree for this part and part ways for the SAA7127 | established (file contents) | `saa7127.c` has output port control at `0x2d` and RGB gains at `0x38` and `0x39`, where the sheet and SGI's table have a copy-guard byte and nulls. The SAA7121 header `saa7121.h` (linux-history `981a2edd1922`) writes the burst to `0x28` and `0x29` and zeros to the rest of `0x26` to `0x2e`, `0x38` and `0x39` |
| The values SGI writes are the data sheet's own | established | `sgival.dll` `AnalogSetTiming` (`0x6006b1be`): 525-line: burst start `0x19`, burst end `0x1d`, subcarrier bytes `0x1f 0x7c 0xf0 0x21`; 625-line: burst start `0x21`, burst end `0x1d`, subcarrier bytes `0xcb 0x8a 0x09 0x2a`; these are the sheet's recommended bursts and worked subcarrier examples, and equal the 60 Hz and 50 Hz tables in `saa7127.c` |

## Bus interface

From the data sheet, sections 7.5, 7.8 and 7.10 (**established**):

- Slave transceiver, up to 400 kbit/s. Write address `0x88` with pin `SA` low, `0x8c` with it high (the board uses `0x88`).
- A write is address, subaddress, data bytes, each acknowledged by the chip, with the subaddress incrementing after each data byte.
- Every register is write-only. A read (`0x89`) takes no subaddress and returns one status byte: bits 7:5 version (`001`), bit 4 set once the odd-field caption bytes have been encoded (a write to `0x67` or `0x68` clears it), bit 3 the same for the even field (`0x69`, `0x6a`), bits 2:1 the field sequence counter, bit 0 the field (0 odd, 1 even).
- Subaddresses `0x00` to `0x25`, `0x2f` to `0x39`, `0x3b` to `0x59`, `0x60` and `0x7d` are null: they, and every bit shown as 0, must be written with 0.
- The sheet describes no subaddress above `0x7f`. Unknown: what the chip does with one; no shipped software writes there, and since registers are write-only only a bus trace of a real part could show whether it acknowledges.

SGI's driver never issues the status read and answers register reads from its own copy (established, `read_reg`).

## Register fields

Data sheet tables 3 to 39 (**established**). Bits not listed are 0. "Preset" is what SGI's table holds for NTSC and PAL (`sgijack.sys` 5.2.2, `chipregs_7121` bytes +9 and +10; that column 0 is NTSC is inferred from the subcarrier values).

| Reg | Fields | Preset NTSC, PAL |
|---|---|---|
| `0x26`, `0x27` | wide screen signalling bits 13:0 (`0x27` bits 5:0 are the high part); `0x27` bit 7 enables it on line 23 | 0 |
| `0x28` | bit 7 use the RTCI colour-detect bit, bit 6 take field rate from RTCI, bits 5:0 burst start in clocks | 0 (the library writes `0x19` or `0x21`) |
| `0x29` | bits 5:0 burst end | 0 (the library writes `0x1d`) |
| `0x2a` to `0x2d` | copy-guard bytes: odd field first and second, even field first and second | 0 |
| `0x2e` | bits 7:6 copy-guard encoding: off, field 1, field 2, both | 0 |
| `0x3a` | 7 colour bars; 4 take horizontal and vertical sync from CCIR 656 codes on the input port instead of `RCV1`/`RCV2`; 1 Y is straight binary (else two's complement); 0 the same for Cb and Cr | `1f`, `1f` (bits 3:2 are reserved in the sheet) |
| `0x5a` | subcarrier phase against horizontal sync, 360/256 degrees per step | `aa`, `aa` |
| `0x5b`, `0x5c` | U and V gain, low 8 bits | `81 bd`, `82 b6` |
| `0x5d` | 7 U gain bit 8; 6 take odd/even from RTCI; 5:0 black level | `3c`, `2d` |
| `0x5e` | 7 V gain bit 8; 6 take subcarrier phase reset from RTCI; 5:0 blanking level | `3a`, `3f` |
| `0x5f` | 7:6 cross-colour reduction filter (0 off, 1 to 3); 5:0 blanking level during vertical blanking | `3a`, `3f` |
| `0x61` | 6 DACs forced to lowest output; 5 PAL switch inverted (with RTC); 4 7.5 IRE set-up luminance gain; 2 standard chroma bandwidth (0 is wider); 1 PAL; 0 858 clocks per line (else 864) | `15`, `06` |
| `0x62` | 7 real-time control of the subcarrier from a decoder's RTCI stream; 6:0 burst amplitude | `ee`, `ce` |
| `0x63` to `0x66` | subcarrier increment, low byte first: round(subcarrier / clock times 2^32) | `1f 7c f0 21`, `cb 8a 09 2a` |
| `0x67` to `0x6a` | caption data, odd field then even field, two bytes each, parity in the top bit | 0 |
| `0x6b` | 7:6 `RCV1` signal (0 vertical sync, 1 frame sync, 2 field sequence); 5 take horizontal sync from `RCV2`; 4 `RCV1` is an output; 3 `RCV1` active low; 2 composite blanking on `RCV2`; 1 `RCV2` is an output; 0 `RCV2` active low | `6c`, `6c` |
| `0x6c`, `0x6d` | horizontal trigger phase, 11 bits (`0x6c` is bits 7:0, `0x6d` bits 7:5 are bits 10:8); `0x6d` bits 4:0 vertical trigger in half lines | `9a 60`, `ae 60` |
| `0x6e` | 7 force standard vertical blanking; 5:4 subcarrier phase reset (none or from RTCI, every 2 lines, every 8 fields, every 4 fields); 1:0 field length (interlaced, or non-interlaced 312/262 or 313/263 lines) | 0 |
| `0x6f` | 7:6 line 21 encoding (off, odd, even, both); 5 teletext on; 4:0 caption line (value + 4 for 525-line, + 1 otherwise) | 0 |
| `0x70` to `0x72` | `RCV2` output start and end, 11 bits each; `0x72` bits 2:0 and 6:4 are the high bits | 0 |
| `0x73`, `0x74` | teletext request start and data delay (at least 2) | 0 |
| `0x75` | vertical sync shift between `RCV1` and `RCV2`, 3 bits, standard value 3 | `03`, `03` |
| `0x76` to `0x79` | teletext first and last line, odd then even field | 0 |
| `0x7a`, `0x7b` | first and last active line, low 8 bits (first line is value + 4 for 525-line, + 1 otherwise; last is value + 3, or the value) | `04 03`, `06 35` |
| `0x7c` | 7 60 Hz world standard teletext; 6 last active line bit 8; 4 first active line bit 8; 3:0 teletext line bits 8 | `40`, `40` |
| `0x7e`, `0x7f` | disable teletext on single lines 5 to 12 and 13 to 20 | 0 |

The presets make the encoder take its sync from the codes in the data stream (`0x3a` bit 4), turn on real-time subcarrier control
(`0x62` bit 7, presumably from the [SAA7111](../saa7111/README.md) decoder's RTCI output; inferred, the wiring is not held), and in the
NTSC column select 858 clocks with 7.5 IRE set-up (established as table bytes; a registry value can replace any of them).

## Registers SGI's driver exposes

From the Windows 2000 build of `sgijack.sys` 5.2.2 (20,320 bytes, SHA-256 `7f94ba7d...`, the build whose addresses [the driver page](../../software/visws/analog-video-option.md#provenance) gives), the Video Encoder register table `chipregs_7121` at `0x13400` (90 entries of 16 bytes, so it ends at the chip record `chip_7121` at `0x139a0`). Names are the driver's strings; the third column is the write mask the
driver keeps (zero means no bits are exposed to the control panels).

| Reg | Driver name | Mask | Reg | Driver name | Mask |
|---|---|---|---|---|---|
| `0x26` | wide screen signal 0 | `0xff` | `0x66` | subcarrier 3 | `0xff` |
| `0x27` | wide screen signal 1 | `0xff` | `0x67` | cc odd field first | `0xff` |
| `0x28` | burst start | `0xff` | `0x68` | cc odd field second | `0xff` |
| `0x29` | burst end | `0xff` | `0x69` | cc even field first | `0xff` |
| `0x2a` | copy guard odd 0 | `0xff` | `0x6a` | cc even field second | `0xff` |
| `0x2b` | copy guard odd 1 | `0xff` | `0x6b` | recv port control | `0xff` |
| `0x2c` | copy guard even 0 | `0xff` | `0x6c` | trigger control 0 | `0xff` |
| `0x2d` | copy guard even 1 | `0xff` | `0x6d` | trigger control 1 | `0xff` |
| `0x2e` | copy guard enable | `0xff` | `0x6e` | multi control | `0xff` |
| `0x3a` | input port control | `0x9f` | `0x6f` | cc/ttx enable | `0xff` |
| `0x5a` | chroma phase | `0xff` | `0x70` | rcv2 out start | `0xff` |
| `0x5b` | gain u | `0xff` | `0x71` | rcv2 out end | `0xff` |
| `0x5c` | gain v | `0xff` | `0x72` | msbs rcv2 out | `0x77` |
| `0x5d` | gain u/black level | `0xff` | `0x73` | ttx h start | 0 |
| `0x5e` | gain v/black level | `0xff` | `0x74` | ttx h delay | 0 |
| `0x5f` | CCR/blanking | `0xff` | `0x75` | vsync shift | `0x07` |
| `0x61` | standard control | `0x7f` | `0x76` to `0x79` | ttx odd and even v start and end | 0 |
| `0x62` | burst amplitude | `0xff` | `0x7a` | first active line | `0xff` |
| `0x63` | subcarrier 0 | `0xff` | `0x7b` | last active line | `0xff` |
| `0x64` | subcarrier 1 | `0xff` | `0x7c` | msb vertical | `0x50` |
| `0x65` | subcarrier 2 | `0xff` | `0x7e`, `0x7f` | ttx disable 0 and 1 | 0 |

The driver's "gain u/black level" and "gain v/black level" at `0x5d` and `0x5e` are `saa7127.c`'s black and blanking levels;
the names are SGI's. The encoder's data input is the 8-bit digital stream from the output video channel; its sync
inputs are the receive-port and trigger registers.

The other 44 of the 90 entries, subaddresses `0x2f` to `0x39`, `0x3b` to `0x59`, `0x60` and `0x7d`, are named "reserved" with write mask 0 (established: the 1999 build's `sgijack.sys`, 15,216 bytes, SHA-256 `7dc0133d...`, encoder table at `0x12c08`; the 2001 build at `0x13400` was not re-read for these entries).

## Video path

Data sheet sections 7 and 8 (**established**). The input is 8-bit multiplexed Cb-Y-Cr-Y (CCIR 656) at 27 MHz, 720 active pixels a
line, with CCIR 601 levels (Y 16 to 235, Cb and Cr centred on 128). The colour-bar generator replaces it from an internal table.
Luminance gets a fixed gain (chosen by the set-up bit) and a programmable offset; chrominance gets the U and V gains, the burst is
inserted, and both are interpolated to 27 MHz (chroma through selectable-bandwidth filters) and quadrature-modulated on the
programmed subcarrier. Three 10-bit DACs drive Y, C and composite, composite scaled by 15/16. There is no gamma table. The chip has
no interrupt output and no DMA; its only other outputs are the `RCV1`/`RCV2` syncs, the teletext request and the crystal clock.
The sheet gives the filters as response curves only. Unknown: their coefficients; nothing reads the analogue output back, so no
software depends on them.

## What a model needs

An I2C slave at `0x88` that acknowledges its address and every byte, takes a subaddress and then data with auto-increment, and keeps
what is written. A read returns the status byte (version `001` in bits 7:5), not the addressed register. The shipped driver writes only
`0x26` to `0x7f` and never reads, so a model that returns stored bytes, or drops writes it does not use, behaves the same for it. Output
pixels can be dropped.

## The O2 chip at 0x88

The O2 PROM's video timing set-up (4.18, [prom-firmware-video-i2c.md](../../software/firmware/ip32/prom-firmware-video-i2c.md#the-chips-and-tables-inferred-meaning-established-layout)) addresses a chip at 8-bit write address `0x88` on the MACE I2C master, registers `0x3a` to `0x7d`, probed by a read of its current register (established, read once). It writes every register of its table for NTSC or PAL, sets register `0x3a` to `0x80` for the colour-bars output, and sets or clears bit 3 of register `0x61` for analogue genlock (the PROM's genlock value `0x80`; any other value clears it). (On this page's part `0x61` bit 3 is reserved and the real-time control bit is `0x62` bit 7, so the O2 chip is laid out differently.) Register numbers `0x3a` and `0x61`, and the colour-bar value in `0x3a` that `saa7127.c` also writes, agree with this page's table, so the chip is probably the same encoder family (inferred); the part number and whether it is the same part as on the Visual Workstation are unknown; a photograph of the encoder's markings on an O2 and on a Visual Workstation would settle both. The O2's IRIX video driver names this chip 7185, not 7121, and gives the registers SAA7185 names ([O2 media modules](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them)), so the O2 part is an SAA7185 family encoder (inferred), described on [the SAA7185B page](../saa7185/README.md). For that family, bit 3 of register `0x61`, the genlock bit, is `RTCE`, real-time control of the generated subcarrier frequency by a video decoder (SAA7185B preliminary specification of 3 July 1996, subaddress `0x61` table; inferred for this chip).

## Behaviour summary

Source key: [sheet] is the Philips SAA7120H; SAA7121H product specification, 11 October 2002 (36 pages, supersedes 6 January 1997);
[driver] is `sgijack.sys` 5.2.2 as read in [the driver page](../../software/visws/analog-video-option.md); [lib] is `sgival.dll` 5.2.2.
The sheet ratings are for the SAA7120H and SAA7121H; that the fitted chip is one of them is inferred ([identification](#identification)).

- **Reset.** The active-low `RESET` pin puts every digital I/O in input mode, aborts any I2C transfer and sets `0x3a` to `0x03`, `0x61` to `0x06`, `0x6b` and `0x6e` to `0x00` and `0x7c` bit 7 to 0; the sheet says no other register is affected (established, [sheet] section 7.1). Its field tables also call some other settings the default after reset (burst `0x21` to `0x1d`, burst amplitude `0x2f`, blanking level `0x35`, wide screen signalling, captions and real-time control off), which contradicts that sentence; treat those as inferred. Unknown: the contents of the remaining registers at power-on; the sheet gives none and registers cannot be read, so only the analogue output of a real part could show them. No shipped software depends on them: the driver writes its whole table first.
- **Bring-up.** At start-up the driver writes every register of its table, from a registry value or the table's preset, and the library then writes the burst and subcarrier values when the standard changes: 525-line burst start `0x19`, end `0x1d`, subcarrier `1f 7c f0 21`; 625-line start `0x21`, end `0x1d`, subcarrier `cb 8a 09 2a` ([lib] `AnalogSetTiming`; established). These are the sheet's recommended bursts and its two worked subcarrier examples. Order beyond that is in [presence and load](../../software/visws/analog-video-option.md#presence-and-load).
- **Interrupts and DMA.** None: the chip has neither (established, [sheet] pin list). It takes the output channel's digital stream, which the channel's DMA fills ([video-io.md](../../software/visws/video-io.md#dma-model)).
- **Ordering and timing.** The sheet states no settling time after a write (established as absent). The driver inserts none, polls the master for acknowledge and retries a timed-out write twice (established, [master section](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000)).
- **Errors.** The chip acknowledges its address and each byte and reports nothing else; the status byte has no error bit (established, [sheet]). A missing acknowledge and a bus error are the I2C master's to report.
- **Errata.** Unknown: no erratum sheet is held; a Philips errata sheet would settle it. The driver names no workaround. The reset contradiction above is in the sheet itself.
- **Board wiring.** Write address `0x88` on the master at `0xff005000`, so `SA` is low (inferred). The sheet's three DACs match composite and S-Video (the jacks are inferred, [what the board is](../../software/visws/analog-video-option.md#what-the-board-is)). Unknown: the pin-level wiring of `RCV1`, `RCV2`, `RTCI`, clock and connectors; a board schematic or continuity trace would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register fields](#register-fields) and [Registers SGI's driver exposes](#registers-sgis-driver-exposes) |
| reset values | [Behaviour summary](#behaviour-summary); Unknown: power-on contents of the registers reset leaves alone; the sheet gives none and they are write-only, so they are settled by a real part's output alone |
| bring-up sequence | [Behaviour summary](#behaviour-summary) and [presence and load](../../software/visws/analog-video-option.md#presence-and-load) |
| interrupts | Not applicable: the pin list has no interrupt output |
| DMA and descriptor formats | Not applicable: the chip is not a bus master |
| byte order | [Bus interface](#bus-interface): one byte per register; subcarrier and caption bytes low first |
| error behaviour | [Bus interface](#bus-interface) and [Behaviour summary](#behaviour-summary); Unknown: the response to a subaddress above `0x7f`; settled by a bus trace of a real part |
| timing and ordering | [Bus interface](#bus-interface) and [Behaviour summary](#behaviour-summary) |
| revision differences | [Identification](#identification) (SAA7120H against SAA7121H, status version `001`) |
| software expectations | [Register fields](#register-fields) and [what a model needs](#what-a-model-needs) |
| pixel formats and arithmetic | [Video path](#video-path) and [Register fields](#register-fields) |
| algorithms | [Video path](#video-path); Unknown: the filter coefficients; the sheet gives curves only and no software reads the analogue output; settled by a measurement of the output of a real part |
| errata and driver workarounds | Unknown: no erratum sheet held and the driver names no workaround; settled by a Philips errata sheet |
| board wiring | [Behaviour summary](#behaviour-summary); Unknown: pin-level wiring; settled by a board schematic or continuity trace |

Checklist: complete

## Cold read

Last read at 368040b4bba4 on 2026-12-28: 7 gaps fixed, 6 hardware-only, 4 model approximations listed below. Read against QEMU `sgi-origami` at
`0530deaf1b40`, whose model (`jack.rs` in `rust/hw/i386/sgi-visws-io`) differs from the data sheet in ways the shipped driver
cannot see. It resets every register to 0 (the sheet: `0x3a` = `0x03`, `0x61` = `0x06`), returns the stored byte on a read (the
sheet: the status byte), stores writes to null subaddresses and drops those from `0x80` up, and drops the pixels.

Hardware-only: the power-on contents of the registers reset leaves alone; the response to a subaddress above `0x7f`; the filter
coefficients; errata; the pin-level wiring; the package marking (SAA7120H or SAA7121H); and the part number of the O2's chip.
