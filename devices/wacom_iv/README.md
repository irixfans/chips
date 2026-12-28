# Wacom IV serial protocol: commands, packet and factory settings (UD-series tablets)

Also known as: Wacom UD-series (UD-0608-R, UD-1212-R, UD-1218-R, UD-1825-R), UltraPad, ArtZ II, UD-xxxx-II (the ROM 1.4 and later names),
Digitizer II (the Linux driver's name for a `UD` answer), the WACOM IV command set, "protocol 4" (Linux), the IRIX `wacom` input device
and Discreet's `dlwacom` tablet.

Mode: **spec-backed**. Sources: the Wacom software interface manual for the UD, KT and SD tablet series (WTC-1002; page numbers below are its
printed pages), the public Linux driver `drivers/input/tablet/wacom_serial4.c` at mainline commit `bf4afc53b77a`, the IRIX 6.5.30 tablet
STREAMS module (`usr/cpu/sysgen/IP27boot/wacom.o`, sha256 `e7a46650d1eb`) and the Discreet tablet driver object `dlwacom` 3.03 for IRIX 6.5 on
IP27 (sha256 `c63d02f8cf34`). Module addresses are offsets into `.text`. A UD-series tablet is a serial digitiser that reports pen or cursor
position, a switch number and (stylus) pressure. The USB PenPartner is a different device, on [its own page](../wacom_penpartner/README.md). No
capture from a real tablet is held, so what neither the manual nor a shipped driver settles is **unknown**; where the manual's own pages disagree,
both are given.

## Line and identity

- **Factory line: 9600 baud, 8 data bits, no parity, 1 stop bit, no handshaking.** Established (WTC-1002 p. 50).
- **The Setting body carries the line.** Bits 2 to 3 are the baud rate (2400, 4800, 9600, 19200), bits 4 to 5 parity, bit 6 data length and
  bit 7 stop bits (p. 47). A Setting sent with `~*` takes effect at once, and the host must then set its own port to match (p. 43).
  Established. What a tablet does while the host side differs is **unknown**; the manual only requires the match.
- **Model query `~#<cr>`** answers `~#Tablet_Model ROM_Version<cr>`; the manual's UD-1212-R example reads `~#UD1212-R00 V1.1-0` (p. 20).
  Established for the form; the example's ROM level is 1.1, so it is not the string of later ROMs. Available on UD and SD series.
- **A tablet answers `~#` without waiting for the carriage return. Inferred.** The IRIX module sends the two characters alone (`0x972c`,
  length 2) and so does Linux (`REQUEST_MODEL_AND_ROM_VERSION`); `dlwacom` sends `~#<cr>` (`dl_get_device_type` `0x3268`). The IRIX module
  gives up after 500 ms and resets the tablet, so one that waited for the return would never be found by it.
- **Coordinate query `~C<cr>`** answers `~Cxxxxx,yyyyy<cr>`: the highest value the tablet will ever send, at 0.02 mm per count; the
  UD-1212-R example is `~C15240,15240` (p. 21). Established. UD series only.
- **Setting query `~R`** answers `~Rdddddddd,ddd,dd,dddd,dddd<cr>` (body, increment, interval, x and y resolution); `~R1` and `~R2` read
  the Settings stored behind menu-strip buttons M1 and M2, and the manual's example returns `E202A000,010,02,1000,1000`, not the factory
  Setting (p. 24). The reply starts with the query, so M1 answers `~R1...` (p. 42). Established.

## Commands

A command ends in a carriage return (pp. 6, 13, 21), except the single-character global resets `#`, `$` and `@`. Established.

| Command | Effect | Page |
|---|---|---|
| `RE` | reset to the factory defaults of the current command set; takes about 10 ms, flushes the command buffer, so a byte sent in that time is lost | 13 |
| `#`, `$` | global reset to the WACOM IV or the WACOM II-S command set's factory defaults, same 10 ms loss window; `#` is not on the SD series | 19 |
| `SP`, `ST` | stop and start transmitting; `SP` lets the current coordinate finish, then nothing is sent until `ST` or an `RQ`. In multi mode `SP0`, `SP1`, `ST0` and `ST1` pick the cursor (0) or stylus (1) | 14, 15 |
| `RQ1`, `@` | send one coordinate pair whatever the mode and switch state, and enter remote request mode; `ST` cancels it | 13 |
| `SUd1d2` | suppressed mode: send only on a switch change in either direction or when the increment is exceeded; the pair sent is the last one that met the increment | 16 |
| `SR` | stream: send continuously while the pointer is in range; only with increment 0 | 15 |
| `SW` | switch stream: send continuously while the switch number is non-zero | 16 |
| `PO` | point: one coordinate when a switch goes from off to on | 12 |
| `ITd1d2` | transmit once per interval in 5 ms units; 0 is the maximum the line allows (about 136 packets per second at 9600 baud: 9600 / 70 bits) | 10 |
| `NRd1d2d3d4` | logical x and y resolution in lines per inch; physical resolution unchanged; maximum 1270 below ROM 1.2, 2540 from 1.2 | 11 |
| `OCd` | origin: 1 upper left, 0 lower left | 11 |
| `ALd` | out of proximity: 0 send nothing (default), 1 send continuously, 2 send 3 pairs after the pointer leaves (WACOM IV only); no effect while increment or suppressed mode is on | 6 |
| `ASd`, `DEd`, `PHd`, `ICd`, `SCx,y` | II-S only: ASCII or binary, relative mode, pressure mode, mm or inch units, scale. `AS`, `DE`, `PH`, `IC`, `SC` were removed from WACOM IV | 5, 7, 9, 12 |
| `FMd` | tilt mode, ROM 1.4 and later, not the ArtPad; turns multi mode off | 8, 39 |
| `HCd` | cursor reading height: 0 high (8 mm or more), 1 low (about 2 mm); not for the 16-button cursor | 8 |
| `INd1d2d3` | increment mode: send only when x or y differs from the last pair sent by at least this much (0 to 999), and when the buttons go from zero to non-zero. Default 0 on UD, 2 on UD-II | 9 |
| `MUd` | multi mode, a stylus and a cursor at once with alternating packets; not ArtPad or UD-0608-R; turns tilt off | 10, 39 |
| `TE` | self test; answers a model and ROM line with a date, then `I AM FINE.` | 17 |
| XOFF (`0x13`), XON (`0x11`) | the same as `SP` and `ST` | 17 |
| `~Md` | menu strip: enable or disable button groups; `~M5` also makes the pressure buttons send as macro buttons | 22, 23 |
| `&&`, `%%` | global resets to the MM 1201 and Bit Pad command sets; no software read here sends them | 19, 20 |
| `~*` | rewrite the current Setting (UD only): `~*` and 8 hex digits, or those followed by `,iii,tt,xxxx,yyyy` (increment, interval, x and y resolution). The extension is optional | 21, 43, 46 |
| `~W1`, `~W2` | store a Setting, written as for `~*`, in the tablet's permanent memory M1 or M2 (UD only) | 24 |

Established for each row. `SUd1d2` and `ITd1d2` take two digits. The unit of the `SU` and `IN` increments is not stated; `IN` compares it with the
coordinates, so it is **inferred** to be counts at the logical resolution. `SU` sends when the increment is "exceeded" (p. 16), `IN` when the
change is "at least" it (p. 9).

The manual shows no reply for `RE`, `~*`, `SP` or the mode commands. That there is none is **inferred**: the IRIX module
sends them in a row with 100 ms gaps and waits for no answer (`0x2be4`). Nothing held says what a tablet does with an unknown command or a junk
line; a capture would settle it.

## Factory (power-up) settings

The manual's Appendix C lists them per tablet family. For the UD-Tablets (C.2, the family the UD-1212-R belongs to): suppressed mode
with increment 0, binary absolute output at the maximum transfer rate, 1270 lpi, upper-left origin, multi-device mode off, pressure
firm; `~R` after `#` answers `E203C000,000,02,1270,1270` (p. 50). The UD-II family (C.1) differs: suppressed with increment 2 and
`E202C100,000,02,1270,1270` after `#` (p. 49). The ArtPad (C.3) answers `E2018000,000,02,1270,1270` on power up and
`E203C000,000,00,1270,1270` after `#` (p. 51). Established as the appendix's factory defaults. Output format and coordinate system are marked "cannot be modified" under WACOM IV
(p. 50, footnote 11). That the UD power-up state equals these values is **inferred**: the appendix is headed "Factory (Power Up) default
settings", and footnote 8 (p. 49) says defaults after a global command "may vary slightly from the power up defaults" and that such a case is
remarked on its page. The ArtPad page carries that remark; the UD page does not.

**A UD tablet transmits from power up and after `RE` without `ST`. Inferred.** The default mode is suppressed, which sends on switch and
position changes (p. 16), and `SP` is the only command the manual says stops it. `dlwacom` sends `RE` and never sends `ST` to a UD tablet on
its set-up path (`dl_set_ud_specific_stuff` `0x3a58`), so the shipping product relies on it. No sentence of the manual says it outright.

The Setting body's bit table (p. 47, bit 0 is the most significant): bits 0 to 1 command set (11 WACOM IV, 10 WACOM II-S, 01 MM 1201,
00 Bit Pad), 10 to 11 transfer mode, 12 output format (1 ASCII), 13 coordinates (1 relative), 14 to 15 transfer rate, 16 to 17
resolution (1270, 1000, 508 or 500 lpi only), 18 origin, 20 to 21 terminator (00 carriage return, 01 line feed, 10 and 11 both), 23
Plug and Play, 24 pressure, 26 multi-device mode, 27 tilt, 31 remote mode. Bits 2 to 3 are 11 19200, 10 9600, 01 4800, 00 2400; bits 4 to 5 are
11 even, 10 odd, else none; bits 8 to 9 pick CTS and DSR checking (00 none); bit 12 is ASCII, bits 14 to 15 are maximum, 100, 67 or 50 points
per second (p. 47). Established. The manual contradicts itself on the terminator: the
UD factory listing says carriage return plus line feed (p. 50), but bits 20 to 21 of `E203C000` (and of `E202C000`) are 00, which
the table reads as carriage return only. Which a UD tablet appends to its replies is **unknown** until a reply at factory settings is captured
(each query page ends its reply with `<cr>`). Bit 23 of `E203C000` is 0, so Plug and Play reads off although p. 50 lists it on for ROM 1.3 and later.
Which is right is **unknown**; a `~R` captured from such a tablet would settle it. The II-S default `A21BC800` does read carriage return plus line feed, as p. 52 lists.

