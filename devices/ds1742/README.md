# DS1742W nonvolatile timekeeping RAM (Fuel IP34 board)

Names askers use: DS1742, DS1742W, DS1742W-120, "the Dallas Timekeeping RAM" (the board marking), "the Fuel L1 NVRAM", "the L1 clock chip", L1 `nvram`, and M48T35-class Timekeeper RAM (OpenBSD's constants call the family MK48T35).
The L1 role is inferred, and the public sources disagree about it ("Fuel use (inferred)").

The DS1742W is a 3.3 V, 2,048-byte battery-backed SRAM with a clock, identified on a revision B Fuel
board by its package marking. It is read as the L1 controller's clock RAM (inferred, "Fuel use (inferred)"); the system clock is a second part. The register facts the sources state are in `devices/ds1742/registers.toml`, and
the generated reference is `devices/ds1742/registers.md`. This page holds what that unit does not carry.

Each fact carries one label. **Established** means the manufacturer specification states it, as the
source records it; the data sheet relied on is Maxim (now Analog Devices) DS1742/DS1742W, 19-6715 revision 6/13, held in the Library at root `origami-docs`, path `library/cache/io-chip/analog-devices-ds1742-datasheet.pdf`; what a shipped binary or a cited driver line does is **established**. **Inferred** means a reasoned reading beyond the cited lines, or a board marking. **Unknown** means the sources do not settle it, with the route that would. No fact here
was measured on a board.

## Sources

- **Maxim (Analog Devices) DS1742 Y2KC nonvolatile timekeeping RAM datasheet**, document 19-6715,
  Rev 6/13. Its ordering table (p. 1) lists the DS1742W-120 at 3.3 V. Page numbers below are the printed
  pages, which equal the PDF pages: pin list p. 2, read and write of the clock p. 3 to 4, register map
  (Table 2) p. 5.
- **John Hartley, "SGI NVRAM & Time Keeper Chips"** (web.archive.org snapshot of
  just.graphica.com.au/tips/sgi-nvram, 2024-12-24) and **IRIXNet thread 2535** (posts 1 and 3).
  The article calls the Fuel's DS1742W-120 the L1's own NVRAM and clock. The thread, signed by the same first name and telling the same experiments, so not independent, shows the L1 initialising a blanked chip.
- **L1 firmware**, IRIX 6.5.30 `l1.bin` (sha256 `c355c542...`), the package labelled "Fuel/PE/O300 1MB image" (file offset `0xefdd0`, version 1.44.0; code from 44 bytes into the package, mapped at `0xffe00000`, as on [the Fuel L1 page](../l1/fuel-l1-brick-type.md)). Addresses below in the `0xffe.....` range are in this image.
- **OpenBSD `sys/arch/sgi/dev/dsrtc.c`**, lines 124 to 133, at commit
  `2df91d80c104636deeef8124252ddd5951b55fbf`.
- **Photographs of a Fuel IP34 board** (Hartley's article). A detail view, SHA-256
  `2fd4b83b1da20b51026f67c39072da55548b219ac8b18a6b8f0b05cf11084450`, shows the `DALLAS DS1742W-120
  Timekeeping RAM` package marking beside the "IP34 Assy" legend. The board revision is not readable in
  that view; the whole-board revision B photograph is SHA-256
  `db5249da27cf48739c8e72ac3d850a1eaff6ce97be105d67eed75727155a0a3a`.

## Package and pins (established)

- Eleven address pins, A0 to A10, select one of 2,048 bytes.
- Eight data pins.
- Active-low chip enable, output enable and write enable.
- No DMA request and no interrupt output.
- No external reset input that clears stored RAM or the clock.

## Clock and calendar (established, with a gap)

- The clock occupies the top eight bytes of the chip, offsets `0x7f8` to `0x7ff` (datasheet p. 2 and
  Table 2, p. 5). The register entry records the offsets only. Table 2 gives the layout, in BCD:

  | Offset | Content |
  |---|---|
  | `0x7f8` | Control: bit 7 W (write), bit 6 R (read freeze), bits 5 to 0 century, 00 to 39 |
  | `0x7f9` | Seconds 00 to 59; bit 7 OSC (oscillator stop) |
  | `0x7fa` | Minutes 00 to 59 |
  | `0x7fb` | Hours 00 to 23 |
  | `0x7fc` | Day 01 to 07; bit 7 BF (battery flag), bit 6 FT (frequency test) |
  | `0x7fd` | Date 01 to 31 |
  | `0x7fe` | Month 01 to 12 |
  | `0x7ff` | Year 00 to 99 |

- Leap-year compensation is stated valid up to the year 2100 (p. 1), and the century register runs
  00 to 39 (Table 2).
- Read freeze: R must stay clear for at least 500 microseconds to ensure the visible registers
  update, and updating catches up within a second of R being cleared (p. 3). W set halts updates for
  loading and takes effect when W is written clear (p. 4).
- The datasheet states no factory RAM image, checksum, serial number or initial calendar value, and
  says the lithium cell is disconnected until power is first applied (p. 1). The reset state of the
  clock and RAM is therefore unknown.

## Fuel use (inferred)

- **Fuel L1 storage and clock.** Hartley's article says the L1 has its own NVRAM and clock in the
  DS1742W-120, and thread 2535 reports dumping, copying and clearing the chip and watching the L1's
  log and serial number follow it. Inferred: no capture of the L1's bus traffic was read.
- **OpenBSD labels the part.** The `dsrtc` driver reports a `DS1742W` on Fuel and gives it a software
  address. Inferred: the driver's own comment calls its IOC3 mapping a guess.
- **The Fuel L1 image drives a part with this layout.** It reads and writes clock registers at `0x200007f8` to `0x200007ff`. The read at `0xffe5e338` to `0xffe5e42e` sets and clears bit 6 of the control byte; the write at `0xffe5e5d8` to `0xffe5e740` does the same with bit 7. **Established** for the code. The image keeps its NVRAM below them, from `0x20000000`, and bounds it at `0x800` bytes (**established**, "L1 use of the RAM"). That this 2 KiB part is the marked DS1742W is inferred.
- **Role.** Inferred: the DS1742W is the L1's storage and clock, since the firmware's clock layout, the marking and the owner's dump-and-blank experiments fit that. OpenBSD's driver comment instead ties the label to the clock it reaches through IOC3 byte-bus select 0; it does not probe the part, and the PROM's variable area there runs to `+0x7fd0` ([PROM environment](../../software/firmware/ip35/prom-environment.md)), more than 2 KiB holds. Inferred: the system clock is another part ("Board wiring").
- **Package marking.** The detail photograph shows a `DS1742W-120` package on an IP34
  board, and the whole-board photograph shows the same marking on a `030-1707-005 Rev B` board. Inferred: this establishes the marking on those boards only, not the address wiring or behaviour on other
  revisions.

## L1 use of the RAM

**Established** for what the "Fuel/PE/O300" L1 image does. It treats `0x20000000` to `0x200007ff` as one 2,048-byte store with the clock at the top; that this store is the marked DS1742W is inferred ("Fuel use (inferred)"). Offsets are from `0x20000000`.

| Offset | Bytes | Content |
|---|---|---|
| `0x000` | 8 | Header: byte 0 bits 3 to 0 are 1, byte 1 is the record start divided by 8 (1), byte 7 is the checksum |
| `0x008` | 112 | Core record; byte 0 bits 3 to 0 are its layout version, currently 10 |
| `0x078` | 112 | Core record backup |
| `0x0e8` | 36 | Log pointers: log start, log end and two positions inside it, stored as L1 addresses |
| `0x10c` | 36 | Log pointers backup |
| `0x130` | 180 | Extended record; byte 0 is 3 |
| `0x1e4` | 180 | Extended record backup |
| `0x298` | 1376 | Event log, up to `0x7f7` |
| `0x7f8` | 8 | Clock |

- A checksummed block is good when its bytes sum to zero in the low eight bits; the last byte holds the negated sum of the others (`0xffe5b3a4`, `0xffe5b3cc`).
- At start-up (`0xffe5a758`, called from `0xffe10580`) a header that fails the sum, or has a zero version nibble or record start, is rewritten (`0xffe5a6a8`). A record whose first copy fails is restored from the backup; when both fail it is initialised. The messages for each case are at `0xffe5b19d` to `0xffe5b2c1`.
- Older core layouts are upgraded one version at a time to 10 (`0xffe5a83a` to `0xffe5ac5c`).
- The log is reset if its stored start is not `0x20000298`, its end is not `0x200007f8`, or a position lies outside them (`0xffe5ae0a` to `0xffe5ae86`). In the log, byte `0xf0` introduces a 4-byte time (`0xffe5b02c` to `0xffe5b092`).
- The handlers at `0xffe1ac60` to `0xffe1ad20` read and write through `0xffe5b0c0` and `0xffe5b108`, which clip offset plus length to `0x800`, so they reach the clock bytes too. That they serve the console's NVRAM dump and write commands (help strings `0xffe233e1`, `0xffe23408`) is inferred from their reply strings.

## L1 clock accesses

**Established** for the same image.

- **Read** (`0xffe5e32c`): sets R, reads the century, year, month, date, hour, minute and second, masks off the flag bits (OSC included) and clears R. It does not read the day byte, so it never sees BF. All fields zero, or a year outside 1930 to 2500, is returned as an error.
- **Set** (`0xffe5e530`): range-checks the fields, passes them through two C library calls that normalise the date (inferred from their use), sets W and rewrites each byte by read-modify-write: clear the value bits, write, read, OR in the new BCD value, write. It then clears W with a bit-clear of the control byte. The seconds write clears OSC; the day write keeps BF, FT and the X bits.
- The set routine therefore needs a clock register to read back what was last written while W is set. If it returned the old time, the OR would mix old and new digits. Inferred: the part behaves so, which also fits the data sheet's "load, then clear W" procedure.
- The century is written to the control byte while W is already set, before the clearing write. The data sheet says bits 5 to 0 are ignored by a write that sets W or R. **Unknown** whether that covers a second write with W already set; if it does, this routine never changes the century, which would first matter in 2100. Settled by writing two different centuries under W on a part, clearing W and reading back.

## Reset values

**Established** (datasheet, page 7): each part ships with its lithium source disconnected and connects it when VCC first exceeds VPF; there is no reset pin and no stated initial value
for the clock registers, the oscillator-stop bit or the RAM. After power-up, accesses are held off until tREC, 35 ms maximum (pages 13 and 14, the 3.3 V table). **Unknown:** the first
contents of a fresh or flat-battery part, including whether the oscillator is stopped; would be settled by a measured read of a revision-matched board under an agreed read-only plan. No L1 code needs a particular first value: a header that fails its checks is reformatted ("L1 use of the RAM"), a clock that reads all zero is reported as no time, and setting the date clears OSC.

## Bring-up sequence

**Established** (datasheet pages 3 and 4, setting-the-clock section replaced in revision 6/13): to set the clock set W (control bit 7) to halt updates, load all eight
registers, then write 00h to the control register, which clears W and transfers the new values; the century bits are replaced by the value written when W is cleared. A control write that sets W or R ignores the century bits it carries and leaves the stored century alone (page 4).
To read, set R (bit 6), read, then write 00h to release; clearing R does not alter the century. To start a stopped part clear OSC (seconds bit 7). The X bits in the minutes, hours, day, date and month registers must be written 0.
**Established** (OpenBSD `ds1742_gettime` and `ds1742_settime`): the driver reads the control byte, sets `0x40` (read) or `0x80` (write), writes it back, accesses the fields, then reads the control
byte again and clears the bit. Its seconds write is a plain BCD value, which clears OSC, so setting the time starts a stopped oscillator.

## Byte order and the byte bus

**Established:** every clock register is one byte and BCD, so no clock field spans a byte. **Established:** on the IOC3 and IOC4 byte buses the processor reaches the part with byte
loads and stores at natural offsets on a big-endian host, and a little-endian host uses offset XOR 3 ([IOC4 byte lanes](../ioc4/bytebus-clock.md#byte-lanes)); no wider access is used on those buses.

**Established:** the L1 does use wider accesses on the RAM below the clock. It copies records with 32-bit moves (`0xffe7d1e8`) and edits the header and record words with 32-bit read-modify-writes (`0xffe5a6c8` to `0xffe5a6da`). The part has eight data lines, so the L1's bus must turn each into four byte cycles, with the most significant byte at the lowest address (inferred, ColdFire big-endian port sizing).

## Error behaviour

**Established** (pages 2, 3, 4, 6 and 7): below VPF the part deselects and blocks bus access before it switches to the cell, which keeps the clock running and the RAM held; a guest reset that leaves it powered clears neither. With the frequency-test bit (day bit 6) set and the oscillator running, the seconds LSB toggles at 512 Hz (page 4); BF (day bit 7) reads one while the cell is healthy and zero when it is exhausted,
in which case clock and RAM are questionable (the bit itself is not writable); OSC set means the oscillator is stopped; a write that leaves an X bit set can misbehave ("must be written 0", note under table 2).
**Established:** OpenBSD's `ds1742_gettime` never reads the day byte, so not BF, and does not test or mask OSC in the seconds byte.

## Timing and ordering

**Established:** R or W must be set for the whole access; R must be clear for at least 500 microseconds for the registers to refresh, and the image catches up within a second (page 3);
W takes effect when cleared (page 4); the clock keeps counting on its internal copy while frozen; tREC is 35 ms after VPF (pages 13 and 14). A control write that clears W also
sets the century from bits 5 to 0 of the value written, so a plain write of 00h sets century 00 (page 4). The byte-bus bridge's cycle timing is not stated by any source ([IOC4 byte lanes](../ioc4/bytebus-clock.md#unknown)).

## Revision differences

The family: DS1742 and DS1742W (2 KiB, 5 V and 3.3 V; "W" is the supply variant, not a larger RAM, datasheet page 1 ordering table), DS1744 (32 KiB), DS1747 (512 KiB, clock at the top eight bytes of 512 KiB;
Dallas rev 011204). The same register layout sits at the top eight bytes of each, so only the base moves ([DS1744](../ds1744/README.md)). The datasheet's own revision history (page 17)
shows 6/13 replacing the "Setting the clock" section and 13 April 2005 updating the note under table 2; no behavioural difference between the 5 V and 3.3 V parts is stated apart from VPF and timing.

## Calendar arithmetic

**Established** (page 1, table 2): BCD year 00 to 99 with a separate century 00 to 39, automatic month-length and leap-year correction valid to 2100; the day-of-week register holds 01 to 07 and the datasheet does not say whether the part advances it with the date (**unknown**: set the day, let midnight pass on a part and read it back). The part
counts only two year digits, so the year base is software's: OpenBSD's IP35 branch reads the two-digit year relative to 1968, ignores the century, and writes the day of week and the year relative to that base when it sets the time ([system Timekeeper](../../platforms/ip34/system-timekeeper.md), [year base](../ioc4/bytebus-clock.md#year-base)). The Fuel L1 image does use the century: it builds a four-digit year from control bits 5 to 0 and the year byte, and writes both (**established**, `0xffe5e338` to `0xffe5e740`). It writes the weekday as 1 to 7 from a C time structure's day of week, so Sunday is 1 (the structure is inferred from its field offsets), and never reads it back (**established**).

## Errata and driver workarounds

The datasheet carries no errata. Revision 6/13 rewrote the setting-the-clock text, so a driver written to an older revision may clear the century by writing 00h. **Established:** OpenBSD's
`dsrtc` driver labels the IOC3 byte-bus placement a guess, prints `DS1742W` without probing, and does not read the century field. **Established, IRIX 6.5.30 IP35 kernel** (read in full, [IOC4 byte-bus page](../ioc4/bytebus-clock.md#which-map)): for an IOC3 it first probes the register layout (it writes 0 to byte `0b`, `ff` to byte 6 and `80` to byte `0b`, then reads byte 6) and takes the 32 KiB layout only if it reads `ff`; it
writes 0 to the weekday byte on every set, which also clears the frequency-test bit; it never reads or writes the century; and it replaces a calendar field out of range with a fixed 1998 date. The Fuel L1 image's clock and RAM accesses are under "L1 use of the RAM" and "L1 clock accesses". L1 releases up to patch 1.48.1 are held ([L1 firmware images](../../software/firmware/l1-sysco/firmware-images.md)). IRIX has no kernel build for the IP34 board: the 6.5.30 media carries kernels for IP22, IP27, IP30, IP32 and IP35 only, and the Fuel question is read from the IP35 kernel above (established).

## IO9 and IOC4 byte-bus use

**Established** (OpenBSD attach and `dsrtc`): the driver's comment names a DS1747 or compatible part; it maps a 32 KiB software span at byte-bus select 0 and takes a subregion at
`+0x7ff0`, accessing the clock at `0x7ff8` to `0x7fff` of that span (`0x87ff8` to `0x87fff` as IOC4 offsets), where a native DS1742 would have it at `0x7f8` to `0x7ff`. The driver's `0x7ff0` to
`0x7fff` subregion is a window, not a second register bank, and the IOC4 child index is an attachment identifier, not evidence for an RTC interrupt. A DS1747 has 512 KiB with its clock at
`0x7fff8`; neither the printed name nor the span fixes the fitted part. The Origin 350, Onyx 350 and Tezro side is the [DS1744](../ds1744/README.md) page.

## Board wiring

Fuel: the DS1742W-120 package is marked on the IP34 board and is read as the L1's clock RAM at the firmware's base `0x20000000` (inferred, "Fuel use (inferred)"). The revision B photograph also shows a second battery, an ST `M4T28-BR12SH1` SNAPHAT, near a corner of the board; ST names that cap for the SOIC M48T35 (document 2611 rev 10, page 5). Inferred: it is the system timekeeper under IOC3; the chip below the cap is not readable. The wiring of either part is **Unknown**; would be settled by a Fuel schematic or a revision-specific board measurement. No interrupt, DMA or reset line exists on the DS1742W.

## Open questions

- Unknown: the part of the system Timekeeper on Fuel. The IP35 IRIX 6.5.30 kernel (`IP35boot/kernel.o`, sha256 `2e847fdc...`; `nvram_baseinit` `0x2e824`, `rtodc` `0x2a2b8`, `wtodc` `0x2a7e4`) takes an IOC3's byte-bus select 0, offset `0x80000`, for both NVRAM and clock, with
  the clock in the top eight bytes of a 32 KiB span (**established**; [the IOC4 byte-bus page](../ioc4/bytebus-clock.md#the-part-and-the-window)). The SNAPHAT cap suggests an ST part ("Board wiring"). A board marking read under the cap or a schematic would settle it. The
  [system Timekeeper page](../../platforms/ip34/system-timekeeper.md) has the driver's byte map and year base.
- Unknown: whether IOC3 can also reach the DS1742W, and how either part's select is decoded (mirrors included). The part has eleven address pins, so a straight-through 32 KiB window would mirror it every `0x800` bytes. A board schematic, a byte-bus trace or a revision-specific measurement would settle it.
- Unknown: the reset state of the clock and RAM; would be settled by a measured read on a revision-specific board after an agreed read-only plan.
- Unknown: what the chip returns when W is released with an impossible calendar date loaded (for example month 13); would be
  settled by reading the clock before and after the release on a revision-matched part. The L1 normalises the date before writing it, so no traced software depends on the answer.
- Unknown: whether an in-progress R or W latch survives a loss of external power; would be settled by a power-cycle measurement on
  a revision-matched part, or a more specific part specification. The datasheet states only that bus access is blocked before the
  part switches to the cell.
- Unknown: whether a write to a clock register takes effect when W is clear, and whether a write to OSC (seconds bit 7) takes effect without the W handshake. The datasheet describes loading the registers only between a W set and a W clear (page 4);
  it would be settled by writing a seconds value with W clear on a revision-matched part and reading it back before and after the next update. The L1 and OpenBSD always set W first.
- Unknown: whether the part advances the day-of-week register (see "Calendar arithmetic"); would be settled by the same part. The L1 and OpenBSD write it and never read it, so no software known to use this layout depends on it.
- Unknown: whether a control write with W already set stores the century ("L1 clock accesses"); would be settled by the same part.
- Unknown: whether the IO9 byte bus passes anything but byte accesses to the clock. IRIX, the PROM and OpenBSD use bytes only, so no
  software held depends on wider accesses there (the L1's longword accesses are on its own bus); would be settled by the IOC4 byte-bus description or a bus trace.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Clock and calendar](#clock-and-calendar-established-with-a-gap) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt output (pin description, Maxim 19-6715 revision 6/13, page 2, Library `library/cache/io-chip/analog-devices-ds1742-datasheet.pdf`; [Package and pins](#package-and-pins-established)) |
| DMA and descriptor formats | Not applicable: a byte-wide memory-style part with no bus master or request pin (datasheet page 2) |
| byte order | [Byte order and the byte bus](#byte-order-and-the-byte-bus) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [L1 use of the RAM](#l1-use-of-the-ram), [L1 clock accesses](#l1-clock-accesses), [Errata and driver workarounds](#errata-and-driver-workarounds) |
| pixel formats and arithmetic | Not applicable: the part stores calendar fields and RAM, not pixels |
| algorithms | [Calendar arithmetic](#calendar-arithmetic) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at ed6e07d48c6c on 2026-12-28, against QEMU `sgi-origami` a92743acb4c0 (`hw/rtc/ds1742.c`, its qtests and the timekeeper manual page). This page is enough to implement or review the part; what is left needs hardware.

Where the model and this page's software facts differ:

- The model refuses accesses wider than a byte. The L1 uses 32-bit accesses, so wiring this device under an L1 model needs the bus to split them.
- The model keeps the old century on a control write with W already set, so the L1's century store is dropped. Which the part does is unknown.
- Reads under W return the values being loaded, which the L1's set routine needs.

Choices the model makes that only hardware can confirm. No traced software depends on them:

- A fresh part starts with the oscillator running, the time from `-rtc`, BF one and RAM zero; the L1 formats zeroed RAM itself.
- The day of week advances with the date.
- A W release with an impossible or out-of-range calendar keeps the old time.
- A clock write with W clear is dropped.
- After R clears, the registers catch up at once, inside the data sheet's one second.

Hardware-only gaps:

- The Fuel system Timekeeper part, and how IOC3 and the L1 decode either part.
- The reset state of clock and RAM, including OSC.
- Impossible dates, clock writes with W clear, the century write under W, day-of-week advance and the W and R latches across power loss.
- Wider accesses on the IO9 byte bus.

Board choices in the model, outside this part: the Fuel system clock is an M48T35-compatible window at IOC3, and the optional IO9 `ds1742` selection shows only the eight clock bytes at `0x87ff8`, with no RAM and no mirrors.
