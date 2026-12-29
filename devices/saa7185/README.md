# Philips SAA7185B video encoder (O2 analog video output)

The digital video encoder of the O2's analog video module, I2C write address `0x88` on the [MACE I2C master](../mace_i2c/README.md). Also called the DENC2-M6, and `ENC` or 7185 in the IRIX driver. That the fitted part is the B version is **inferred**: the driver takes status bits 7:5 = `100` as revision 1, and `100` is the data sheet's version code. How the module is detected and driven is on [O2 media modules](../../platforms/ip32/media-modules.md#module-bring-up-and-control). The [SAA7121](../saa7121/README.md) page covers a different encoder, on the Visual Workstation.

Also searched as: SAA7185, SAA7185B, SAA7184 (the sibling with Macrovision), DENC2-M6, DENC, ENC, 7185, the O2 video encoder, composite and S-Video output encoder, I2C `0x88` (seven-bit `0x44`), Linux `saa7185.c`.

## Bus behaviour

From the Philips SAA7184/SAA7185B preliminary specification of 3 July 1996, pages 9, 13 and 22 (**established**):

- Write is address, subaddress, data, with subaddress auto-increment. Every register is write-only. The write address is `0x88`, or `0x8c` when pin 61 (`SA`) is high; O2 uses `0x88`.
- A read (`0x89`) takes no subaddress and returns the one status byte: `VER` in bits 7:5 (`100`), closed-caption odd and even field done in bits 4 and 3, field sequence counter in bits 2:0 (bit 0 is low in odd fields). Bit 4 clears when `0x67` or `0x68` is written and bit 3 when `0x69` or `0x6a` is written; each sets once its bytes have been encoded (page 22).
- A read after a subaddress write also returns the status byte, since a read has no subaddressing (**inferred** from the note under table 6, page 13). The counter covers the colour sequence of four fields for NTSC or eight for PAL (**inferred** from its three bits and the field-sequence signal, page 19). What bits 4 to 0 read straight after reset is **unknown**; no driver uses them.

The IRIX driver agrees: it reads the chip only this way (to probe it and to find the revision) and answers every register read from its own copy of what it wrote. The O2 PROM probes it the same way, with a read that sends no subaddress ([PROM page](../../software/firmware/ip32/prom-firmware-video-i2c.md#the-chips-and-tables-inferred-meaning-established-layout)), and the Linux `saa7185.c` driver for other boards takes only bits 7:5 from that byte (**established** from the driver).

## Reset, formats and timing

From the same specification (**established**):

- Reset (`RES` low) aborts any bus transfer, puts every digital I/O pin in input mode and sets register `0x3a` to `0x1f`, `0x61` to `0x06`, and `0x6c` and `0x7a` to `0x00`. It does not change the other registers (page 9).
- The pin list has no interrupt output and the chip is not a bus master.
- The I2C slave takes transfers at up to 400 kbit/s (page 9). The pixel master clock `LLC` is 27 MHz.
- Pixel input is CCIR 601 levels as 8-bit multiplexed Cb, Y, Cr (CCIR 656) on the MPEG port, or on the video port either that or 16-bit Y with multiplexed Cb and Cr (pages 9 and 10).
- `VER` is `100` for the current version and changes with any version that has a different programming model. Macrovision copy protection is an option of the SAA7184 only (page 1).

## Registers IRIX loads

Source: IRIX 6.5.30 `mvp.o`, SHA-256 `214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`; table at `.data` `0x268`, chip descriptor `.data` `0x6a8`. **Established** as what the driver writes. It writes the column for the timing in force in ascending order, in auto-increment runs (`0x92ec`), skipping the reserved `0x3b` to `0x41` and `0x74` to `0x76`.

| Register | Driver name | NTSC | PAL | Read-back |
|---|---|---|---|---|
| `3a` | input port control | `1f` | `1f` | copy |
| `42` | osd lut y0 | `6b` | `6b` | copy |
| `43` | osd lut u0 | `00` | `00` | copy |
| `44` | osd lut v0 | `00` | `00` | copy |
| `45` | osd lut y1 | `22` | `22` | copy |
| `46` | osd lut u1 | `ac` | `ac` | copy |
| `47` | osd lut v1 | `0e` | `0e` | copy |
| `48` | osd lut y2 | `03` | `03` | copy |
| `49` | osd lut u2 | `1d` | `1d` | copy |
| `4a` | osd lut v2 | `ac` | `ac` | copy |
| `4b` | osd lut y3 | `f0` | `f0` | copy |
| `4c` | osd lut u3 | `c8` | `c8` | copy |
| `4d` | osd lut v3 | `b9` | `b9` | copy |
| `4e` | osd lut y4 | `d4` | `d4` | copy |
| `4f` | osd lut u4 | `38` | `38` | copy |
| `50` | osd lut v4 | `47` | `47` | copy |
| `51` | osd lut y5 | `c1` | `c1` | copy |
| `52` | osd lut u5 | `e3` | `e3` | copy |
| `53` | osd lut v5 | `54` | `54` | copy |
| `54` | osd lut y6 | `a3` | `a3` | copy |
| `55` | osd lut u6 | `54` | `54` | copy |
| `56` | osd lut v6 | `f2` | `f2` | copy |
| `57` | osd lut y7 | `90` | `90` | copy |
| `58` | osd lut u7 | `00` | `00` | copy |
| `59` | osd lut v7 | `00` | `00` | copy |
| `5a` | chroma phase | `aa` | `aa` | copy |
| `5b` | gain u | `81` | `82` | copy |
| `5c` | gain v | `bd` | `b6` | copy |
| `5d` | gain u/black level | `3c` | `2d` | copy |
| `5e` | gain v/blank level | `3a` | `3f` | copy |
| `5f` | X-Col_Select | `3a` | `3f` | copy |
| `60` | cross color reduction | `00` | `00` | copy |
| `61` | standard control | `15` | `06` | copy |
| `62` | burst amplitude | `ee` | `ce` | copy |
| `63` | subcarrier 0 | `1f` | `cb` | copy |
| `64` | subcarrier 1 | `7c` | `8a` | copy |
| `65` | subcarrier 2 | `f0` | `09` | copy |
| `66` | subcarrier 3 | `21` | `2a` | copy |
| `67` | cc odd field first | `00` | `00` | copy |
| `68` | cc odd field second | `00` | `00` | copy |
| `69` | cc even field first | `00` | `00` | copy |
| `6a` | cc even field second | `00` | `00` | copy |
| `6b` | encod ctrl/ cc line | `11` | `15` | copy |
| `6c` | recv port control | `6c` | `6c` | copy |
| `6d` | rcm/ cc mode | `00` | `00` | copy |
| `6e` | h trigger 0 | `9a` | `ae` | copy |
| `6f` | h trigger 1 | `60` | `60` | copy |
| `70` | fsc res mode/ v trigger | `c2` | `82` | copy |
| `71` | begin mp request | `00` | `00` | copy |
| `72` | end mp request | `80` | `80` | copy |
| `73` | msbs mp request | `00` | `00` | copy |
| `77` | begin rcv2 out | `00` | `00` | copy |
| `78` | end rcv2 out | `00` | `00` | copy |
| `79` | msbs rcv2 out | `00` | `00` | copy |
| `7a` | field length | `0c` | `70` | copy |
| `7b` | first active line | `11` | `06` | copy |
| `7c` | last active line | `03` | `35` | copy |
| `7d` | msbs field control | `20` | `20` | copy |

The [O2 PROM](../../software/firmware/ip32/prom-firmware-video-i2c.md) also writes this chip, from its own table.

The data sheet's register map (pages 11 and 12) lists `0x00` to `0x39`, `0x60` and `0x74` to `0x76` as null and says reserved bits must be written 0; it lists nothing at `0x3b` to `0x41` or above `0x7d`. The overlay entries and the four subcarrier bytes IRIX loads equal the data sheet's 100/75 colour-bar row and its NTSC (`0x21f07c1f`) and PAL (`0x2a098acb`) frequency examples (pages 14 and 17) (**established**).

### Fields the drivers change

Bit positions from the specification, pages 13 and 16 to 21 (**established**).

| Register | Fields | What the loaded values mean |
|---|---|---|
| `3a` | 7 colour bars from the overlay table; 4 CCIR 656 on the video port; 3:0 input data is straight binary (not two's complement), for video-port Y, video-port Cb/Cr, MPEG-port Y, MPEG-port Cb/Cr | `1f` encodes the input, `80` colour bars |
| `5b` to `5e` | U and V gain are nine bits, bit 8 in bit 7 of `5d` and `5e`; `5d` 5:0 black level, `5e` 5:0 blanking level | black and blanking levels are the data sheet's recommended values |
| `5f` | 7:6 cross-colour reduction filter, 5:0 blanking level during vertical blanking (bit positions **inferred**) | no reduction |
| `62` | 7 decoder on the real-time control input (1 = SAA7111); 6:0 burst amplitude | SAA7111 |
| `61` | 6 DACs down; 5 PAL switch inverted; 4 7.5 IRE set-up; 3 subcarrier from a decoder's real-time control; 2 standard chroma bandwidth; 1 PAL; 0 858 clocks per line (else 864) | bit 3 is the analog genlock bit |
| `6b` | 7:6 input port select; 5 `CREF` polarity; 4:0 closed-caption line | both timings select the MPEG port only; caption line 21 (NTSC) or 22 (PAL) |
| `6c` | 7:6 `RCV1` signal; 5 horizontal sync from `RCV2`; 4 `RCV1` output; 3 `RCV1` active low; 2 composite blanking on `RCV2`; 1 `RCV2` output; 0 `RCV2` active low | both raster pins are inputs, with horizontal sync from `RCV2` |
| `6d` | 3:2 `RCM1` signal; 1:0 closed-caption enable for even (bit 1) and odd (bit 0) fields | the "`0x6d` pulse" enables odd-field captioning and then turns it off |
| `70` | 7:6 subcarrier phase reset (`00` none or from the decoder, `01` every 2 lines, `10` every 8 fields, `11` every 4 fields); 5 standard vertical blanking; 4:0 vertical trigger | NTSC resets every 4 fields, PAL every 8 |
| `6e`, `6f` | horizontal trigger, eleven bits: `6e` is bits 7:0; `6f` bits 7, 6 and 5 are bits 8, 9 and 10 | |
| `71` to `73`, `77` to `79` | eleven-bit start and end of the MPEG-port request (`RCM2`) and of the `RCV2` output pulse, upper bits in `73` and `79` | |
| `7a` | 1:0 interlace or non-interlaced field length | interlaced; IRIX also sets reserved bits |
| `7b` to `7d` | first and last active line, ninth bits at `7d` bit 4 (first) and bit 5 (last) | lines 21 to 262 (NTSC), 7 to 309 (PAL) |

## Accesses after start-up

| Write | When | Address |
|---|---|---|
| `0x3a` = `0x1f` (image) or `0x80` (colour bars), then the `0x6d` pulse. A black output writes nothing | output selection, when it changes | `0x4bcc` |
| `0x61` bit 3 set and `0x70` bits 7:6 cleared (analog genlock); otherwise `0x61` bit 3 cleared and `0x70` bits 7:6 from the table; then the `0x6d` pulse | genlock selection, when it changes | `0x4cb0` |
| `0x6d` with bit 0 set, then with bits 1:0 clear (the "`0x6d` pulse") | start-up, output, genlock and timing changes | `0x48ec` |
| whole table again for the new timing, then the `0x6d` pulse | output timing change | `0x4e40` |

Individual fields are also reachable through the driver's [control interface](../../platforms/ip32/media-modules.md#user-controls).

## Output and wiring

The chip drives composite (`CVBS`), `Y` and chroma outputs (pages 5 and 6, **established**). On the O2 module these feed the composite and S-Video output jacks of the [Analog Video Option](../../platforms/ip32/media-modules.md#product-configurations) (**inferred**: the option has both, and no other part on it can drive them). Pixels arrive on the MPEG port, which `0x6b` selects (**established** as the setting); that MACE's video output drives that port is **inferred** from [MACE's signal roles](../../platforms/ip32/media-modules.md#mace-video-signal-roles). The colour-bar generator reads the eight overlay entries in order along each active line; entries are CCIR 601 Y, Cb, Cr in two's complement (pages 13 and 14, **established**).

## Unknown

- Power-on values of registers that reset leaves alone. The registers cannot be read back, so only the analog output could show them. A later data sheet or a measurement on a module would settle them.
- What the chip does with a write to a subaddress the register map does not list. IRIX writes none. A measurement on a module would settle it.
- Whether system reset drives the module's `RES` pin, and the exact nets to the jacks and to MACE. A module schematic would settle both.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers IRIX loads](#registers-irix-loads) |
| reset values | [Reset, formats and timing](#reset-formats-and-timing); Unknown: the power-on value of the registers a reset leaves alone, and status bits 4 to 0; would be settled by a later data sheet or a measurement |
| bring-up sequence | [Start-up order](../../platforms/ip32/media-modules.md#start-up-order) |
| interrupts | Not applicable: the pin list has no interrupt output |
| DMA and descriptor formats | Not applicable: the chip is not a bus master |
| byte order | [Bus behaviour](#bus-behaviour): registers are single bytes and the subaddress auto-increments |
| error behaviour | [Bus behaviour](#bus-behaviour) (subaddressed read); Unknown: a write to an unlisted subaddress; would be settled by a measurement on a module |
| timing and ordering | [Reset, formats and timing](#reset-formats-and-timing) and [Accesses after start-up](#accesses-after-start-up) |
| revision differences | [Reset, formats and timing](#reset-formats-and-timing) (`VER`) and the [detection table](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them) |
| software expectations | [Registers IRIX loads](#registers-irix-loads) and [Bus behaviour](#bus-behaviour) |
| pixel formats and arithmetic | [Reset, formats and timing](#reset-formats-and-timing) and [Output and wiring](#output-and-wiring) |
| algorithms | Not applicable: the encoding and filtering act on the analog output only, which no software reads back |
| errata and driver workarounds | Unknown: no erratum sheet is held and no driver workaround is named; would be settled by a Philips errata sheet |
| board wiring | [Output and wiring](#output-and-wiring) and [module chips](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them); Unknown: the `RES` source and exact nets; would be settled by a module schematic |

Checklist: complete

## Cold read

Last read at 3af22b8839d9 on 2026-12-28, against this page and the O2 A/V chip model in QEMU `sgi-origami` `0530deaf1b40`: 6 gaps fixed (the subaddressed read, the status counter, the remaining register fields, the unlisted subaddresses, the input port and output jacks, the colour-bar data format), no software item open, 3 hardware-only, 4 model approximations.

Hardware-only:

- Power-on register values and status bits 4 to 0 after reset.
- A write to an unlisted subaddress.
- The source of `RES` and the module's nets.

Model approximations:

- The status byte is always `0x80`: the field counter and the two caption bits never move.
- Every register resets to 0, where the data sheet gives `0x1f` for `0x3a` and `0x06` for `0x61`. A guest cannot read either.
- Writes below `0x7e` are stored, unlisted ones included; higher ones are logged and dropped. All are acknowledged.
- Nothing is encoded, so colour bars, captions and genlock have no visible effect.