## Binary packet, ROM 1.2 and later

Seven bytes (pp. 26, 30 to 32). Established. Bit 7 is set in byte 1 and clear in bytes 2 to 7.

| Byte | Bits 6 to 0 |
|---|---|
| 1 | proximity, pointer (1 stylus, 0 cursor), button flag, X15, X14 |
| 2 | X13 to X7 |
| 3 | X6 to X0 |
| 4 | B3 to B0 (switch number), P0, Y15, Y14 |
| 5 | Y13 to Y7 |
| 6 | Y6 to Y0 |
| 7 | Sp (sign), P6 to P1 |

Multi-byte fields are sent most significant bits first, seven to a byte. Pressure is an 8-bit two's complement value (-128 to 127) with its low bit P0 in byte 4 bit 2; the no-pressure value is about -120.
Before ROM 1.2 there is no P0 and byte 7 holds P5 to P0 (p. 26). The button flag is set when the switch number is non-zero; switch
numbers 0 to 16 are tabulated (p. 32), with 16 sent as B3 to B0 zero and the flag set.

**Switch numbers for a stylus.** Before ROM 1.3 (and unchanged after for the first three): 0 none, 1 tip, 2 side switch, 3 tip and side switch
(p. 34, p. 31). From ROM 1.3 the eraser in proximity, or the second side switch, reads 4, and pressing while so reads 5 (p. 39). The tablet cannot
tell an eraser from the second switch; the manual's rule is that a 4 as the first state on entering proximity means an eraser (p. 39).
Established. Which number each cursor button gives is **unknown**; the cursor's manual would settle it.

