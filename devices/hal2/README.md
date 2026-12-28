# HAL2: the Indy and Indigo2 audio chip

HAL2 is the audio ASIC of the Indy (IP24) and Indigo2 (IP22); `hinv` calls it "A2" (`version A2 revision 4.1.0` on Indy captures, `1.1.0` on
Indigo2 captures). It sits on the HPC3's peripheral bus (PBUS): four PIO windows, and sample data on PBUS DMA channels. Labels as in
[AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. No HAL2 specification is held, so **established** here records what
shipped software and SGI's source demonstrably do, not what the chip has been measured to do. The register contract is [registers.md](registers.md) (the chip) and
[registers-extra.md](registers-extra.md) (the HPC3 registers it uses), generated from [registers.toml](registers.toml) and
[registers-extra.toml](registers-extra.toml).

Also searched as: HAL2, A2 audio, "A2" (the `hinv` name), the Indy and Indigo2 audio chip, `hal2.h`, `a2_dd`, `haltwo`, the Indy audio module, Indy bell
(its only PROM sound is the HAL2 start-up tune).

**No HAL2 specification, schematic or data sheet is held.** The HAL2 facts come from software: the IRIX `a2_dd.o` kernel driver
(IRIX 6.5 base set, `usr/cpu/sysgen/IP22boot/a2_dd.o`, SHA-256 `fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516`), the IP22 PROM
5.3 Rev E (`7b3eb338…`, see [prom-software.md](../../software/firmware/ip22/prom-software.md)), the public IRIX 6.5.7 header and audio diagnostics
(the HAL2 header, the HPC3 header, the peripheral-bus header, the IP22 audio diagnostic source, the standalone diagnostic source (HAL2 tests)), the HPC3 Chip
Specification rev 1.4 (the one part of the system documentation that talks about audio: section 2.6.4), and the public Linux `sound/mips/hal2.c` and
`hal2.h` (commit `db2ddb871435`) and NetBSD `sys/arch/sgimips/hpc/haltwo.c` and `haltworeg.h` (commit `07004b2a9dac`). The IP26 and IP28 objects (SHA-256
`1d231649…` and `a698e53f…`, 64-bit) were compared with the IP22 one ([Revision differences](#revision-differences)). The loose object is in the
6.5 base set only ([audio-drivers.md](../../software/kernel/audio-drivers.md)); the 6.5.22 IP22, IP26 and IP28 kernels link a later build of the
driver, which was not read. The parts behind HAL2 have public data sheets (Crystal CS4216 codec, DS83F2; CS8411 AES receiver, DS61PP4), used
where their register layout matches what software does ([The parts behind HAL2](#the-parts-behind-hal2)).

## Where it sits

- **Direct registers.** PBUS PIO windows 0 to 3 of the first HPC3 (physical `0x1fbd8000` plus `0x400` per window). Window 0 holds the control
  registers, window 1 the AES transmitter and receiver, window 2 the headphone volume, window 3 the synth. All are accessed as 32-bit words; the
  device registers are 16-bit in windows 0 and 3 and 8-bit in windows 1 and 2, set by each window's PIO configuration word (below).
  **Established** ([registers.md](registers.md); drivers and the PROM agree).
- **Interrupt.** One line from the HPC3, shared by every DMA channel except Ethernet, reaches INT2 or INT3 local-1 status bit 4. **Established** from the public Linux `SGI_HPCDMA_IRQ` (local 1 plus 4); the HPC3 specification does not name the line.
  See [Interrupts](#interrupts).
- **Presence and revision.** Bit 15 of `rev` clear means audio present. The shipped driver stores `rev & 0x7fff` as the inventory state and `hinv` prints
  bits 14:12, 7:4 and 3:0, so `4.1.0` is `0x4010` and `1.1.0` is `0x1010` (**inferred**: no capture shows the raw read). A server board reads `0xffff`
  (**inferred**; a diagnostic comment only). Board values 0, 1 and 4 and major revision 1 are the ones the diagnostics accept.

## Indirect registers

The control window has an address register (`iar`) and four 16-bit data registers (`idr0` to `idr3`). To write an indirect register: put the data in the
data registers (zero the unused ones), write the address, wait for bit 0 of `isr` to clear. To read, write the address with bit 7 set and
wait; the result is in `idr0`, and a register wider than 16 bits is read one word at a time with the low address bits selecting the word. **Established**
(IRIX driver, PROM, Linux, NetBSD agree). All the indirect registers are in [registers.md](registers.md).

| Block | Registers | Grade |
|---|---|---|
| Global DMA (9) | relay, port enable, port endian, PBUS drive | established |
| DMA ports (1) | AES in and out control, codec A and B control one and two (clock, channel, mono or stereo, gains, attenuation, mute) | established; synth control inferred |
| Clock generators (2) | three, each a master select and a rate pair | established |
| Unix timer (3) | one 64-bit register | established (diagnostics; the driver does not use it) |

Start-up in the shipped code (established, IRIX kernel driver `hal2_init`): write `isr` = `0x18` (that driver does not assert reset first; Linux's `hal2_detect` does, writing 0 and then `0x18` before its first indirect write, read in the Linux tree; the diagnostics
write 0, wait 990 us, write `0x18`, wait 70 us), then port enable `0x1e`, port endian 0, PBUS drive `0xf`, the codec and AES-transmitter control words, the AES-receiver control word, the relay
bit 1, the volume words, then the AES receiver and transmitter probes. The PROM's early start-up does the same for the AES transmitter only; its tune player later enables codec A as well ([boot-chime.md](../../platforms/ip22/boot-chime.md)). No source gives a reset value of any register.

## Sample words and what moves them

Each sample is one 32-bit big-endian word in memory: a signed value in bits 23:0, with a 16-bit codec sample in bits 23:8 and bits 7:0 zero.
**Established** for what SGI's software writes and reads back (the PROM's tune buffer, [boot-chime.md](../../platforms/ip22/boot-chime.md), and the
audio diagnostics, which shift every sample left 8 to send and right 8 to read; the driver's position arithmetic counts 32-bit words,
`hal2_update_dev` `.text 0x2ee4`). Bits 31:24 carry the sign extension or zero; a control bit of the port asks for sign extension on receive
(below).

A frame is 1, 2 or 4 words for the data type mono, stereo (left, right) and four-channel in the port's control word. The PROM's mono words
play on both outputs (**established** as what the PROM relies on). With timestamps on, each received frame is followed by two more words: seconds,
then microseconds in bits 19:0 and, in the second timestamp format, tenths of a microsecond in bits 23:20 (**established**, diagnostics). The
specification's per-period sizes of 8, 16, 16 and 24 bytes agree with 32-bit words (**inferred**).

Linux and NetBSD instead hand the channel packed 16-bit big-endian stereo, and they are also the drivers that program an 8-bit PBUS device
(`ds_16` 0, below). So the memory format goes with `ds_16`: 1 with one word per sample, 0 with packed 16-bit samples. **Established** as to
which software pairs them; that a model should choose the format by `ds_16` is **inferred**, since no source says what HAL2 does with the
8-bit transfers. A HAL2 specification, or playing a known pattern with each setting on an Indy, would settle it.

For a port to move data, software sets its bit in `dma_port_en`, sets the bit of its PBUS channel in `dma_drv`, puts the channel and clock
generator in the port's control word, starts the generator, and starts the HPC3 channel. **Established** as the sequence; that the chip asks
for one frame per generator tick, and nothing while the increment is 0, is **inferred** from the rate formula.

## HPC3 PBUS configuration

The audio path programs four kinds of HPC3 register for channels and windows 0 to 3 ([registers-extra.md](registers-extra.md)):

| Register | Address (first HPC3) | Use |
|---|---|---|
| `cfgdma[n]` | `0x1fbdc000` + `0x200` n | timing and data format of the device on DMA channel n |
| `cfgpio[n]` | `0x1fbdd000` + `0x100` n | timing and data format of PIO window n |
| `pbus_bp`, `pbus_dp`, `pbus_ctrl` (n) | `0x1fb80000`, `+4`, `0x1fb81000`, each + `0x2000` n | buffer pointer, descriptor pointer, control and status |
| `intstat`, `misc` | `0x1fbb0000` and `0x1fbb000c`, `0x1fbb0004` | DMA interrupt status, descriptor endian |

**The word `0x8208844`** is what the Linux and NetBSD drivers write to `cfgdma[0]` and `cfgdma[1]` (Linux comment: ignore the specification, write the
value that works; NetBSD copies it). Decoded with the field layout of [registers-extra.md](registers-extra.md):

| Field | Bits | Value | Meaning |
|---|---|---|---|
| `rd_d3`, `wr_d3` | 0, 9 | 0, 0 | two cycles in state D3 |
| `rd_d4`, `wr_d4` | 4:1, 13:10 | 2, 2 | two cycles in D4 |
| `rd_d5`, `wr_d5` | 8:5, 17:14 | 2, 2 | two cycles in D5 |
| `ds_16` | 18 | **0** | 8-bit device |
| `even_high` | 19 | 0 | the device is on bus bits 7:0 |
| `real_time` | 21 | 1 | real-time (non-preemptible) DMA |
| `burst_count` | 26:22 | 0 | (used by general devices only) |
| `drq_live` | 27 | 1 | the live, unsynchronised request line |

**It is not the word the shipped code uses.** The kernel driver (`hal2_configure_dma`, table at `.data` `0x2678`, written and read back), the PROM
(channels 1 to 4, `0xbfc00a7c` to `0xbfc00ab0`), the IRIX diagnostics and the HPC3 specification (section 2.6.4: "should be set to `0x08248844` for the audio
DMA channels") all use `0x08248844`, which differs in one bit: `ds_16` is **1**, a 16-bit device. Established for both words as to who writes
them. What the chip needs is **unknown**: Linux and NetBSD run on real Indys with the 8-bit setting, while the specification says 8-bit transfers to a 16-bit device
are unsupported. Settling it needs the HAL2 specification, or a play test on an Indy or Indigo2 with each word (a model run does not count). The two
words are listed as test vectors in the register file. The specification and the kernel driver both treat HAL2 as a 16-bit device. Both words put even-address bytes on bits 7:0 (`even_high` 0), but Linux's own comment says
they sit on bits 15:8, and its unused `HAL2_PBUS_DMACFG` macro sets `ds_16` and `even_high`, so the byte position is also unsettled. A model should accept any of these and not fault on `ds_16` or `even_high`.

The PIO words the kernel driver and the PROM write, all established as to what the shipped binaries write (kernel driver table at `.data` `0x26a8` and PROM `0xbfc00a28` to `0xbfc00a74`; the public `pbus.h` carries the same values; the HPC3 specification gives no audio PIO words):
window 0 (HAL2 control) `0x00048a45`, 1 (AES) `0x00088e47`, 2 (volume) `0x00011289`, 3 (synth) `0x000c4a25`. The window 0 word is 16-bit, even bytes low (`ds_16` 1, `even_high` 0);
the AES window is 8-bit on bits 15:8; the volume window is 8-bit on bits 7:0; the synth is 16-bit, even high.

The control word of a channel, as the kernel driver builds it (`hal2_start_dma`, established): `fifo_end` `<< 24`, `fifo_beg` `<< 16`, `highwater << 8`, then real-time, `ch_act_ld`
and `ch_act` (`0x70`), the receive bit for input, flush clear, and the little-endian bit clear. Its FIFO table, indexed by PBUS channel, is `beg` 1, 9, 21, 29, `end` 8, 16,
28, 32 and highwater 16, 16, 16, 8 halfwords for channels 0 to 3 (the codec output uses channel 0, the codec input channel 1, the AES transmitter channel 3; the driver creates a fourth device, "Digital In", on channel 2 and writes 2 into the AES receiver's DMA control, so channel 2 is the AES receiver; established). The specification's own suggestion is four-sample FIFOs of `{4, 8, 8, 12}` rows with the highwater at two samples, and Linux
and NetBSD use a four-sample FIFO per direction; no source says the sizes matter for correctness.

## The parts behind HAL2

**AES receiver (window 1, `0x400` to `0x47c`): Crystal CS8411.** SGI's IP22 audio diagnostics name it (**established**). Its 32-byte register
space appears one byte per 32-bit word: status 1 and 2, control 1 and 2, four user-data bytes, 24 channel-status bytes (**inferred** from the
register-for-register match with the data sheet).

| Word | Bits (CS8411 data sheet) |
|---|---|
| status 1 (`0x400`) | 7 channel status differs between subframes, 6 CRC error, 5 channel status changed, 4 slip, 3 error flag, 2:0 buffer position flags. Bits 7:3 latch and clear on read |
| status 2 (`0x404`) | 7:5 received rate (needs a reference clock), 4 confidence, 3 out of lock, 2 coding violation, 1 parity, 0 validity |
| control 1 (`0x408`) | 0 run (0 holds reset), 3:2 buffer mode, 4 channel-status subframe, 5 `0x400` and `0x404` become the two interrupt-enable registers, 6 rate counter enable, 7 frame sync from the PLL |
| control 2 (`0x40c`) | 0 clock edge, 1 serial port master, 3:2 frame sync format, 6:4 serial data format, 7 repeat last sample on error |

The control and interrupt-enable registers are zero at power-up, so status is visible and no interrupt is enabled (data sheet; **inferred** for
SGI's board). SGI's diagnostics write control 1 `0x01` and control 2 `0xab`, as the driver does. They read status 2 as flags with the meanings
above (**established**).

**AES transmitter (window 1, `0x480` to `0x4fc`): CS8401** (named by the published manual below, **inferred** for the Indy and Indigo2). The
diagnostics give its bits (**established** as SGI's description): control 1 (`0x484`) 2:0 interrupt masks, 6 transparent, 7 block start;
control 2 (`0x488`) 0 run, 1 not muted, 2 channel-status CRC, 4:3 buffer mode, 5 validity, 7:6 master clock ratio; control 3 (`0x48c`) 0 clock
edge, 1 master, 3:2 frame sync format, 6:4 data format. The driver writes `0`, `0x83` and `9`; the diagnostics use `0x87` for control 2 (CRC on).
The status word only tracks the buffer position. No CS8401 data sheet is held.

**Codecs: two Crystal CS4216** (the manual below, for the Challenge and Onyx module; **inferred** for the Indy and Indigo2). The second control
word of each codec, indirect `0x1408` and `0x1508`, has the layout of the CS4216's control bits, so these data-sheet values apply
(**inferred**; the step sizes agree with the diagnostics' own comments):

- output attenuation: 1.5 dB per step, 0 none, 31 = -46.5 dB; mute bit 10;
- input gain: 1.5 dB per step, 0 none, 15 = +22.5 dB;
- input select: 0 is the codec's first input pair, 1 (per channel) the second;
- bits 17:16 drive the codec's digital output pins, which the board uses for the microphone preamp: the diagnostic writes select 0 with 3 for
  line 1, select 3 with 3 for line 2, select 3 with 1 for the microphone and select 3 with 0 for the microphone with ten times the gain
  (**established** as what it writes; what each pin switches is **inferred** from those names).

The header also names codec status fields (error in bits 31:28, revision 27:24, data valid 3, left clip 2, right clip 1), but no shipped
software reads them and no source says which register holds them (**unknown**; the HAL2 specification would settle it).

**Headphone volume (window 2): an 8-bit multiplying DAC** per channel ("MDAC" in the diagnostics), right at `0x800`, left at `0x804`. It reads
back what was written (**established**, a diagnostic writes 0 to 254 and compares). The driver keeps the value in 0 to 255, ramps to a new value
in small steps, ramps to 0 to mute, and converts to decibels with a table of log10 of the value (`kdsp_di.o` `.data 0xec0`), so it treats the
gain as proportional to the value (**inferred** for the part). The IP22 driver also steps it, by about a quarter each time, for the front-panel
volume buttons.

## Clocks and sample rates

- **Master clocks.** Two crystal masters, **44100 Hz** and **48000 Hz** (established: the driver's two internal-clock resources, `Crystal441Mclk` and `Crystal48Mclk`, carry those rates,
  and `kdsp_441xtal_rate_range` and `kdsp_48xtal_rate_range` are the single values 44100 and 48000). A third master is the clock recovered by the AES receiver (the driver's
  `kdsp_aes_rate_range` holds 32000 to 48000, then a second pair 3900 to 12100 whose meaning was not traced). The master is selected per generator by `bres_c1`: 0 is 48 kHz, 1 is 44.1 kHz, 2 is the AES clock.
- **Rate generators.** Three Bresenham generators (`bres_c2`, 16-bit increment in the low word, modulus control in the high word). Established:
  `rate = master * increment / modulus`, with the high word written as `(increment - modulus - 1) & 0xffff`. The kernel driver reduces rate over master to two numbers of at most `0xffff`
  and caps the rate at the master. Linux fixes the increment at 4. The diagnostics' own rate list is a check of the formula:

  | Master | Increment | Modulus | High word | Rate |
  |---|---|---|---|---|
  | 48000 | 4 | 4 | `0xffff` | 48000 |
  | 48000 | 4 | 6 | `0xfffd` | 32000 |
  | 48000 | 4 | 12 | `0xfff7` | 16000 |
  | 48000 | 4 | 24 | `0xffeb` | 8000 |
  | 48000 | 1 | 4 | `0xfffc` | 12000 (the standalone test's rate) |
  | 44100 | 4 | 4 | `0xffff` | 44100 |
  | 44100 | 4 | 8 | `0xfffb` | 22050 |
  | 44100 | 4 | 16 | `0xfff3` | 11025 |
  | 44100 or 48000 | 1 | 1 | `0xffff` | the master rate (PROM) |

  Linux picks the 44.1 kHz master when `44100 % rate < 48000 % rate` and the 48 kHz master otherwise, so it gets 11025, 22050 and 44100 exactly and 8000, 16000, 24000 and 48000 exactly;
  other rates are approximated by the integer modulus (32000 picks the 44.1 kHz master, modulus 5, and plays at 35280; a 48 kHz master with modulus 6 would be exact). NetBSD hard-codes increment 4 and modulus 4 and so plays only 44100 and 48000. The smallest rate the two 16-bit fields allow is the master
  divided by 65535 (**inferred**; no source tries it). The generator numbered 1 to 3 is the software's choice of which codec uses it: the kernel driver gives the DAC generator 2, the ADC generator 1 and the AES
  transmitter generator 3, Linux the DAC generator 1 and the ADC generator 2.
- **Changing a rate.** The kernel driver first writes increment 0 and modulus control `0xffff` (stopping the generator), then the master select, then the new pair. Established.
  The diagnostics write the pair alone when only the divisor changes.
- **Unix timer** (indirect `0x3104`, four data words): a running clock of microseconds (word 0 and bits 3:0 of word 1, 0 to 999999), tenths
  (bits 7:4 of word 1) and seconds (words 2 and 3). A write loads it; `isr` bit 1 stays set until the load takes effect, and reads return the
  advancing time (**established**, the two timer diagnostics). Port timestamps use the same layout (**inferred**). `a2_dd.o` never names the
  register (**established**, whole listing searched).
- **Port timestamps.** Bit 5 of a port's control word turns them on, bit 6 picks the second format, bit 7 sign-extends received samples
  (bits 5 and 6 **established**, diagnostics; the names, and bit 7, from Linux).

## Interrupts

- **Source.** The channel raises the shared HPC3 DMA interrupt when it finishes a descriptor whose `xie` bit is set (**established**, HPC3 specification section 2.2: for a transmit channel
  once the last byte of the buffer is in the FIFO, or at the last byte on the device if `eox` is also set). That interrupt is local-1 status bit 4 (mask `0x10`) of the INT2 or INT3.
- **Clearing.** Reading the channel's control register returns the interrupt flag in bit 0 and **clears it** (specification section 3.4: "cleared after read"; the Linux and NetBSD
  handlers do exactly that). **Established** (HPC3 specification section 3.4 for the clear on read). Reading `intstat` has no effect. The chip's `intstat` cannot be read whole: bits 4:0 at one offset and bits 9:5 at the other (specification
  bug note, handled the same way by the IRIX interrupt dispatcher `hpcdma_intr`). The line is shared
  by all non-Ethernet channels and each channel's flag clears on its control-register read, so it stays up while any channel's flag is set and
  rises again at the next `xie` completion (**inferred**, specification sections 2.2 and 3.4).
- **The shipped driver takes none.** `a2_dd.o` imports no interrupt-registration routine and `hal2_init_descriptor` clears `xie` in every descriptor it builds (established). It keeps a pointer
  to each channel's buffer-pointer and descriptor-pointer pair and its update routine reads the first (**inferred**: the driver's framework, `kdsp`, was not read), so progress is polled. Linux and NetBSD use the interrupt, with `xie` on every 1 KiB block (Linux) or on the descriptor that ends each interrupt block (NetBSD) and a shared handler that tests the channel's control word.
- **The chip's own interrupt.** None is known: HAL2 has no interrupt-enable or status register in any source.

## DMA byte order with a little-endian CPU

On a big-endian CPU, the only case any shipped software runs, samples reach memory and leave it as the 32-bit words described in
[Sample words](#sample-words-and-what-moves-them), in the CPU's own byte order. The driver sets the HPC3 channel big-endian, writes 0 to HAL2's
endian register and builds big-endian descriptors (**established**); it has no software swap and no little-endian branch. For a little-endian CPU
the order is **unknown**.

1. HPC3 chooses a byte order per DMA channel (`pbus_ctrl` bit 1: 1 little, 0 big) and one global bit for descriptors (`misc` bit 1). See
   [HPC3 byte order](../hpc3/byte-order.md), rows 5 to 7. **Established.**
2. The driver, PROM, diagnostics, Linux and NetBSD all run big-endian and write the channel bit 0 and the descriptor bit 0. **Established.**
3. HAL2 has its own endian bit for each port (`dma_end`, indirect `0x9108`, bit 3 codec output, bit 4 codec input). The IRIX loopback
   diagnostic asks for "little" by writing `0x18` and leaves the HPC3 channel big; NetBSD sets bit 3 for a little-endian sample format, a branch
   that has never run. **Established** as to who writes what. The diagnostic loops input to output through the same buffer, so it does not show
   what the bit does to the bytes. A halfword swap within each PBUS transfer is **inferred**.
4. A little-endian host needs `misc.des_endian` = 1 or pre-swapped descriptors, and then either the channel's `little` bit or HAL2's port bit
   (**inferred**). Which of the two, and whether they swap bytes within a halfword or the two halfwords of a sample word, would be settled by the
   HAL2 specification or by playing an asymmetric ramp from a little-endian CPU on an Indy or Indigo2.
5. Receive, shipped driver: the codec input is PBUS channel 1; `hal2_start_dma` (`.text 0x12c0` to `0x17c4`) builds its control word with
   `receive` set and `little` 0 (`0x15a4` to `0x15d4`), `hal2_init` writes `dma_end` = 0 once (`0xa48` to `0xa68`), and the object never touches
   `misc` (**established**, IP22 object).

## Recording, stopping and the volume ranges

From the public HPC3 specification and the Linux and NetBSD drivers. Labels as above; the rating is the manual-page one
(established unless stated).

- **Stop and flush on a receive channel (established, HPC3 specification section 2.2, printed pp. 7 and 8).** Clearing
  `ch_act` makes the channel inactive and "effectively aborts" the operation: nothing is flushed. The `flush` bit is the
  graceful stop for a receive channel: HPC3 stops taking data from the device, writes the bytes still in the channel's FIFO to
  memory through the descriptor chain (continuing to following descriptors if the current buffer fills and `eox` is clear), and
  then deactivates the channel; descriptor interrupts still fire. Linux's `hal2_stop_adc` writes only `ch_act_ld` with
  `ch_act` clear, which is the abort form, so nothing is flushed on Linux's stop. The IRIX driver's `hal2_stop_dma` never touches the channel control register, so it
  neither clears `ch_act` nor sets `flush` (established, whole routine read). It clears the device's running flag, shortens the byte count of the current descriptor
  to the position reached and points that descriptor's next-pointer at one of two spare end-of-chain descriptors that `hal2_init` built over a 16-byte buffer, then zeroes the
  ring buffer. A PBUS channel clears `ch_act` itself after an `eox` descriptor: the diagnostics wait for exactly that in both
  directions, and so does the PROM (**established** as software expects it).
- **When the buffer pointer moves (unknown for PBUS).** The specification gives the GIO64 trigger rule (a receive channel
  asks for the bus when the FIFO holds at least `highwater` bytes, or when the space left in the current buffer is below the
  FIFO's byte count) and says the Ethernet receive count is written back only after a packet's last byte is in memory. It does
  not say when the current buffer pointer of a PBUS channel advances relative to the stores. Reading it needs an idle
  HPC3 (section 5.3 of the specification). Routes tried: the specification, Linux and NetBSD. Linux's playback and capture
  position callbacks read the pointer back (`pbdma_bptr` in `hal2.c`) and NetBSD's `haltwo.c` does not; neither says when it
  advances.
- **Channel endian semantics (established, specification section 1.4).** A channel's `little` bit changes "the GIO64 DMA
  data transfer and the packing or unpacking of data between the device and the fifo", using the 64-bit byte numbering of
  the section (big endian: byte 0 on bits 63:56; little endian: byte 0 on bits 7:0). It does not describe a 16-bit
  PBUS device's lane order beyond that, so what HAL2 sees for `little` = 1 is still the open point above.
- **Values software uses.** Linux mutes a codec output with both attenuations at 31 and the mute bit, writes the input control word as zero
  at start, and calls that input "Mic Capture". SGI's diagnostic calls select 0 "line 1" and uses select 3 for the microphone
  ([The parts behind HAL2](#the-parts-behind-hal2)); follow the diagnostic. The driver writes `0x1408` with both select bits set and `0x1508`
  with both clear or both set according to the chosen input.
- **Headphone volume** (window 2). The boot PROM writes the NVRAM `volume` value to both words every time it plays a tune, and writes nothing
  when it is 0 ([boot-chime.md](../../platforms/ip22/boot-chime.md)); factory default 80, a live capture shows 128
  ([prom-environment.md](../../software/firmware/ip22/prom-environment.md)). NetBSD writes 0 at attach. **Established.**

## Not settled

- Reset values and the state of `dma_end`, `dma_drv` and the generators before any software runs ([Reset values](#reset-values)).
- Which `cfgdma` word the chip needs and what `ds_16` does to HAL2's data path.
- The byte order for a little-endian CPU.
- When a PBUS channel's buffer pointer advances (read it on an idle HPC3; specification section 5.3).
- What the synth block does and whether any board has the part (a 3-bit control field is all software exercises).
- Which codec the Indy and Indigo2 modules carry, and whether they differ beyond the revision: a board schematic or photograph of each would
  settle it.

## What the published manual adds

*Audio/Serial Option User's Guide*, document 007-2645-001 (1995), pp. 3, 9-13 and 40-41, describes an audio module built around HAL2 for Challenge and Onyx
systems, whose audio the manual calls "functionally equivalent" to the Indigo2's and Indy's. It is a published hardware description, so these are
**established** for that module and **inferred** for the Indy and Indigo2 modules (same chip, parts not named for those boards):

- HAL2 is a 1 micron, 28K-gate CMOS gate array holding the data path and control logic between the PBUS and the audio devices.
- Two Crystal CS4216 stereo codecs (A and B; 16-bit 64x-oversampling delta-sigma converters with programmable input gain and input switching), a CS8401
  AES3 transmitter and a CS8411 AES3 receiver, a headphone gain circuit, a microphone input circuit and a four-channel-mode relay. The devices attach
  to HAL2 over three-wire serial interfaces.
- In two-channel mode codec A's DAC is the analog output and codec B's ADC the analog input (line or microphone, by software). In four-channel mode both
  codecs run at one rate, codec A's ADC takes the line input, codec B's ADC the microphone input, and codec B's DAC drives the headphone jack at line level.
- Three independent clock generators (AES out, analog in, analog out), each choosing among a 44.1 kHz master, a 48 kHz master and the clock recovered by the AES
  receiver, and scaling it by a rational fraction (Bresenham's algorithm). Each audio device has its own DMA channel and clock generator.
- Serial digital: up to 24-bit samples; input rates 30 to 50 kHz, the rate carried in the stream and usable as the clock source for analog in, analog out
  and digital out; output rates 32, 44.1 and 48 kHz (or the input rate) and divisors of them.

It gives no register, reset, interrupt or error behaviour.

## Sources

HPC3 Chip Specification rev 1.4 (22 January 1993); IRIX 6.5 base set `a2_dd.o` (IP22), `kdsp.a` (IP22, `kdsp_di.o`); IP22 PROM 5.3 Rev E; public IRIX 6.5.7 source files named above, including the IP22 audio diagnostics; Crystal CS4216 (DS83F2) and CS8411/CS8412 (DS61PP4) data sheets;
Linux `sound/mips/hal2.c`, `hal2.h`, `arch/mips/include/asm/sgi/hpc3.h` (`db2ddb871435`); NetBSD `haltwo.c`, `haltworeg.h`, `hpcreg.h` (`07004b2a9dac`).
Read: `a2_dd.o` routines `hal2_probe`, `hal2_init`, `hal2_start_dma`, `hal2_stop_dma`, `hal2_configure_dma`, `hal2_configure_pio`, `hal2_write_dma_config`,
`hal2_write_clockgen`, `hal2_calculate_rate_frac`, `hal2_create_mclks`, `hal2_create_clockgen`, `hal2_init_descriptor`, `hal2_init_aesrx` and `hal2_init_aestx` in full; the codec gain and subcode routines and the
interface-parameter routines were read by their register stores only.

## Reset values

**Unknown** for every HAL2 register. Only the AES receiver behind window 1 has a published power-up state: its control and interrupt-enable
registers are zero (CS8411 data sheet; **inferred** for SGI's board). The shipped IRIX kernel driver does not assert reset before its first write; it
writes `isr` = `0x18` directly, while Linux and the diagnostics assert reset first (Linux writes 0 then `0x18`; the diagnostics write 0, wait 990 microseconds, write `0x18`, wait 70). A model must
therefore not depend on a state before the first write. Settled by the HAL2 specification (not held) or by a hardware read
before any write (needs the owner's approval; no Indy or Indigo2 audio module is owned).

## Error behaviour

- **Established** (HPC3 spec pp. 26-27): HAL2's FIFOs overflowing or underflowing because the PBUS did not serve them in time is, by the
  specification's own definition, a failure; the specification's worst-case analysis has the least significant audio channel
  ready about 32 microseconds after the start of the analysis, before the next request at 40, at a 25 MHz GIO clock.
- **Established** (kernel driver, PROM, diagnostics): software polls the busy bit of `isr` after each indirect access with no timeout in the kernel
  driver. If the AES receiver probe does not read back what it wrote (`1` and `0xab` to its two control words), the driver prints that the receiver is not responding
  and fails. Bit 15 of `rev` set means no audio module and the driver and PROM stop.
- **Unknown**: what HAL2 does on an underrun or overrun (silence, repeat or noise), whether any status bit records it (no register in any source does). The AES receiver reports its own errors in its status words
  ([The parts behind HAL2](#the-parts-behind-hal2)); a field diagnostic fails on any of bits 4:0 of status 2 and requires 10000 reads to match.
  The driver reads neither word. Settled by the HAL2 specification or a play test that starves a channel, on hardware.

## Timing and ordering

- **Established** (kernel driver, Linux, NetBSD): an indirect register write is data registers first, then the address; software waits for
  `isr` bit 0 to clear before touching the data registers again. A rate change writes increment 0 and modulus `0xffff` first, then the master
  select, then the new pair ([Clocks and sample rates](#clocks-and-sample-rates)). A reset sequence has the delays above.
- **Established** (HPC3 spec pp. 26-31, a design analysis, not a measurement): the specification gives the audio sample period as 20 microseconds at 48 kHz (the exact period is 1/48000 s, 20.8 microseconds, so the specification's figure is rounded down); the four
  channels carry samples of 8, 16, 16 and 24 bytes; HAL2 holds one sample on the host side, moves it to the device side and requests PBUS
  service about once per period, so HPC3 has about one period to respond. PIO to a PBUS device is limited to 480 nanoseconds so it cannot
  starve DMA, and PBUS PIO and DMA alternate. The specification says PROM and battery-RAM PIO shall not happen while audio runs in real time.
- **Unknown**: when a PBUS channel's buffer pointer advances relative to the stores (see [Not settled](#not-settled)).

## Revision differences

- **Inferred**: `hinv` prints `A2 revision 4.1.0` on Indy captures and `1.1.0` on Indigo2 captures (`rev` reads `0x4010` and `0x1010`); the board
  value is bits 14:12 and the chip major and minor are bits 7:4 and 3:0 ([Where it sits](#where-it-sits)). The diagnostics accept board values 0, 1 and 4
  and major revision 1.
- **Inferred**: the IP26 and IP28 `a2_dd.o` objects program HAL2 the same way as the IP22 one. They hold the same routines apart from
  `hal2_volumectrl` (IP22 only), make the same calls plus physical-address conversion for the buffers, and their constants differ only in
  structure offsets, a 16 KiB page and 64-bit address forming (compared routine by routine by constants and call lists, not instruction by
  instruction).
- **Unknown**: what differs between the Indy and Indigo2 audio modules beyond the revision.

## Software expectations

- **IRIX kernel driver** (read in full for the routines named in [Sources](#sources); established): no interrupts (it clears `xie` in every
  descriptor and polls), the shipped `cfgdma` word `0x08248844`, the shipped PIO words, big-endian on every layer, port enable `0x1e`, PBUS drive
  `0xf`, relay 1. The start-up order is in [Indirect registers](#indirect-registers).
- **PROM**: starts the AES transmitter early, then plays its tune through the AES transmitter and codec A ([boot-chime.md](../../platforms/ip22/boot-chime.md)), with the same `cfgdma` word (channels 1 to 4) and PIO words.
- **Linux and NetBSD**: use the interrupt, a four-sample FIFO per direction, and the word `0x8208844`
  ([HPC3 PBUS configuration](#hpc3-pbus-configuration)). Neither has run from a little-endian CPU.

## Sample formats and arithmetic

Sample words and frames are in [Sample words](#sample-words-and-what-moves-them); attenuation, gain and volume steps in
[The parts behind HAL2](#the-parts-behind-hal2); rates in [Clocks and sample rates](#clocks-and-sample-rates). The codecs are 16-bit and the AES
paths carry up to 24 bits (**established** for the Audio/Serial Option module, **inferred** for the Indy and Indigo2).

## Errata and driver workarounds

- Established as to who writes what: Linux's comment says to ignore the specification's `cfgdma` word and use `0x8208844`, which differs from the
  specification and the shipped code in one bit (`ds_16`); NetBSD copies it. What the chip needs is unknown ([HPC3 PBUS configuration](#hpc3-pbus-configuration)).
- **Established** (HPC3 spec pp. 37 and 59): the HPC3 DMA interrupt status reads in two pieces, which the IRIX interrupt dispatcher handles; the
  PBUS FIFO RAM write address is misaligned relative to the read address ([HPC3 errata](../hpc3/README.md#errata-and-driver-workarounds)).
- Linux's receive stop writes only the load-enable bit with `ch_act` clear, which aborts without flushing ([Recording, stopping and the volume
  ranges](#recording-stopping-and-the-volume-ranges)).
- No HAL2-specific erratum is held. A HAL2 specification or an SGI service note would settle it.

## Board wiring

- **Established** ([Where it sits](#where-it-sits)): HAL2 is on PBUS PIO windows 0 to 3 of the first HPC3 (`0x1fbd8000` plus `0x400` each) and uses PBUS DMA
  channels 0 to 3. The kernel driver puts codec output on 0, codec input on 1 and the AES receiver on 2 (the driver's device table and its write of 2 to the receiver's DMA control).
  The AES transmitter is on 3 in the kernel driver (`aestx_c` = `0x21b`) and on 2 in the PROM (`0x10a`, [registers.md](registers.md#register-aestx_c)),
  which also puts codec A on 1: software picks each port's channel in its control word (**inferred** from these values and Linux). Its interrupt is the shared
  HPC3 DMA line, local 1 bit 4 of INT2 or INT3.
- **Inferred**: the relay pin (`relay_c`, written 1 by every driver) is the four-channel-mode switching relay. The manual (below) describes that relay
  for the Audio/Serial Option module and gives no register for it, so the mapping is this page's reading for all three modules. In four-channel mode
  the relay routes codec B's output to the headphone jack at line level and lets the microphone jack carry line-level input. Every driver writes 1,
  and SGI's diagnostic calls that headphone mode (**established**).
- The audio module is on the Indy and Indigo2 boards; a server board with no module reads `rev` = `0xffff` (inferred, a diagnostic comment). The
  converters and AES chips behind HAL2 are in [The parts behind HAL2](#the-parts-behind-hal2); the Indy and Indigo2 board schematic is not held.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register file](registers.md#registers) and [HPC3 registers it uses](registers-extra.md#registers) |
| reset values | Unknown: no source gives any HAL2 register's reset value; would be settled by the HAL2 specification or a hardware read before any write ([details](#reset-values)) |
| bring-up sequence | [Indirect registers](#indirect-registers) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [HPC3 PBUS configuration](#hpc3-pbus-configuration) |
| byte order | [DMA byte order with a little-endian CPU](#dma-byte-order-with-a-little-endian-cpu) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Sample formats and arithmetic](#sample-formats-and-arithmetic) |
| algorithms | [Clocks and sample rates](#clocks-and-sample-rates) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d222b9e9126a on 2026-12-28, with no QEMU model to compare (none exists for HAL2). Remaining gaps need the HAL2 specification, a board
schematic or hardware: reset values and what `isr` reset clears; HAL2's behaviour with `ds_16` 0, with `little` or `dma_end` set, and on
underrun or overrun; when the buffer pointer advances; how long `isr` stays busy and what a write during that time does; unlisted window
offsets; where the codec status fields are read; the synth block; which codec the Indy and Indigo2 carry. Software gaps closed in this pass:
sample word format and framing, part register bits, attenuation and gain steps, input select and microphone control, headphone volume range,
timer and timestamps, channel stop, the IP26 and IP28 drivers.
