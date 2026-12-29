# DP8573A: the Indigo's real-time clock and battery-backed RAM

Both Indigo boards, R3000 (IP12) and R4000 (IP20), keep their time of day in a National Semiconductor DP8572A, which software
drives as its sibling the DP8573A: BCD counters from hundredths of a second to years, compare RAM for an alarm, time save RAM for
a rollover-free read, three interrupt sources and a handful of free RAM bytes. It sits behind the first peripheral controller
(HPC1) at physical `0x1fb80e00`. The register offsets, bit meanings, grades and `ro`/`w1c` masks are in
[`registers.toml`](registers.toml); the generated reference is [`registers.md`](registers.md). This page holds what the register file
cannot say: which part it is, how it is wired, how software reaches it, what the shipped PROM and kernel do with it, and what a
model must provide for the PROM to get past its clock check.

Also called: DP8572A, DP8573A, DP8573, "the Indigo RTC", "the real-time clock", "the TOD clock", "the battery clock", "the NVRAM
clock chip" (the part behind HPC1 at `0x1fb80e00`).

Labels follow [AGENTS.md](../../AGENTS.md): **established** is a data sheet page, or a shipped object or the public IRIX source read in full (the grades in `registers.toml` use it that way);
**inferred** is reasoned; **unknown** is unsettled. Prose also tags a fact **established** when it states what shipped software does rather than what the chip does; such a fact is established by the
reading, and its toml grade is `established`. Nothing was measured on a board.

## Which part (DP8572A fitted, DP8573A contract)

The boards were built with the **DP8572A** (**established**: the R3000 board schematic names U61 `8572APL`, sheet 16, and SGI's
parts lists give "IC 8572 real time clock PLCC" for every R3000 Indigo board assembly, 030-8044, -8118, -4000 and -4001, and every
R4000 one, 030-8096-001 to -005). That a particular surviving board carries it is **inferred**: a list is not a unit.

The software contract is the **DP8573A**:

- The shipped clock header and structure are named for the 8573 (`dp8573clk.h`, `struct dp8573_clk`), as are the PROM library
  routines. Two kernel comments say "dp8572/8573" without choosing. NetBSD's clock driver for IP12 and IP20 includes `dp8573areg.h`.
- The 8573A data sheet (National 1993 real-time clock handbook, DP8573A section) lists the same address table the header's
  structure follows: main status at 0, mode and control registers at 1 to 4 under a register-select bit, counters at 5 to 11 with
  day of week at 14, compare RAM at 19 to 24, time save RAM at 25 to 29, RAM at 30 and 31.
- The DP8572A adds a second 31-byte RAM page selected by main status bit 7, a day-of-year counter at 12 and 13, two
  crystal-select bits in the mode register, a low-battery flag and a power-fail delay enable in the time save control register.
  The PROM and kernel never set the page bit, always write the crystal bits as `00` (32.768 kHz) and never touch 12 or 13. Only
  the [clock diagnostic](#what-the-diagnostic-expects) writes 12 and 13, and it checks neither. A model of the 8573A map is
  therefore enough for shipped software, though the 8572A is the faithful part.

## Sources

- **Data sheet**: National Semiconductor, 1993 Real Time Clock Handbook, DP8573A section (address table, main status, periodic flag,
  time save control, real time mode, output mode and interrupt control registers, functional description) and the DP8572A section for
  the differences. Held in the reference library as the DP8572A handbook; page references are to the handbook's own numbering
  (8573A pages 2-71 to 2-82, 8572A pages 2-51 to 2-68).
- **Board documents**: the R3000 board schematic 032-8044-003 revision C (31 October 1991), sheets 13 (HPC1), 16 (clock), 21
  (INT2) and 23 (backplane); and the "Parts Bill Of Maintenance" records on SGI's OASIS III 2.1.1 service CD (March 1995).
  No R4000 board schematic is held.
- **IRIX 6.5 public source tree** (read, never copied): the DP8573 clock header (the register structure and the run, register-select
  and time-save masks), `sys/IP20.h` (`RT_CLOCK_ADDR`, physical `0x1fb80e00`), the IP20 kernel board code (kernel clock routines),
  the PROM's standalone library source (DP8573 clock routines) (the PROM library's clock routines of a later release than the 4.0.5D image), and
  the standalone diagnostic source (IP20 real-time clock test) (the diagnostic that checks the clock against the 8254).
- **IRIX 6.5 IP20 boot object `kernel.o`** (base media, `usr/cpu/sysgen/IP20boot/`); addresses are `.text` offsets of the object as linked
  for relocation, as on the [INT2 page](../int2/README.md). Symbols: `inittodr` `0x4a3c`, `resettodr` `0x4bd8`, `rtodc` `0x4bf4`, `wtodc`
  `0x4df8` (its two static helpers, the clock read at `0x50e0` and write at `0x518c`, have no symbols), the bad-clock flag helpers at
  `0x5254`, `0x526c` and `0x5288`, `chktimedrift` `0x529c`.
- **PROM 070-8116-004**, SGI Version 4.0.5D Rev A IP20, Aug 19 1992 (sha256 `e6e1f1ed...ba97f82f`), addresses in the `0xbfc00000` window. The
  4.0.5G Rev B image (070-8116-005, sha256 `ae35c097...d939bd`) was compared routine by routine in the review; see "IP12 and 4.0.5G".
- **NetBSD sgimips** `dev/dpclock.c` and `dev/dp8573areg.h`: register names, the 4-byte stride and the lane offset (3 on IP12 and IP20),
  and a time-save read sequence. NetBSD matches the clock at `0x1fb80e00` for both boards (and at `0x1fbc0000` for the older IP6/IP10).


## Window and byte lane (established)