**Proximity.** Byte 1 bit 6 is clear when the pointer is gone. The manual says nothing is sent out of proximity unless `AL` asks (p. 6). Linux
and the IRIX module both use a packet with bit 6 clear to release the tool. Whether a tablet at its defaults sends one such packet as the pointer
leaves is **unknown**; a capture of a pen being lifted away would settle it.

## Other packet formats

**Function (macro) buttons** (p. 35). A packet with proximity 0 and button flag 1 carries a menu-strip button, not coordinates: byte 1 is `0x88`
(cursor) or `0xa8` (stylus), byte 4 bits 6 to 3 the pointer button that pressed it (ROM 1.0 of the UD-1212-R leaves it 0) and byte 7 bits 5 to 0
the function button. Every other bit is 0. Tilt mode pads it to 9 bytes. Established; the IRIX module tests for exactly `0x88` and `0xa8`
(`0x3a40`). The button numbers run 1 to the model's maximum (p. 23, ROM 1.3 and later: UD-0608-R 16, UD-1212-R 20, UD-1218-R 32, UD-1825-R 44,
with `P1` and `P2` two more, sent only after `~M5`; earlier ROMs, p. 22: 12, 24 and 36 for the three larger sizes). Established.

**Multi mode** (p. 35): the layout is unchanged; packets alternate between stylus (pointer bit 1) and cursor (0) while both are in proximity. Established.

