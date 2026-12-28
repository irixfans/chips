# SGI 1600SW flat-panel adapter board (O2)

Also known as: 1600SW, SGI 1600SW flat panel adapter, "1600SW Flat Panel adapter board" (the `hinv` text), "O2/LVD FP ADAPTER" (board silkscreen), 7of9 / "7OF9" (internal name), DMI2 (the prefix of the kernel's routines for it), the O2 flat-panel option, `Flatpanel_1600SW` (the video format option name), panel type `0x84`. The deep behaviour (probe, timing records, what depends on the result) is on [the 1600SW page of the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md); this page keeps the adapter's own summary. The MultiLink adapter is a different product, an external box that drives the same panel from DVI or VGA ([crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#names)).

The 1600SW adapter is the O2's optional flat-panel board, reached through the flat-panel I2C bus of the GBE graphics chip; this page covers what software does with it and what is still open about its parts.

Labels as in [AGENTS.md](../../AGENTS.md). Nothing here was read from a running machine. "IRIX source" means the 6.5.7 stand-alone O2 graphics code. The full identification walk and the panel timing tables are on the crime page and are not repeated.

## What is established elsewhere

- The bus: GBE register `I2CFP` (offset `0x10`) carries the flat-panel bus, bit 0 the data line and bit 1 the clock line, both open drain ([GBE page](../gbe/README.md); the polarity the PROM uses and a conflict with the specification's reset state are on [the O2 PROM video i2c page](../../software/firmware/ip32/prom-firmware-video-i2c.md)).
- Detection by the O2 PROM 4.18: one byte read from a port at I2C address `0x70` (address byte `0x71`); the top three bits are the panel id, 2 or 3 a Mitsubishi Corona panel, 4 the "ichiban" panel, 5 the "7of9" panel (established, same page). The X server calls id 4 the Presenter 1280 adapter and ids 2 and 3 the Presenter 1024 adapter, loading only `Presenter_1280` or `Presenter_1024` video formats for them (established, [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#what-else-depends-on-it)). A second one-byte read at address byte `0x7f` reports whether a device at `0x7e` answers.
- The name: 7OF9 is the codename of the 1600SW flat panel and its O2 adapter board in shipped IRIX and IDE binaries ([codename list](../../references/sgi-codenames.md)). The product name in the inventory text is "1600SW Flat Panel adapter board" (`hinv` text, with the inventory types `INV_7of9_BOARD` and `INV_7of9_PANEL` in the shipped `sys/invent.h`; established, strings of `hinv`, `ide.IP32`, `crime.a` and `crm.so` per [the crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md)). This repository holds no binaries; the strings are read on the crime repository page.
- The PROM's panel-control code writes the port at `0x70` and a chip at `0x82`; the second belongs to the Presenter adapters ([register map](#register-map)).

## The backlight part

The part at `0x50` is an Xicor X9221 dual digital potentiometer: the IRIX source names it, defines its instruction codes and says it is inside 7of9 (**established**). One potentiometer sets the warm tube and the other the cool tube (instruction bit 2 selects: 0 warm, 4 cool; established, IRIX source). The X9221A datasheet (FN8163 revision 2.00) gives the wire format:

- The slave byte is `0101` followed by the four address inputs, with no read/write bit (Figure 1, p. 3). `0x50` is all inputs low, so a part wired that way does not answer `0x51`.
- The instruction byte is a four-bit instruction, a zero, the potentiometer select and two register bits (Figure 2, p. 4; Table 1, p. 6).
- A read (`0x90` wiper counter, `0xb0` data register) returns its byte in the same transaction, after the instruction byte is acknowledged, with no repeated start. A write sends the byte the same way. The byte is two zeros and six value bits (Figure 4, p. 5).
- The wiper counters are 6 bits and volatile; each loads data register 0 at power-up. The data registers are nonvolatile (p. 7).

IRIX's `flatpanel` program sets the two wipers with `0xa0` and `0xa4`, and the kernel inverts the value (63 minus the program's) in both directions ([crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#what-flatpanel-uses-ioctl-0x5213)). No shipped caller reads the part (established, same page). The PROM never addresses it, so under the PROM the panel runs at whatever data register 0 holds; the IRIX source says the same. What the factory stored there is **unknown**; a read of the register on a real panel would settle it.

## Register map

The adapter has no register file of its own. Software sees I2C devices on the GBE flat-panel bus (bus registers on [the GBE page](../gbe/README.md)). The emulator's manual page `1600sw-flat-panel-adapter.rst` rates what the model implements.

| 8-bit address | Part | What software does |
|---|---|---|
| `0x70` (read byte `0x71`) | one-byte port, part not named (the IRIX source calls it the master control unit register) | read the panel id, switch power and, from IRIX, write two other bits |
| `0x50` | X9221 potentiometer pair | [backlight](#the-backlight-part) |
| `0xa0` (read byte `0xa1`) | EEPROM, at least 256 bytes | EDID in the first 128, panel colour data in the second 128 |
| `0x30` (read byte `0x31`) | light sensor, part unknown | `flatpanel` calibration only; the user hangs the sensor over the screen, so it is not treated as part of the adapter here |

The port's bits for a panel of type `0x84` (established unless marked; [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#the-port-at-0x70-bit-by-bit)):

| Bits | Use |
|---|---|
| 7:5 | panel id, `101`. Software writes only ones here, or writes back what it read, so what writing a 0 does is never exercised |
| 3 | cleared and set by `flatpanel` around sensor use (`EnableSequel`, `DisableSequel`); what it switches is **unknown** |
| 2 | panel power, 1 on; reads back as written |
| 0 | cleared before an EEPROM write and set after, so a write protect (**inferred**) |
| 4, 1 | no 1600SW path changes them on purpose; wiring **unknown** |

EEPROM. `flatpanel` reads 128 bytes at offset 128, retries until they sum to 0 modulo 256, then expects byte 124 to be 1 or byte 125 `0x23`; bytes 0 to 101 hold 17 groups of three big-endian 16-bit words. The kernel reads the first 128 bytes and checks only that they sum to 0. Both are established on the crime page ([panel data](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#panel-data-in-the-eeprom), [EDID](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#edid-on-the-panel-bus-separate-optional)). The contents are **unknown**; a dump from a real panel would settle them.

The register chip at `0x82` that the PROM drives is not on this adapter's software path. It is the PCD8425 audio processor of the Presenter adapters, which share the `0x70` address with a PCD8574 port (established, IRIX source). The PROM's `0xf6` writes to registers 0 to 3 set volume and tone and `0xce` to register 8 sets its switches. The `0xe6 0xe4 0xe6 0xe7` pulses are those adapters' brightness steps. That a 1600SW does not acknowledge `0x82` is **inferred** from its absence from every 1600SW routine; a bus probe of a real adapter would settle it.

## Reset values

The port's power-up byte is **unknown**: nothing states it, and software only reads the id bits or rewrites what it read. A read before the first write on a real adapter would settle it. The X9221 wiper counters load data register 0 at power-up (datasheet p. 7); the stored value is unknown, as above.

## Bring-up sequence

Established (PROM 4.18 and IRIX 6.5.30, see the crime page and the PROM pages): idle the bus (a STOP and a read, then up to 26 more pairs until both lines read 0, 27 in all, the same in IRIX and the PROM: `crime_i2cFpProbe`, `crime.a(crime_i2c.o)` `.text` `0x14ec` to `0x1550`, and PROM 4.18 `0x8101040c` to `0x81010460`; the PROM page's 26 counts only the repeats), read the id byte at `0x71`, on id 5 treat the panel as a 1600SW, and switch it on by setting bit 2 at `0x70`. The PROM's display set-up does this for a 1600SW by read-modify-write. Its display-on entry point instead runs the Presenter start-up routine for any panel, which writes `0xe7` to the port (power bit set) and then addresses `0x82`; a 1600SW is not expected to answer, so the routine stops there ([PROM GBE page](../../software/firmware/ip32/prom-firmware-gbe.md), IRIX source). IRIX re-reads the port until bit 2 reads back set, then sends the backlight transfers `0x81`, `0x10`, waits 200 ms and sends `0x11`; the PROM never sends the backlight transfers. A dual-channel display option answering at `0x7e` hides the panel; it is a different board, so nothing on this adapter answers there.

## Interrupts

Not applicable: the adapter raises no interrupt. IRIX probes at attach and, while no 1600SW has been found, again on a 3000-tick timer. A panel found late is recorded, and switched on only if the current timing is 1280 by 1024 at no more than 60.5 Hz (1024 by 768 for the smaller Presenter adapter); the 1600SW timing is not loaded first (established, `crime_i2cFpHotProbe`, `crime.a(crime_i2c.o)` `.text` `0x178c` to `0x17e8`). What the panel shows with a CRT timing is **unknown**; plugging one into a running O2 would settle it.

## DMA and descriptor formats

Not applicable: the adapter is an I2C peripheral and a pass-through of the GBE pixel stream; it has no bus master. Pixel data come from GBE's video output (see [GBE](../gbe/README.md)).

## Byte order

Every transfer is a sequence of single bytes on a bit-serial bus, most significant bit first, so there is no byte order inside a byte (established, the bit-bang routines on [the O2 PROM video i2c page](../../software/firmware/ip32/prom-firmware-video-i2c.md#bus-and-registers-established)). A transfer to the backlight part is several bytes in a fixed order (slave byte, instruction byte, optional data byte, as in the X9221A datasheet and the section above), and that order is part of the part's protocol, not a byte-significance question. Multi-byte values do not occur on the adapter.

## Error behaviour

Established (crime page): a missing ACK on the address returns "no panel"; a bus that never idles records "no panel"; a failed backlight transfer makes the power-on routine return without a message. The X server ignores the result of every backlight call. Unknown: what the port does on a write of 0 to bits 7:5; a write and read-back on a real adapter would settle it. The PROM page lists the stale-stack read when no panel answers ([PROM GBE page](../../software/firmware/ip32/prom-firmware-gbe.md)).

## Timing and ordering

Established: after releasing SCL the software polls the clock line up to 61 times, 1 microsecond apart, then fails. IRIX repeats the acknowledge read after the ninth clock up to 101 times, 1 microsecond apart; the PROM's acknowledge wait reads up to 1001 times (PROM video i2c page, Common behaviour); the panel power-on waits 200 ms between backlight transfers. The X9221 does not acknowledge its address during a nonvolatile write (datasheet p. 4; typical 5 ms, at most 10 ms, p. 7), and IRIX sends `0x10` straight after the storing `0x81`. Whether that transfer gets through on real hardware is **unknown**; a bus trace would settle it. A failure is silent, so a model need not imitate the busy time.

## Revision differences

PROM 4.13 and 4.18 drive the panel; 4.8 has no 7of9 probe message ([crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#what-else-depends-on-it)). The one photographed card is assembly 030-1170, 1998. Whether there are other adapter revisions is **unknown**; board photographs or a parts list would settle it.

## Software expectations

- The kernel, PROM and X server need only the port's id, a latching power bit and, optionally, the potentiometer's acknowledge (established, [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#minimal-contract-for-a-model)). Ids 2 to 4 belong to the Presenter adapters, so a 1600SW answers only 5.
- The video formats `1600x1024_48p`, `_50p` and `_60p` carry the option `Flatpanel_1600SW`, and the X server lists them only for panel type `0x84`.
- `/usr/sbin/flatpanel` also needs the EEPROM's panel data, and its calibration the sensor, through ioctl `0x5213` ([crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#what-flatpanel-uses-ioctl-0x5213)).

## Pixel formats and arithmetic

Panel timing the guest programs: three formats, 1600 by 1024 active, 1900 by 1066 total at 97.2 or 101.3 MHz (48 and 50 Hz) and 1700 by 1066 at 108.7 MHz (60 Hz); the PROM uses the 50 Hz one. `FP_HDRV` `0x640` and `FP_VDRV` `0x1401` are written for a `0x84` panel. Table and registers: [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#timing-and-register-settings-for-the-panel). The panel link is 24-bit RGB (inferred from the two 24-bit LVDS transmitters visible in the Library photograph and from the owner's guide's 1600 by RGB by 1024 pixel format); the panel is a 17.3 inch 1600 by 1024 active-matrix LCD with an OpenLDI digital interface (SGI data sheet, "Silicon Graphics 1600SW Flat Panel Monitor", pp. 1 and 2, 1999; 24-bit colour with no dithering, p. 2). The owner's guide (007-3869-001, printed p. 20) gives no clock or sync figures. Unknown: the accepted pixel-clock range and sync polarity of the panel. The three shipped formats run it at 97.2, 101.3 and 108.7 MHz, public lists give 106.9 MHz and an SGI staff post 103.1 MHz; NetBSD's modeline and that post give negative syncs, the post saying it is "pretty sure" and speaking of another graphics card (a driver table and a post, not a datasheet). The IRIX formats therefore ask for 97.2 to 108.7 MHz (established); whether the panel accepts all of it is unknown. No document checked states the limits: the owner's guide (tables 3-1 to 3-3), the 1999 and German 2000 SGI data sheets (60 Hz at 1600 by 1024, no clock) and the O2 product guide give none. The `.vfo` state tables would not settle it: they belong to the format, and nothing on the O2 reads them ([crime GBE page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#format-file-state-tables)). The LCD module maker's datasheet, or a measurement on a real panel, would.

## Algorithms

At panel power-on IRIX sends `0x81` (both wipers to data register 1), `0x10` (data register 0 to both wipers), waits 200 ms and sends `0x11` (data register 1 to both wipers) (datasheet p. 6, Table 1). `flatpanel` calibration uses the same pair to save and restore the user's settings around its measurements. The kernel inverts wiper values (63 minus the program's). The program's colour-temperature fit runs on the host and is not decoded.

## Errata and driver workarounds

No erratum is published. Driver behaviour that works around the board: the retries around a failing sensor write, which toggle port bit 3, the 27-attempt bus-idle loop, the re-read until the power bit reads back set, and the hot-probe timer (established, crime page).

## Board wiring

The card carries two National DS90C383A LVDS transmitters, two ALVCH162268 registers and an MC88915 clock driver (**inferred** from the Library photographs of card 030-1170; no I2C part is identified in them). The flat-panel bus is GBE `I2CFP`, bit 0 data and bit 1 clock; a written 1 pulls the line low and a read returns 1 for a low line ([the GBE page](../gbe/README.md) and the PROM i2c page). The connector pinout, and whether the port, potentiometer and EEPROM sit on the card or in the panel, are **unknown**; a schematic or legible photographs of both would settle them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts): none; software re-probes on a timer |
| DMA and descriptor formats | Not applicable: an I2C peripheral with no bus master; pixels arrive from GBE's output |
| byte order | [Byte order](#byte-order): bytes go most significant bit first; a backlight transfer is a fixed sequence of single bytes (slave, instruction, optional data) and no multi-byte value exists |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not settled

Each needs a real adapter or panel, or a document that is not held.

- Port bit 3's effect, the wiring of bits 4 and 1, and what a write of 0 to bits 7:5 does.
- The port's power-up value.
- The port and sensor parts, and whether the port, potentiometer and EEPROM are on the card or in the panel.
- The potentiometer's factory data register 0.
- The EEPROM's contents.
- The panel's pixel-clock range and sync polarity ([pixel formats](#pixel-formats-and-arithmetic)).
- The connector pinout and any other board revisions.

## Sources

- O2 PROM 4.18, `firmware` segment, routines named on the linked pages.
- IRIX 6.5.30 `crime.a(crime_i2c.o)`, and the IRIX source.
- [The crime repository's 1600SW page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md), read at commit 153df4f40015.
- X9221A data sheet, document FN8163 revision 2.00, pages 3 to 7.
- Silicon Graphics 1600SW Flat Panel Monitor datasheet, 1999 (part 2348), pages 1 and 2.
- Silicon Graphics 1600SW Flat Panel Monitor Owner's Guide, document 007-3869-001, printed page 20.

## Cold read

Last read at 1acf2005df0c on 2026-12-28, against QEMU `sgi-origami` 470ea4fa985a (`hw/display/sgi/1600sw-flat-panel-adapter.c` and its manual page). This page with the crime page is enough to implement or review the adapter.

Where the model differs from what the page supports:

- No EEPROM and no sensor, so `flatpanel` cannot start. A 256-byte EEPROM with a block that passes the checks above would let it; a 128-byte one does not.
- The potentiometer stub keeps no registers. It returns `0xff` at `0x51`, which the real part wired as `0x50` would not answer, and it cannot return a byte inside a write transaction. No shipped software reads it.
- A panel plugged in after boot is not modelled.

The model's other choices are free because no shipped software can tell them apart: latching port bits 4:0, clearing them at reset, and reading bits 7:5 as `101` whatever was written.

Hardware-only gaps, each with its route above: port bits 4, 3 and 1 and writes to bits 7:5; the port's power-up value; the parts and where they sit; the potentiometer's stored default and its acknowledge during a nonvolatile write; the EEPROM's contents; whether `0x82` is silent; the panel's clock range and sync polarity; what a late-plugged panel shows; the connector pinout and board revisions.