The clock occupies 32 four-byte slots from `0x1fb80e00` to `0x1fb80e7f`, inside the `0x1fb80000` block the HPC1 decodes; the HPC1 owns the
decode and bus timing. Chip register `n` is at `0x1fb80e00 + 4n + 3` for a big-endian CPU (the R4000 Indigo runs big-endian; the header's
`CLK_SHIFT` is 0 on the R4000 board and 24 on the older boards, which means the older boards put the register in the *most* significant
byte, an IP6/IP10 layout the R3000 Indigo does not follow, per NetBSD). `registers.toml` offsets are these `4n+3` values from the base.

Software mixes access widths. The PROM and the IRIX kernel read and write the registers with 32-bit loads and stores at `0x1fb80e00 + 4n`
and use the low byte (`andi 0xff`, a `char` truncation, or the written value is at most 0xff). The PROM's start-up RAM test uses byte
accesses at `+4n+3`. Every shipped reader ignores the upper 24 bits of a word read; one shipped sequence does
`status |= 0x40` as a word read-modify-write, so whatever the upper bits read is written back and must be harmless. How the HPC1
turns a word access into the one-byte peripheral cycle is not stated on the [HPC1 page](../hpc1/README.md), which records only that a one-byte register uses one lane of its 32-bit slot
(established); this page only needs the low byte of the word to reach the chip. Every shipped access is a word at `4n` or a byte at `4n+3`. What an access that does not end on the
lane (a byte or halfword at `4n`, or a halfword at `4n+1`) does is **unknown**: no shipped code makes one and no HPC1 specification is held. A model may refuse it; that is its choice, not a hardware fact.
A bus measurement or the HPC1 specification would settle it.

On the R3000 board the chip's A0 to A4 are peripheral-bus address bits 2 to 6, D0 to D7 are peripheral-bus data bits 0 to 7, its
read and write strobes are the bus's and its chip select comes from the HPC1 (**established**, schematic sheets 13 and 16). So the
four-byte stride and the big-endian lane 3 are wiring: the chip drives only the low byte, and the upper bytes of a word
read are whatever the HPC1 puts there.