**Tilt** (p. 33): ROM 1.4 and later, after `FM1`, adds bytes 8 and 9, each a seven-bit two's complement tilt (-64 to 63) for x then y. Established.

**WACOM II-S binary** (p. 36): byte 1 is sync, proximity, pointer, pressure flag, the x sign `Sx`, X15 and X14; bytes 2 and 3 as above; byte 4 is `Sy` (bit 2), Y15, Y14;
bytes 5 and 6 as above; byte 7 is a button number with a button flag, or in pressure mode `Sp` and P5 to P0 (-32 to 32). **ASCII** (p. 37) is
`device,XXXXX,YYYYY,BB<cr><lf>` with `*` cursor, `#` stylus, `!` stylus in pressure mode (pressure replaces the switch field); relative mode signs
negative values with `-`. Established. The II-S default is point mode, ASCII (p. 52): one coordinate per off-to-on switch change (p. 12).
MM 1201 and Bit Pad formats are not transcribed (pp. 53 to 55); no software read here uses them.

## Byte order

Binary packets are most significant field first, in seven-bit groups under the sync bit, so X is byte 1 bits 1 to 0, then byte 2, then byte 3
(p. 30). Replies are ASCII decimal and hexadecimal text, first digit first (p. 42). Established.

## Bring-up sequence

The manual gives no required order: a driver may send any command at any time (UD global commands work in every command set, p. 18). What the
shipped drivers do, **established** as their behaviour:

- **IRIX module.** `wacInitHW` (`0x9224`) sets the port to 19200 and sends `$`, in case a previous session left the tablet there, then sets
  9600, sends `SP`, then bare `~#`, and waits 500 ms. With no answer it sends `$`, `SP`, `TE`, then fails ("No tablet???", `wacGetModel`
  `0x95d8`). A `UD` or `KT` answer gets `#`, `SP`, `~C` (`0x9ed8`); any other prefix but `SD` is rejected (`0x9a84`). After the `~C` reply:
  `SP`, then the configured init string, by default `~*F203C000`, which is factory settings at 19200; the module then moves its own port to
  19200 (`0x3120`, `0x32bc`) and sends `SP`, `AS1`, `PH1`, `DE0`, `HC0`, `SP`, `SP`, `~M1`, `~M5`, `NR2540` (1270 below ROM 1.2), `SU5` and `ST`
  (`0x2be4`). Commands are 100 ms apart. `AS`, `DE` and `PH` are II-S commands, so a UD tablet in WACOM IV gets commands it does not list.
- **dlwacom.** At 9600 it sends `~*E202C000`, `RE` (`dl_init_device` `0x2c6c`), then `~C`, `~#`, and for a UD tablet `OC1`, `IT2`, `SU1`,
  `NR1270` (plus `FM1` on later ROMs) and no `ST`. It sends `ST` only for its `DLStart` control and for GD tablets (`dl_other_control` `0xb40`,
  `dl_set_gd_specific_stuff` `0x3f18`).
- **Linux.** See [below](#linux-wacom_serial4).
- **Plug and Play** (p. 40, 41): ROM 1.3 and later (ArtPad 1.2) answer a PnP probe. A UD-1212-R sends `\96,N,8,1` (baud, parity, data and stop
  bits) and then `(` , revision `0x01 0x24`, `WAC`, `1212`, `\\\WAC0000\WACOM UD<cr><lf>UD-1212-R,V1.4-0<cr><lf>`, a two-character checksum and
  `)`. Established as the response. The probe is the host's, from Microsoft's external COM device specification as NetBSD's `moused` implements it
  (`usr.sbin/moused/moused.c`, `pnpwakeup1` and `pnpgets`, commit `07004b2a9dac`): DTR on and RTS off, then 1200 baud 7 bits, both lines off,
  DTR on, then RTS on, with 240 ms steps, and the ID is read back. That a tablet answers this, at 1200 baud 7N1, is **inferred**.

## Error behaviour

- Bytes arriving within about 10 ms of `RE`, `#`, `$`, `&&` or `%%` are lost; the reset flushes the command buffer (pp. 13, 19). Established.
- Out-of-range values: `NR` is limited to 1270 before ROM 1.2 and 2540 from 1.2 (p. 11). What a tablet does above the limit, or with a
  malformed command or Setting, is **unknown**.
- A host at the wrong speed or framing: **unknown** (the manual only requires the match, p. 43).
- A line feed as terminator, or junk before a command on the same line: **unknown**.
- What the body's resolution bits (16 to 17, which only encode 1270, 1000, 508 and 500) show in `~R` after `NR2540`: **unknown**; the extension
  carries the value (p. 42).
- What byte 7 and P0 carry for a cursor, which has no pressure: **unknown**.
- Only four characters appended to `TE` are returned on WACOM IV and II-S (p. 5). Established.

A capture from a tablet would settle the unknown items.

## Timing and ordering

- Reset takes about 10 ms (pp. 13, 19). `~*` takes effect at once (p. 43).
- At the maximum rate one 7-byte packet takes 70 bit times, 136 points per second at 9600; tilt's 9 bytes give 105 (p. 10). `IT` sets the interval
  in 5 ms units, 0 meaning the line's maximum. Established.
- The `~R` value `tt` is reported as `02` at factory settings although Appendix C lists the maximum transfer rate; the rate comes from body bits
  14 to 15, so what `tt` does at 02 with maximum rate is **unknown**; timing packets on a real line after power up would settle it.
- `SP` finishes the current coordinate before stopping (p. 14). `RQ1` and `@` answer at once whatever the mode (p. 13).
- The IRIX module waits 100 ms after each command and 500 ms for `~#` (`0x95d8`, `0x2be4`). `dlwacom` starts collecting replies some ticks after
  `RE` (`0x2c6c`). These are host choices, not tablet limits.

## Revision differences

| ROM | Change | Page |
|---|---|---|
| 1.0, 1.1 | 120 pressure levels (-60 to 60, no P0), multi mode, `NR` up to 1270, `%%` resets to Bit Pad One | 18, 25, 38 |
| 1.2 | 256 levels (P0), `NR` up to 2540; ArtPad gets Plug and Play | 25, 38, 40 |
| 1.3 | eraser and two-side-switch pen (switch 4 and 5), Plug and Play on all, new menu strip; ArtPad II is ROM 1.3 | 22, 25, 39 |
| 1.4 | tilt (9-byte packets); sold as UltraPad, ArtZ II or UD-xxxx-II | 5, 25 |

Established. UD-0608-R has no menu strip before ROM 1.3 and no multi mode; `#` is not on the SD series (pp. 10, 19, 22).

## Decoding pressure and position

`~C` gives the largest coordinate at 0.02 mm per count (p. 21), and 0.02 mm is 1270 lines per inch. A packet at `NRn` is read in counts at `n`
lines per inch: **inferred**, since `NR` changes logical resolution only (p. 11). The manual also calls the `~C` value the most that will ever be
sent, which conflicts above 1270; a capture at `NR2540` would settle it. The IRIX module asks 2540 and passes packet coordinates through unscaled
(`0x1084`).

Both Linux and the IRIX module decode pressure as `((byte7 & 0x7f) << 1 | P0)`, offset by 128, so -120 reads 8 and +120 reads 248 of 255
(IRIX `0x4084`; Linux `extra_z_bits` 1). Established. The IRIX module ignores the tip switch bit: it sets the button itself when that value
reaches 30 (ROM 1.2 and later; 17 for 120 levels), and takes a switch number with B2 set on the first packet in proximity as the eraser, when
its eraser handling is on (`0x41e0`, `0x4488`, `0x40e0`). It turns that on when the fourth character of the model answer is `1` or above, as in
`UD-1212` (`0xa444`, `wacSetPointerType` `0x67d8`); an ioctl can also set it. A tablet that signals a tip press with no pressure does not click
there.

## Software expectations

- **IRIX module:** see [bring-up](#bring-up-sequence) and [decoding](#decoding-pressure-and-position). Its model check needs a `UD`, `KT` or `SD`
  prefix and it reads the ROM level after `V`.
- **dlwacom:** needs packets without `ST`. It offers margin controls (`DLMargin`, `DLMarginLeft` and so on) that
  inset its own mapping of the tablet's range; this is host behaviour, not the tablet's.
- **Linux:** below.

## Errata and driver workarounds

- ROM 1.0 UD-1212-R sends no pointer button number with a function button (p. 35).
- The IRIX module and Linux send `~#` with no carriage return. The Linux driver's comment records that `\r$\r` makes a Digitizer II send ASCII and `\r#` undoes it.
- Linux treats ROM 1.2 as having no P0 bit (marked untested in the source), while the manual gives P0 from ROM 1.2.

No Wacom errata sheet is held.

## Board wiring

The tablet is an external serial device. Its factory line uses no handshaking (p. 50), so transmit, receive and ground are enough (**inferred**);
`CTS`/`DSR` checking can be switched on in the Setting. The tablet cable's pinout, power source and the signals it drives are **unknown**; the
UD-series user manual or a cable schematic would settle them. Which host port it uses is a host configuration choice, not fixed by the tablet.

## Linux `wacom_serial4`

What the Linux driver does, read in the source and not run on a tablet (**established** for what the driver does; nothing is established about a real tablet from it). It recognises UD-series by the `UD` characters of the `~#` answer and takes the ROM
version from the text after the last `V`. After `~#` it sends `~R` only if it has no resolution, and `~C` only if it has no maximum
coordinates; the `~C` answer is its x and y range. It then sends one setup string and never changes the line. For the default (UD)
model the string is `MU1`, `OC1`, `~M0`, `~M1`, `IT0`, `IN0`, `SR`, `ZF1`, `ST`, each ending in a carriage return. It parses seven-byte
packets by finding a first byte with bit 7 set, reads the x and y values as the manual's packet, and takes the button nibble as
`(byte4 & 0x78) >> 3`. The driver's comment says `\r$\r` makes a Digitizer II send ASCII and `\r#` undoes it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: a serial device with no host-visible registers; its state is the [Setting string](#factory-power-up-settings) and the [commands](#commands) |
| reset values | [Factory (power-up) settings](#factory-power-up-settings) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the tablet only sends serial data; interrupts belong to the host's UART |
| DMA and descriptor formats | Not applicable: no bus master; the [packet](#binary-packet-rom-12-and-later) and [other formats](#other-packet-formats) are byte streams |
| byte order | [Byte order](#byte-order) |
| error behaviour | Unknown: replies to bad or mismatched input ([Error behaviour](#error-behaviour)); would be settled by a capture from a UD tablet |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: positions and pressure, no pixels |
| algorithms | [Decoding pressure and position](#decoding-pressure-and-position) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Unknown: the cable pinout and power ([Board wiring](#board-wiring)); would be settled by the UD-series user manual or a cable schematic |

Checklist: complete

## Cold read

Last read at d7210cac04da on 2026-12-28: 8 gaps fixed, 11 hardware-only, 11 model approximations listed below.

Hardware-only gaps, each needing a UD tablet, its user manual or a capture: behaviour with a mismatched line; the terminator appended at
factory settings; whether Plug and Play is on at factory; unknown commands, junk and line feeds; values over limits and malformed Settings;
the packet sent as the pointer leaves proximity; the body's resolution bits after `NR2540`; the `tt` field against the transfer rate;
coordinates at `NR2540`; cursor button numbers and cursor byte 7; the cable.

- The model string is `~#UD-1212-R00 V1.3-5`; the manual's example is `~#UD1212-R00 V1.1-0`.
- Every reply ends in a carriage return; a line feed is also accepted, and junk on a line swallows the command that follows it.
- `RE` sends no reply and discards only the rest of the same write instead of a 10 ms window; `#` and `$` have no loss window.
- `~*` drops the rest of its write, takes the extension only with all four fields, ignores out-of-range resolutions, and obeys only the
  line and command-set bits of the body (not transfer mode, rate, terminator or origin).
- `~R1` and `~R2` return the power-up Setting; `~W` is ignored.
- `SR`, `SW`, `PO`, `IN`, `AL`, `MU`, `FM`, `HC`, `OC`, `TE`, `~M`, `XON`, `XOFF`, `&&`, `%%` and Plug and Play are ignored. An XOFF byte joins
  the next command line instead of stopping transmission.
- After `$` the II-S command set is not implemented: queries answer, no coordinates are sent.
- The pointer never leaves proximity, so no packet with bit 6 clear is sent and drivers never release the tool.
- Suppressed mode sends the position at the time of sending, spaces packets by the line rate or `IT` and ignores the body's rate bits.
- Pressure is -120 or +120 with the left button only; middle and right give switch numbers 2 to 5 as the manual's stylus table.
- Console coordinates map onto the `~C` range scaled by resolution, with an optional inset margin that the tablet does not have.