IP12 uses the same address and stride (the IP12 kernel's accessor and NetBSD agree; the kernel uses 32-bit word accesses at `4n`, below).

## Register map

All offsets are `4n+3`; `registers.md` has the bits. "Both" means the register answers in either register block.

| Chip reg | Offset | Block | Name | Notes |
|---|---|---|---|---|
| 0 | `0x03` | both | main status | interrupt status, power fail, periodic and alarm flags, register-select bit 6 |
| 1 | `0x07` | 1 | real time mode | leap years, 12/24 hour, **start/stop**, standby interrupt |
| 2 | `0x0b` | 1 | output mode | MFO pin function |
| 3 | `0x0f` | 0 | periodic flag | rollover flags, oscillator fail, test enable |
| 3 | `0x0f` | 1 | interrupt control 0 | periodic interrupt enables |
| 4 | `0x13` | 0 | time save control | time save enable |
| 4 | `0x13` | 1 | interrupt control 1 | alarm compare enables, alarm and power-fail enables |
| 5 to 11 | `0x17` to `0x2f` | both | counters | hundredths, seconds, minutes, hours, day of month, month, year (BCD) |
| 12, 13 | `0x33`, `0x37` | both | 8573A: RAM, and a two-bit byte; 8572A: day of year | written only by the [diagnostic](#what-the-diagnostic-expects) |
| 14 | `0x3b` | both | day of week | 1 to 7, see Counters |
| 15 to 18 | `0x3f` to `0x4b` | | not present | the structure leaves four unused slots; reads unknown |
| 19 to 24 | `0x4f` to `0x63` | both | compare RAM | seconds, minutes, hours, day of month, month, day of week |
| 25 to 29 | `0x67` to `0x77` | both | time save RAM | seconds, minutes, hours, day of month, month |
| 30, 31 | `0x7b`, `0x7f` | both | RAM; RAM or test mode register | |

Registers 1 and 2 have no block 0 meaning (the data sheet lists them N/A there) and registers 3 and 4 swap between the two roles by main
status bit 6. A model needs two register-select-dependent pairs; everything else is flat. What a read of registers 1 and 2 returns with block 0 selected is **unknown**: the data sheet marks them N/A, and a read on a board would settle it.

## Behaviour a model has to get right

All established from the data sheet unless marked.

- **Register select.** Main status bit 6 selects block 1 for slots 1 to 4. The shipped read routines set it with a read-modify-write (`status |= 0x40`) and
  *leave it set* after reading the mode register; the shipped write routines set it with a plain store of `0x40`. Every sequence clears it by
  writing zero to main status first, which is why that write is always the opening step.
- **12/24-hour mode.** Real time mode bit 2 set selects 12-hour mode with the AM/PM flag in hours bit 7 (data sheet, DP8573A real time mode register and the note under Table III, handbook page 2-81 to 2-82). The public IRIX header names the 24-hour value `RTC_24H` as `0`, a no-op (bit clear), and IRIX and the PROM write mode `0x18 | leap`, so bit 2 is always clear (24-hour). NetBSD's `DP8573A_RT_MODE_1224` comment reads "12(low)/24(high)", which contradicts the data sheet, but its driver code treats a set bit as 12-hour (it masks the hours with `0x1f` and uses the AM/PM test), i.e. agrees with the data sheet; the header comment is the stale part. No shipped software sets the bit, so the model need only keep bit 2 as plain storage that selects the 12-hour decode. Field width (inferred from the BCD ranges the data sheet gives, 1 to 12 and 0 to 23, and the AM/PM flag in bit 7; NetBSD masks the same way): 12-hour mode uses bits 4:0 for the BCD hour plus bit 7; 24-hour mode uses bits 5:0.
- **Counters.** BCD, 10 ms per tick, clocked only while real time mode bit 3 is set. Rollovers: hundredths into seconds at 100, seconds and minutes at 60,
  hours at 24 (or 12 with an AM/PM flag in bit 7), day of week 7 to 1, day of month and month roll to 1. The data sheet gives no weekday for any day-of-week value: software picks which day is 1 and the chip only cycles 1 to 7 (established). The IRIX kernel and PROM never write it or take a meaning from it; the diagnostic needs only the 7 to 1 rollover; NetBSD writes the Unix weekday (0 for Sunday, so it can store 0, outside the counter's range; what the counter does from 0 is unknown). Any day-to-value map a model picks is therefore as good as another. Year is a free two-digit counter. The leap-year field (mode bits 1:0)
  counts years since the last leap year; it increments on 31 December and February has 29 days while it reads zero.
- **Start/stop.** With bit 3 clear the counters hold and are writable. Software clears it, writes the counters and sets it again (both the kernel and
  the PROM do exactly this). Setting bit 3 with the oscillator running also clears the oscillator-fail flag (periodic flag bit 6).
  Power-up state per the data sheet: oscillator-fail flag set, start bit clear, everything else random.
- **Time save (latched read).** While time save control bit 7 is set, the five time save bytes continuously copy seconds, minutes, hours, day of month and month. A write that clears the bit freezes them. Software
  writes 0x80 then 0x00, then reads the frozen bytes and the year counter. The data sheet says to clear the time save bytes first because only the bits the counters
  use are latched; the PROM does, the kernel does not. The latched bits are those the counter fields use, so a BCD digit range sets the mask (inferred; the data sheet names no bits): seconds and minutes bits 6:0, hours bits 5:0 and bit 7 (the AM/PM flag), day of month bits 5:0, month bits 4:0. Every other bit keeps its RAM contents. The chip clears bit 7 itself when it switches to the battery supply (not when PFAIL alone goes low), which freezes the time of the power loss there (established, page 2-81). Software writes the bit before every read, so nothing shipped sees that.
- **Compare RAM.** A compare byte only participates when its enable bit in interrupt control 1 is set; with the bit clear the comparison counts as equal and
  the byte is plain RAM. All six enables clear (what IRIX and the PROM write) means all six bytes are RAM, no alarm interrupt is raised and main status bit 3 never sets (established, page 2-82: the enables must all be zero for bit 3 to stay clear).
- **Periodic flags** (periodic flag bits 0 to 5) set at each rollover whether or not the matching interrupt is enabled, and clear on any read or any write of the register
  (handbook page 2-77; the register description on page 2-81 calls bits 0 to 5 read-only, so a write only clears them). **Established.** The periodic interrupt flag
  (main status bit 2) sets only for a periodic event whose enable bit in interrupt control 0 is set: disabling the periodic interrupts masks it, though not the
  periodic flag register's bits (page 2-77). Once set it stays set, even if the enables are cleared afterwards, until a one is written to it. The alarm flag
  (bit 3) sets when the enabled compares all match, whether or not the alarm interrupt enable is on (page 2-77, and page 2-82 for the unmasked status bits), and also clears
  by writing one. A model that sets bit 2 on every rollover shows a periodic interrupt that never happens on a chip whose enables are clear.
- **Interrupt output.** Raised by an enabled periodic event, an enabled alarm match or the power-fail input, open-drain; main status bit 0 mirrors it. On the Indigo it goes to the HPC1 ([Interrupt routing](#interrupt-routing)).

## What the IRIX kernel does (established, `kernel.o`; header and source agree)

- **Read** (`0x50e0`): write 0 to main status; write 0x80 and then 0 to the time save control register; read the five time save bytes (seconds to month),
  the year counter, then OR 0x40 into main status and read the real time mode byte. The clock counts as running when mode bits 3 or 4 are set (`rtodc` `0x4bf4`:
  `(mode & 0x18) != 0`); otherwise it returns time 0.
- **Write** (`0x518c`): write 0 to main status and to the time save control register; write 0 to the periodic flag register; set main status to 0x40;
  write 0x80 to interrupt control 1 and 0 to the output mode register; clear mode bits 3 and 4; write seconds, minutes, hours, day of month, month and year
  (registers 6 to 11) as BCD; write the mode register as `0x18 | (calendar year mod 4)`, the true leap count (established, matches the public source). The hundredths counter is not written. The year counter holds years since 1970, so for the same date this field is the counter plus 2, mod 4, because 1970 mod 4 is 2.
  Hours are written as 24-hour BCD with mode bit 2 clear.
- **Bad-clock flag** (`0x5254`, `0x526c`, `0x5288`): bit 0 of the hours compare RAM byte (offset `0x57`). `inittodr` (`0x4a3c`) compares the clock with a fixed floor of `0x04000000` seconds (`1 << 26`, 16 February 1972 17:21:04 UTC; the public source's comment says "1988" but the constant is not) and with the file system time. Clock below the floor and not behind the file system: warning "lost battery backup clock" and the flag is set. Clock below the floor and behind the file system: warning "lost battery backup clock--using file system time", the file system time is written back and the flag is set. Clock above the floor but behind the file system: warning "time of day clock behind file system time--resetting time", written back, flag set. A successful `wtodc` (and so `resettodr`) clears it, which is why the set follows the write-back. After those checks a clock more than two days from the file system time prints "clock lost/gained N days", and a set flag prints "CHECK AND RESET THE DATE!". Read in `kernel.o` and matched to the public source (the IP20 kernel board code and the clock header, where `TODRZERO` is defined). This is the only battery-RAM use found in the kernel.
- **Drift check** `chktimedrift` (`0x529c`): the kernel compares `rtodc` to its own time and slews when they differ by more than two seconds.

Nothing in the kernel writes interrupt control 0, the compare enables other than the constant 0x80, or reads main status flags 1 to 3.

## What the diagnostic expects

The IP20 standalone diagnostic's clock test (public source, written for IP12 and reused) is the one shipped consumer beyond the
PROM and kernel (**established**). It stops the clock, writes zero to the output mode register and to interrupt control 0, `0x80`
to interrupt control 1 and `0x82` to time save control (bit 1 is plain RAM on either part), and loads registers 5 to 14 with
31 December of year 99, 23:59:59.50, day of week 7, and `0x66` and `0x03` in 12 and 13. It then zeroes the five time save bytes, starts an 8254 countdown of
2 s (INT2 counters 2 and 1), starts the clock, waits for the countdown, clears time save bit 7 with a read-modify-write and stops
the clock. It expects exactly 1 January of year 00, 00:00:01.50, day of week 1, in both the counters (12 and 13 not compared) and
the time save bytes, then writes back the time it found, about 2 s slow.

So a model needs time save control bit 7 to read back, counters that are writable while stopped, the full rollover chain with a
day-of-week wrap, and a clock that agrees with the 8254 to within one hundredth over 2 s, which in practice means one time base
(inferred). No QEMU run of the test was made for this page.

## What the 4.0.5D PROM does with the clock

Three pieces of code touch `0x1fb80e00..0x1fb80e77`. All addresses are PROM addresses.

### 1. Start-up RAM test (`0xbfc029f8`, established)

Part of the early power-on test sequence: reads the byte at `0x1fb80e57` (hours compare RAM), saves it, writes `0xa5`, then reads and writes `0x5a` to `0x1fb80e5b`
(day-of-month compare RAM), reads both back, and restores the saved bytes. If either read-back differs it sets bit 2 (value 4) in a local result mask (register `t7`); the mask's
reporting path was not followed. Required of a model: the two compare RAM bytes hold what is written, byte accesses at `4n+3`, whatever state main status is in.

### 2. The clock routine (`0xbfc2c73c`, established)

One routine, argument 0 reads and argument 1 writes, with the same register sequences as the kernel's, plus:

- **Read** first writes 0 to the five time save bytes (`0x1fb80e64` to `0x1fb80e74`), then writes 0 to main status, 0x80 and 0 to time save control, reads the five time save bytes,
  the year counter, sets main status bit 6 and reads the mode byte.
- **Write** is the kernel's sequence with the counters written as hundredths, seconds, minutes, hours, day of month, month, year (registers 5 to 11, seven bytes), then
  the mode register as `0x18 | (year counter & 3)`. Unlike the kernel, the PROM takes the leap field from the years-since-1970 counter, not the calendar year. The year it writes is always 0 (1970): see `reset to the epoch` below. (The leap field is then zero, which per the data sheet's leap table says the current year is a leap year; 1970 was two years after one, so the kernel would write 2. It would matter only if the clock ran through February 1970. Inferred, harmless to this model.)

### 3. Get the time of day (`0xbfc2c390`) and the "not moving" test (`0xbfc2c878`), software expectation

The time of day is read through a three-level call chain: the PROM's seconds-since-1970 routine (`0xbfc3616c`) calls the time-structure routine (`0xbfc0a5fc`), which calls the get-time routine
(`0xbfc2c390`); the table of firmware entry points also holds the time-structure routine (data word at `0xbfc53390`) and the seconds routine (`0xbfc540e0`). The get-time routine
reads the clock (above) and then:

1. If mode bits 3 and 4 are both clear, the clock is not running: print `Initializing tod clock.` and reset the clock to the epoch (next step), then try again once.
2. Otherwise, if a RAM flag (`0xa87456a0`) is zero, run the **motion test** (`0xbfc2c878`): write 0 to main status, read the low byte of the **hundredths counter**
   (`0x1fb80e14` as a word, which is the hundredths register at `0x1fb80e17` as a byte), then re-read it up to 1,000,000 times (several million instructions), succeeding as soon as the byte differs from the
   first read. On success the flag is set to 1 and never tested again; on failure the flag stays 0, and the routine reports "not moving", which takes the same path as step 1 (message, reset to epoch, one more try).
3. A second consecutive failure prints `Can't set tod clock.` and returns with the time structure unfilled. The structure is not validated, so the caller sees whatever was there.
4. On success the BCD fields are converted (hours with `& 0x3f` digit decode, year plus 1970) and checked: second and minute 0 to 59, hour 0 to 23, day 1 to 31, month 1 to 12, year 1970 to 2069.
   Any failure resets the clock to the epoch, which prints the `setting` line.

**Reset to the epoch** (`0xbfc2c580`, established): the argument is always 0. It formats 1970-01-01 00:00:00 from the seconds count, prints
`setting secs=%d min=%d hour=%d day=%d month=%d year=%d` (the strings are at `0xbfc53f14`), and calls the clock write routine, so the epoch is stored as hundredths 0, seconds 0, minutes 0, hours 0, day 1, month 1, year 0, then
started.

### What the loop waits for, and why a QEMU run looked hung

The routine at `0xbfc2c878` waits for **the hundredths counter to change**. It does not wait for a seconds change and it does not read a status bit. It reads only the byte at `0x1fb80e17`
(through the word at `0x1fb80e14`), so a model that returns a constant there, or maps the window as plain RAM, fails the test every time.

The failure is bounded per call but not overall: each time the PROM asks for the time, the motion test runs afresh (the flag stays 0), costs up to a million
reads per attempt, prints its messages and writes the epoch again. Several PROM paths ask for the time repeatedly, so a clock that never moves looks
like an endless poll of `0x1fb80e14`. Those paths include the start-up sequence (`0xbfc05fe4`) and the disk and SCSI retry waits at `0xbfc04884` to `0xbfc049f0` (a ready wait: it sends the six-byte command `1b 00 00 00 01 00`, START STOP UNIT with the start bit, held at `0xbfc4462c` (established; message "fails start cmd" when it fails with a sense key other than 5), then records the
time plus 70 (`addiu 0x46`, in seconds) and repeats a 500,000 microsecond delay (`0x7a120` into the delay routine at `0xbfc0a9cc`; inferred microseconds) and a second command while the time is below it and the sense key is 2 with an additional sense code other than `0x3a`; inferred: the bytes at `0xa8740c90` and `0xa8740c91`), which wait on a seconds counter that never advances. This reading is from the disassembly; no QEMU run was
made for this page, so the "forever" is explained but not reproduced.

A model satisfies the PROM when:

1. The hundredths register changes on its own while mode bit 3 is set, at 10 ms of **guest-visible** time or faster (a read of any fixed value, or a counter that ticks only on guest writes, fails). A million
   polling reads take far longer than 10 ms of emulated time at the CPU's clock (inferred, not measured: the loop is about seven instructions per read), so a tick source on the emulated virtual clock passes. Under a host-time clock without instruction counting it depends on how fast the emulator serves an uncached register read, so the tick source should be the clock the guest's polling advances; a qtest should check that the hundredths byte changes within 1,000,000 reads.
2. The seconds register and the rest advance with it (the SCSI waits need real elapsed seconds).
3. Main status select works, so that writing 0 then reading the counters and time save bytes returns the counters.
4. The time save latch works (write 0x80 then 0 to the time save control register freezes the five bytes); a model with plain RAM there returns zeros, month 0 fails validation and the clock is reset to the epoch on every call.
5. After the PROM writes the epoch the registers read back what was written (mode `0x18`, leap field 0, counters 1970-01-01).

A model that starts running with a valid calendar (mode `0x18` or `0x1a`, counters at a current date) skips the "Initializing" path entirely and only the motion test remains. It should read the oscillator-fail flag (periodic flag bit 6) clear: the data sheet clears it only by starting the clock, so a running part has had it cleared (inferred; no shipped code reads it). A model that starts
with everything zero takes the epoch path once. Either passes.

## What lives in the battery RAM

- The **PROM keeps nothing** of its own in the clock chip beyond the transient RAM test above. The PROM's environment variables and the Ethernet address are in the separate serial
  EEPROM, reached through the HPC1 auxiliary register (see the PROM page), not in the clock.
- **IRIX's bad-clock flag**, bit 0 of the hours compare RAM byte. Survives the PROM's RAM test, which restores the byte.
- The remaining compare RAM bytes (when their enables are clear), the time save RAM (when time save is off), the RAM bytes at registers 12, 30 and 31 and the RAM bits in the mode and control registers are free battery RAM that no Indigo software
  uses. A model that keeps all of it with the counters across restarts is adequate.

## Interrupt routing

The chip's interrupt output (INTR) and its programmable second output (MFO) are open-drain. On the R3000 board (**established**,
schematic sheets 13, 16, 21 and 23):

- INTR is the net `RTC.IRQ` and goes to one input pin of the HPC1. No INT2 input takes it.
- MFO goes to a test point and nowhere else.
- PFAIL is the middle of a divider across the board's 5 V supply (51 kohm to VCC, 33 kohm to ground), so it follows that rail and
  not the AC line. The drawn values give 1.96 V at 5 V, a little under the data sheet's 2.0 V guaranteed high level; a working
  board must read it as high, since a low locks software out of the chip (**inferred**).
- INT2's power-failure input, `POWER.FAIL-`, comes from the backplane connector (pin B40). The clock is not its source.

The HPC1 has one interrupt output to INT2, the line that carries its DSP interrupt (local 1 bit 4). Whether it forwards `RTC.IRQ`
there, shows it in a status register or hands it to the DSP is **unknown**: no HPC1 specification is held, and no shipped code
handles a clock interrupt. The R4000 board is assumed to be wired the same way (**inferred**; its schematic is not held).

IRIX and the PROM write interrupt control 1 as `0x80` (power-fail interrupt enabled, alarm off) and set mode bit 4, which keeps
that enable alive in standby. Only the diagnostic writes interrupt control 0, with zero; otherwise the periodic enables hold their
random power-up value. The clock tick, profiling clock and timers all come from the 8254, never from this chip.

A model that never raises an interrupt from the clock is consistent with every shipped reader.

## IP12 and 4.0.5G

- **IP12.** The IP12 PROM 070-8086-002 (filed as the 4D/35 image in [software/firmware/prom-images.md](../../software/firmware/prom-images.md); whether it also served the R3000 Indigo is unknown) (4.0.1 Rev C, sha256 `5fdc6b65...`) contains the same access routine pair (clock routine at `0xbfc0b80c`, read path clearing the five
  time save bytes as the IP20 routine does) and the same RAM test (the `0xe57` byte at `0xbfc02c8c`), so the window, stride and register use are the same. The IP12 PROM routine is read in full in the last bullet of this list. NetBSD uses the same window and lane for both boards.
- **IP12 kernel (established, 2026-11-23 review).** The IRIX 5.3 IP12 kernel's clock routine (`_clock_func`, `kernel.o 0x4e14`, read in full) reaches the chip with 32-bit word loads and stores (`lw`/`sw`) at `0x1fb80e00 + 4n`, the same width the IP20 PROM and kernel use
  (see "Software mixes access widths" above). Read data is truncated to the low byte (`sb` of each word, `andi 0xff` on the status return) and written values are byte values widened to words. Register 0 is changed with a word read-modify-write (`|= 0x40`), so the upper
  bytes of a word read are written back and must be harmless, as on IP20. This settles the access width the R3000 board's software uses; the byte lane (`4n+3`) is still NetBSD's and the shared layout's, not something this routine shows.
  By chip register number (the table above): the read path clears register 0, writes register 4 `0x80` then `0` (time save), reads the time-save RAM registers 25 to 29 and the year (register 11), sets bit 6 of register 0 and returns register 1 masked to eight bits. The write
  path clears registers 0, 4 and 3, sets register 0 to `0x40`, writes register 4 `0x80` and register 2 `0`, clears bits 3 and 4 of register 1, stores seconds, minutes, hours, day of month, month and year into registers 6 to 11, and sets bits 3 and 4 of register 1 again.
  This sequence matches the IP20 routines and the IP12 PROM's (above) register for register; the kernel has no motion test (its `inittodr` only compares the time with the file system, as on IP20).
- **IP12 PROM clock code (read in full, 2026-11-27, 4.0.1 Rev C 070-8088-xxx).** The access routine is at `0xbfc0b6fc` (argument 0 reads, 1 writes; the 070-8086-002 image's `0xbfc0b80c` is the same routine at another address) and the get-time wrapper at `0xbfc0b21c`. They match the 4.0.5D structure: the read path clears the five time save bytes, writes 0 to main status, `0x80` then 0 to time save control, reads the five time save bytes and the year, sets main status bit 6 and returns the mode byte; the write path writes 0 to registers 0, 4 and 3, `0x40` to main status, `0x80` to interrupt control 1, 0 to the output mode, clears mode bits 3 and 4, stores the counters and writes mode `0x18 | (year counter & 3)`. The wrapper treats the clock as stopped when `(mode & 0x18) == 0`, runs a motion test (`0xbfc0c4c8`) otherwise: it sets a RAM flag, writes 0 to main status, then re-reads the hundredths byte through `0x1fb80e14` up to `0xf423f` times and returns 0 as soon as it changes (flag stays set), 1 if it never does (flag cleared); the flag short-circuits later calls exactly as in 4.0.5D. A stopped or non-moving clock prints `initializing tod clock` (`0xbfc331e8`, lower case here), writes the epoch (`setting secs=%d min=%d hour=%d day=%d month=%d year=%d`, `0xbfc3321c`) and retries once; a second failure prints `can't set tod clock` (`0xbfc33204`) and returns 0. Established [binary]. The Rev D image (070-8088-002, swapped) holds both strings (`0xbfc34478`, `0xbfc34494`, the addresses its code passes), the hundredths read at `+0xe14` and a `0xf423f` re-read loop (`0xbfc0cd88`); it was not compared instruction by instruction.
- **4.0.5G (established).** In 070-8116-005 the get-time routine (`0xbfc32140`), the epoch-reset routine (`0xbfc32330`), the clock access routine (`0xbfc324ec`), the motion test (`0xbfc32628`) and the start-up RAM test (`0xbfc02a68`) are instruction for instruction the 4.0.5D routines
  (compared with absolute addresses masked): the only differences are data and string addresses, and the motion-test flag lives at `0xa8747290` instead of `0xa87456a0`. The same two-attempt structure, the same `0xf423f` read budget and the same messages apply, and there is no failure counter, so an unmoving clock repeats the
  messages on every get-time call in both PROMs. The give-up after six (`errcnt++ >= 6`, silent return) exists only in the later public library source (the PROM's standalone library source (DP8573 clock routines)), not in either shipped Indigo PROM. The SCSI ready wait that
  depends on the clock is also unchanged (4.0.5G `0xbfc04964` to `0xbfc04ad0`).

## DP8572A against DP8573A

Both boards were built with the DP8572A (see [Which part](#which-part-dp8572a-fitted-dp8573a-contract)). Differences, from the National 1993 RTC handbook (DP8572A pages 2-51 to 2-68, DP8573A pages 2-71 to 2-82), with what the shipped PROM, kernel and diagnostic do about each:

| Item | DP8573A | DP8572A | Software on either board |
|---|---|---|---|
| Main status bit 7 | general RAM bit | **page select**: 1 maps a second, all-RAM 31-byte page over slots 1 to 31 (main status stays visible) | writes only `0x00` and `0x40` to main status and reads it with word read-modify-write that keeps bit 7 as read; never sets bit 7, so page 1 is never mapped |
| Slots 12 and 13 | slot 12 RAM, slot 13 a two-bit RAM byte | **day-of-year (Julian date) counter**, BCD: slot 12 the low two digits (0 to 99), slot 13 the hundreds (0 to 3); it rolls from 365, or 366 in a leap year, to 1 (**established**, pages 2-58, 2-59 and 2-64) | only the diagnostic writes them, and checks neither |
| Real time mode, bits 7:6 | RAM | **crystal select** XT1:XT0 (`00` 32.768 kHz, `01` 4.194304 MHz, `10` 4.9152 MHz, `11` 32.000 kHz); the handbook says the bits power up random | writes `0x18 | leap` always, so the bits are `00`: 32.768 kHz, which is what the board's crystal is. The write is also what makes the part count correctly; a model that never checks this passes |
| Real time mode, bit 5 | RAM | RAM | never written non-zero |
| Time save control | bit 6 reads 0, bits 5:0 RAM | bit 6 **low battery flag** (read only, valid when the power-fail interrupt is enabled), bit 5 **power-fail delay enable** (480 us lock-out delay), bits 4:0 RAM | the PROM and kernel write only `0x80` (save enable) and `0x00`, the diagnostic `0x82`; the delay enable stays 0, so on a power fail the bus locks out after 30 to 63 us; low battery is never read |
| Output mode bit 7 (MFO carries the power-fail interrupt when clear, the buffered crystal oscillator when set), compare RAM, time save RAM, periodic flag, interrupt control, start/stop, hundredths, 12/24 hour, leap counter, oscillator-fail and single-supply bit | as the register map | same layout and behaviour | the whole PROM and kernel contract is here |

So every access the PROM and the kernel make behaves the same on both parts. What a model must still choose is power-up
contents: both parts power up with the oscillator-fail flag set and the start bit clear and the rest random, but the 8572A's
random mode byte can have bit 4 set and bits 7:6 anything. A mode byte with bits 3 and 4 clear is what makes the PROM write the
epoch; with bit 4 set and bit 3 clear the PROM treats the clock as running, the motion test fails and the epoch path is taken
anyway, so a model gains nothing by power-up randomness and should start with mode `0x00` or a valid calendar.

## What a QEMU qtest can discriminate

The register contract tests worth writing (each is one line of the table above):

1. Byte read-write at `4n+3` of a compare RAM byte holds the value; the same through a word access at `4n`.
2. Main status bit 6 swaps register 3 between the periodic flag and interrupt control 0, and register 4 between time save control and interrupt control 1; register 1 and 2 exist only with bit 6 set.
3. Main status bits 2 and 3 clear only on a one written; bits 0 and 1 are not writable.
4. With mode bit 3 set the hundredths byte changes within 20 ms and carries into seconds at 100; with it clear nothing moves and the counters are writable.
5. Time save: write 0x80 then 0; five bytes equal the counters at that instant and stay put while the counters advance.
6. A periodic flag read or write clears bits 0 to 5. With interrupt control 0 clear, a rollover sets the periodic flag bit but never main status bit 2; with the matching enable set it sets both.
7. The oscillator-fail flag is set at power-up and clear after mode bit 3 is set with the oscillator running.
8. Compare RAM with all six enables clear never raises main status bit 3.
9. The PROM's sequence end to end: epoch write, mode readback `0x18`, motion test passes.

## Unknown

All of these are properties of the hardware that no held file states.

- Unknown: what a read returns from registers 1 and 2 with block 0 selected, registers 15 to 18, the other six bits of register 13
  on an 8573A, and the upper 24 bits of a word read; would be settled by reading them on a board.
- Unknown: what the HPC1 does with an access that does not end on lane 3; would be settled by an HPC1 specification or a bus
  measurement.
- Unknown: power-up contents on a flat-battery board (counters, interrupt control 0, the test-enable bit); would be settled by
  reading such a board before anything writes the chip.
- Unknown: what the HPC1 does with `RTC.IRQ`; would be settled by an HPC1 specification, or a board with a periodic clock
  interrupt enabled.
- Unknown: how the R4000 board wires INTR, MFO and PFAIL (taken to match the R3000 board); would be settled by its schematic,
  032-8096-001, which the parts list names and which is not held.

## Reset values

The chip has no reset pin (pin list, handbook page 2-74), so "reset" is the first application of power. **Established** (handbook pages 2-75 and
2-80, 2-81): the control registers, counters and RAM read random; the oscillator-fail flag (periodic flag bit 6) is set and the real-time mode
start/stop bit (bit 3) is clear. The same bit 6, written, selects single-supply mode when one and battery-backed mode when zero. The handbook says the chip sets it to one on initial power-up and after an oscillator failure (page 2-81, **established**). The data sheet defines a read of bit 6 as the oscillator-fail flag and says nothing of the written select reading back, so a model returns the flag and keeps the select separately (inferred). Interrupt control bits 5:0 of register 3 and 6:7 of register 4 clear on entry to standby when real-time mode bit 4 is clear (page 2-82).
**Established:** the IP20 PROM reads the mode byte before writing anything (the get-time routine at `0xbfc2c390`) and treats bits 3 and 4
clear as a stopped clock, so the data-sheet state sends it down the epoch-write path. What a flat-battery Indigo board actually reads is **Unknown**
(see [Unknown](#unknown)). A model that starts all zero with the oscillator-fail flag set is making a choice within the data sheet's "random"; a read of such a board would settle the real values.

## Bring-up sequence

The data sheet's initialisation procedure for a battery-backed part (handbook pages 2-83 and 2-84, **established**): enter and leave test mode
writing zero to the test register (chip register 31, `0x1f` in the handbook's hex addressing, offset `0x7f`), with periodic flag bit 7 set around the write, loop up to about three seconds writing the start bit until the
oscillator-fail flag reads zero, write zero to periodic flag bit 6 to select battery-backed mode (only possible once the fail flag is zero), set
interrupt control 1 bit 7 to enable the power-fail pin and set mode bit 4 to keep it enabled in standby. **Established:** the shipped
kernel and PROM write sequences ("What the IRIX kernel does", above) clear periodic flag bit 6 and bit 7 with their store of zero to the periodic
flag register, store `0x80` in interrupt control 1, and set mode bits 3 and 4 last. They never run the test-register clear, the three-second
oscillator wait or the fail-flag check; the only liveness test is the PROM's hundredths-counter motion test.

## Error behaviour

- **Oscillator failure.** Periodic flag bit 6 reads one after a crystal or battery failure and stays set until the start bit is written one with the
  oscillator running (**established**, handbook pages 2-80 and 2-81). Neither shipped reader reads it; both infer failure from mode bits 3 and 4.
- **Power failure.** When the power-fail pin goes low the chip locks out CS, RD, WR, A0 to A4 and D0 to D7 after 30 to 63 microseconds and floats the
  data pins; the lock-out ends 30 to 63 microseconds after the pin returns high (**established**, pages 2-74 and 2-78). The power-fail status flag
  (main status bit 1) cannot be cleared by software. On the Indigo the pin follows the board's 5 V supply ([Interrupt routing](#interrupt-routing)).
- **Invalid values.** The data sheet defines no error for an out-of-range BCD write; the PROM validates what it reads (second, minute, hour, day,
  month and year ranges) and rewrites the epoch on failure (established, "Get the time of day" above). The IRIX kernel's own check is the
  bad-clock flag in battery RAM and a floor on the seconds count.
- **Access errors.** The chip is a plain peripheral with no error response; an access to the four unused slots (`0x3f` to `0x4b`) is unknown.

## Timing and ordering

- The counters tick every 10 ms from the 32.768 kHz crystal through the prescaler; setting the whole clock is best done with the clock stopped (start bit clear), as the kernel and PROM do. A single counter does not need the clock stopped, and stopping it for that would reset the prescaler and lose time. The handbook's best method for writing a running clock is to wait for the 1/100 second periodic interrupt, wait a further 16 microseconds, then write (**established**, page 2-76).
- Reads race the counters: use the periodic-flag rollover test, the periodic interrupt or the time save latch (page 2-76).
  **Established:** both IRIX and the PROM use the latch (write `0x80` then `0` to time save control).
- Bus cycle times (read and write strobe widths, address setup) are in the AC characteristics (pages 2-73 and 2-74); the HPC1 generates the cycle, so
  they are the HPC1 page's contract. The write sequences in the kernel are strictly ordered (main status first, mode register last, start bit
  set only after the counters are written), and the register-select bit changes which register a store reaches, so a model must apply stores in order.
- The PROM's start-up RAM test and the motion test are the only code that depends on elapsed time (see "What the loop waits for").

## Errata and driver workarounds

The handbook carries no errata for the DP8573A (the handbook section was read for the list). Workarounds in shipped software, all **established**: clearing the time save bytes before a latched read (the PROM only); the kernel's bad-clock flag in the hours compare RAM and its
floor on the seconds count; the PROM's motion test and reset to 1970; the PROM's bounded re-read loop of about one million reads. The public
library source's give-up after six failures is absent from both shipped Indigo PROMs ("IP12 and 4.0.5G"). NetBSD's header comment on the 12/24
hour bit contradicts its own code ("Behaviour a model has to get right").

## Board wiring

R3000 board (**established**, schematic sheets 13 and 16): the chip is U61, an 8572APL in a 28-pin PLCC. Its registers sit on the
HPC1's peripheral bus as under [Window and byte lane](#window-and-byte-lane-established). The crystal is 32.768 kHz (Y1, 10 pF
and 47 pF to ground) and the battery pin is fed from a 3.6 V cell (BT1) through a diode and 1 kohm. INTR, MFO and PFAIL are under
[Interrupt routing](#interrupt-routing).

R4000 board: the parts list has the same clock chip and a lithium memory-backup cell (**established**). Its only 32.768 entry is
printed as a 32.768 MHz oscillator; since software selects the 32.768 kHz crystal setting and the clock keeps time, that entry is
taken to be the kHz crystal misprinted (**inferred**).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupt routing](#interrupt-routing); Unknown: what the HPC1 does with the chip's interrupt line, and the R4000 board's wiring; settled by an HPC1 specification and the board's schematic ([Unknown](#unknown)) |
| DMA and descriptor formats | Not applicable: the chip is a byte-wide peripheral with no bus master or request pin (pin list, handbook page 2-74) |
| byte order | [Window and byte lane](#window-and-byte-lane-established) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [DP8572A against DP8573A](#dp8572a-against-dp8573a) |
| software expectations | [What the IRIX kernel does](#what-the-irix-kernel-does-established-kernelo-header-and-source-agree) |
| pixel formats and arithmetic | Not applicable: the chip stores calendar fields, not pixels |
| algorithms | [Behaviour a model has to get right](#behaviour-a-model-has-to-get-right) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 0e985aedf17b on 2026-12-28, against QEMU `sgi-origami` a92743acb4c0 (`rust/hw/misc/dp8573a`, its qtest and the DP8573A manual
page). This page with the register reference is enough to implement or review the chip.

Each choice the model makes, against what is known:

- Power-up as a running clock on the `-rtc` date (mode `0x18` plus the leap count, interrupt control 1 `0x80`, other registers
  zero), with `battery-flat` for first power-up: a board holds whatever its battery kept, so this is a choice, not a gap.
- Interrupt control 0 powers up zero: the data sheet says random, and only the diagnostic writes it (zero).
- Day of week, Sunday is 1: no shipped software reads a meaning into the number.
- No alarm compare: with every enable clear, which is all shipped software writes, the chip never sets the alarm flag.
- Power-fail status reads zero and no MFO output: correct for a running R3000 board (PFAIL follows the supply, MFO is not
  connected).
- Time save bit 7 is not cleared at battery switchover, which the chip does: no shipped read depends on it.
- No interrupt output: the line goes to the HPC1, and nothing shipped takes an interrupt from it.
- Test mode is stored and ignored: nothing shipped enables it (the handbook's application note AN-589, written for the DP8570A, covers it).
- The model is a DP8573A and the boards carry a DP8572A: it has no second RAM page, day-of-year counter or crystal select. The
  diagnostic writes the day-of-year slots and does not check them. The QEMU manual page still says no file names the part.
- The diagnostic's 2 s comparison against the 8254 has not been run on the model; the qtest does not cover it.

Gaps only hardware or a vendor document can close (the model picks zero and drops the write for each read listed): registers 1
and 2 in block 0, registers 15 to 18, the spare bits of register 13, the upper bytes of a word read, accesses off lane 3, flat
battery power-up contents, the HPC1's handling of `RTC.IRQ`, and the R4000 board's clock wiring.
