# Creative EMU10K2 audio controller, PCI 1102:0004 (IP35 build driver `emu_dd.o`)

Also known as: Sound Blaster Audigy (the Creative card), Audigy, the "Iris Audio Processor: version EMU" in hinv, the Audigy audio function seen beside the Audigy FireWire and game-port functions on Fuel, Tezro, Origin 300, Origin 350 and Onyx 350.

Mode: **no-spec**. No Creative datasheet is held; the register roles are the public Linux driver's, and what the IRIX driver does with them is read from the object as the sections below record.

- **Established.** `emu_init` (`0x0`) in `IP35/usr/cpu/sysgen/IP35boot/emu_dd.o` (SHA-256
  `621698b1da9928b6262022021e17d53d4a86b50e3f637ca6c5f8d4b422d817b4`) registers PCI vendor `0x1102` (4354) and device `0x0004`
  with no flags. `1102:0004` is the Sound Blaster Audigy in the public PCI ID list. The driver exists in the IP35 build and
  not in the IP27, IP30 or IP32 builds. Its object is linked into the IP35 kernel (the string `emu_dd: could not allocate memory
  for subsystem` is in the linked kernel).
- **Established.** `emu_attach` (`0x30`) maps window space 8, 32 bytes, flag word 8192, sets config byte `0x0d` to all ones, sets PCI priority
  1. 32 bytes is the public Audigy's I/O port block size.
- **Established (code read in full).** `emu_ac97_write` (`0x33e0`) tests bit 7 of the byte at register `0x1e` once (CPU address `+0x1d`; no loop). When the bit is set it stores the codec register number as a halfword to the address register at `0x1e` (CPU address `+0x1c`) and the value as one byte to the low byte of the data register at `0x1c` (CPU address `+0x1f`), and then waits 25 microseconds; the byte store is in the delay slot of the wait call, so it precedes the wait. When the bit is clear it prints a level 1 message and returns `0xffff` without writing. The high byte of the data register is never written by this routine, so a value above `0xff` loses its high byte: `0x0808` reaches the register as `0x08`, `0x8040` as `0x40` and `0x0200` as `0x00`. Whether the part completes the codec write from the byte store alone, or latches the earlier high byte, is unknown; an AC'97 register read-back or a trace of the data register on a real card would settle it. `emu_ac97_read` (`0x3380`) has the same ready test (same failure message and `0xffff` result), stores the register number as a halfword to `0x1e` and returns a halfword load of `0x1c` (CPU address `+0x1e`) with no wait. Callers (IP35 `emu_dd.o`, all in the same object): `emu_create_subsys` writes register `0x00` (reset) with 0, `0x18` (PCM output volume) with `0x0808`, `0x1a` (record select) with 0, `0x0e` (microphone volume) with `0x8040`, `0x1c` (record gain) with 0 and `0x20` (general purpose) with `0x0200`, in that order, once at attach; `emu_set_ac97_analog_gain` writes `0x1c` and `0x02` (master volume); `emu_ac97_mute` reads register `0x02` and writes it back with bit 15 (mute) set, or cleared when called with 0 (bit 15 is in the high byte that the write routine does not store, see above), then records the flag in the subsystem record; `emu_set_device_params` rewrites `0x1a` with the left and right record-source fields (bits 10:8 and 2:0). The register numbers follow the AC'97 2.x register map (established, reading of the object). The debug dump strings name a STAC97 codec's GPIO register, an AC'97 register
  link-down message, analog input and output, record select, record gain and record mic gain registers, and "voice"
  routines (`emu_voice_*`, `emu_init_efx`, `emu_wrefx`) that load an effects program.
- **Inferred.** The part is the EMU10K2 of the Audigy. The hinv string for it is `Iris Audio Processor: version EMU revision %02X, number %d`,
  with revision the PCI revision byte plus `0xa0` (established: `emu_create_subsys` `0x2f0`). Published hinv captures show it on Fuel, Tezro,
  Origin 300, Origin 350 and Onyx 350 with the Audigy FireWire and game-port functions beside it: an add-in Creative card, not the Tezro tower's
  onboard audio, and absent from IRIX 6.5.22. Detail and sources: [software/kernel/audio-drivers.md](../../software/kernel/audio-drivers.md).
- **Established (code read in full: `emu_init_device`, `emu_start_dma`, `emu_voice_setup`, `emu_memalloc`, `emu_init_efx`, `emu_error_handler`).** The driver programs the Audigy-family register layout of the public Linux `emu10k1` driver, including the Audigy-only effects send and microcode registers and the second indexed set; the sections below give the detail. The roles are the Linux driver's names, so they are established, not a datasheet.
- **Unknown.** The SGI product that carries the card and its subsystem ID (see the board wiring row of the checklist), and the board's PCI interrupt pin. The driver reads no subsystem ID and connects no interrupt.

## Register map

Established (public Linux `emu10k1` driver, Linux commit `db2ddb871435`, `include/sound/emu10k1.h`; the same port block that the IRIX access shape above matches). The 32-byte I/O window (PCI base address 0) holds a pointer/data pair that reaches a much larger indexed register set (voice, effects and capture registers), plus a few direct registers:

| Offset | Register | Role |
|---|---|---|
| `0x00` | PTR | index into the indexed register set (with a channel number) |
| `0x04` | DATA | data for the indexed register |
| `0x08` | IPR | pending interrupt bits |
| `0x0c` | INTE | interrupt enable bits |
| `0x10` | WC | wall clock counter |
| `0x14` | HCFG | hardware configuration (audio enable, auto-mute, joystick enable) |
| `0x18` | A_IOCFG | Audigy GPIO and I/O configuration (the register the IRIX driver reads and modifies, below) |
| `0x1a` | TIMER | timer terminal count |
| `0x1c` | AC97DATA | 16-bit data for the AC'97 codec access |
| `0x1e` | AC97ADDRESS | 7-bit codec register address; bit 7 reads the codec ready line |
| `0x20`, `0x24`, `0x28`, `0x2c` | PTR2, DATA2, IPR2, INTE2 | the second indexed set, which the Linux header calls the P16V chip and says is available only on the Audigy 2 and Audigy 4 (header comment, `include/sound/emu10k1.h` at `db2ddb871435`) |

The IRIX `emu_ac97_write` shape agrees with `0x1c`, `0x1e` and the ready bit (established, code read above). The indexed register set of the Audigy is in the Linux header and is not copied here.

What the IRIX driver (`emu_init_device` `0x1e98`, `emu_voice_*`, `emu_start_dma`) touches (**established**, code read; names are Linux's):

- Direct registers: PTR (`0x00`) and DATA (`0x04`) for every indexed access, written as one word with the register number in bits 27:16 and the voice number in bits 5:0; HCFG (`0x14`); INTE (`0x0c`), written once; the AC'97 pair at `0x1c` and `0x1e`; and `0x18`, read and written as the Audigy GPIO and I/O configuration register. IPR (`0x08`), WC, TIMER and `0x34` onward are never accessed.
- The second indexed set is used, once, at the end of initialisation: PTR2 (`0x20`) and DATA2 (`0x24`) take register `0x60` (Linux `SRCSel`) with value `0x14` and register `0x6e` (`SRCMULTI_ENABLE`) with value `0xff00ff00`. IPR2, INTE2 (`0x28`, `0x2c`) and the P16V playback and capture engine registers are not touched.
- Audigy-only registers in the first set, which an EMU10K1 does not have: the effects send current amounts (`0x4c` to `0x4f`) and routing registers (`0x7c`, `0x7e`) and send amounts (`0x7d`), the extended hardware control register (`0x76`), and the microcode area at `0x600` (instruction pairs) with the general registers at `0x400`. The first-set registers shared with the EMU10K1 are the per-voice set (`0x00` to `0x1e`), the page table and cache registers (`0x0c`, `0x0d`, `0x40` to `0x4b`), the loop interrupt enables (`0x58`, `0x59`) and stop-on-loop enables (`0x5c`, `0x5d`), the S/PDIF bypass register (`0x5e`) and the S/PDIF channel status registers (`0x54` to `0x56`).
- So the layout is that of an Audigy (PCI revision 3 or 4: hinv shows revision A3 and A4). The driver does not read the revision to choose a path; the `0x14` and HCFG value `0x61` (audio enable plus the two Linux AC3-enable bits, a subset of the Linux Audigy 2 value) and the GPIO register change resemble the Audigy 2 (revision 4) settings in the Linux driver (see Bring-up sequence). Which register meanings hold on a revision 3 part is unknown; would be settled by the Creative register documentation, none held, or a capture from a revision 3 card.

## Reset values

Unknown: no document held gives power-on values for the EMU10K2 (Creative publishes no datasheet); would be settled by a register read before first write on a real card (needs agreement). Established (`emu_init_device` read in full): the IRIX driver writes HCFG first, then the buffer, interrupt-enable and per-voice registers, and relies on no reset value except in three read-modify-write steps whose untouched bits keep whatever value the part has: the extended hardware control register (`0x76`: bits `0xe00` cleared and bit `0x400` set), the GPIO register (`0x18`: `0x44` cleared, `0x40` set) and HCFG bit 0 set. A discarded read of HCFG precedes its first write. The driver also leaves microcode instructions 512 to 1023 and general registers `0x400` to `0x5fe` unwritten ([Effects program](#effects-program)), so their power-on values matter to a real card and are unknown. The Linux driver likewise does not rely on a reset state.

## Bring-up sequence

Established (Linux `snd_emu10k1_init`): write HCFG to lock the sound and tank caches and mute-button enable (audio disabled), clear INTE, clear the capture buffer address and size registers and the per-channel interrupt and stop-on-loop enables, initialise every voice, load the page-table base (PTB) and set each channel's map registers to a silent page, then write HCFG with auto-mute, the joystick enable and, on Audigy 2, audio enable. The IRIX order (**established**, `emu_attach` `0x30` then `emu_create_subsys` `0x258` then `emu_init_device` `0x1e98`, read in full) follows the same steps with these differences: HCFG is written `0x0e` (lock sound cache, lock tank cache, mute-button enable; the same as Linux); the six buffer address and size registers (`0x45` to `0x4b`) are cleared; INTE is written `0x2804` (Linux names: sample-rate-tracker, PCI-error and interval-timer enables), not zero; the loop-interrupt and stop-on-loop enables are cleared; the S/PDIF bypass register is set to 1; each of 64 voices has its register set cleared (volume and filter current and target `0xffff`, loop end `0x10` as in Linux, effects routing `0xd01c0000` where Linux v7.2 writes `0x32100000`, and the Audigy routing words `0x03020100` as in Linux and `0x3f3f3f3f` where Linux writes `0x07060504`, with zero send amounts); the three S/PDIF channel status registers are loaded with `0x02109204`; the extended hardware control bits are changed as above; the second set takes the two writes above; then the page table, tank cache and page maps are set up (DMA section), `HCFG` is written `0x61` (`HCFG_AUDIOENABLE` `0x01` plus `HCFG_AC3ENABLE_CDSPDIF` `0x40` and `HCFG_AC3ENABLE_GPSPDIF` `0x20`, the Linux header's names at `db2ddb871435`), the effects program is loaded (`emu_init_efx`, `0x25a8`), HCFG bit 0 is set again, and the GPIO register changes (`0x44` cleared then `0x40` set: the Linux header's `A_IOCFG_GPOUT0` and `A_IOCFG_DISABLE_ANALOG`, whose comment calls `0x40` the enable on Audigy 2, chip revision 4). The AC'97 mixer was set up earlier, in `emu_create_subsys`: registers `0x00` (reset) `0`, `0x18` `0x0808`, `0x1a` `0`, `0x0e` `0x8040`, `0x1c` `0`, `0x20` `0x0200`. `emu_init_efx` then loads the effects program ([Effects program](#effects-program)).

## Effects program

**Established** (`emu_init_efx` `0x25a8`, `emu_addefxop` `0x2908`, `emu_wrefx` `0x2994`, read in full). `emu_wrefx` writes word `n` of the microcode area through the pointer pair as register `0x600 + n`. An instruction is two words in the Linux Audigy encoding: the first is `X << 12 | Y`, the second `opcode << 24 | R << 12 | A`. Operand codes and opcodes below are the Linux `emu10k1` user header's (`0x00` FX bus, `0x40` external input, `0x60` external output, `0xc0` constants, `0x400` general registers).

The order is:

1. Instructions 0 to 511 get the skip instruction Linux uses as filler (`iSKIP` with R, A, Y = `0xc0` and X = `0xcf`). An Audigy has 1024 instructions; 512 to 1023 are never written.
2. A loop walks registers `0x400` to `0x5ff` writing only the pointer, and one data write of 0 follows it. So only general register `0x5ff` is cleared (a driver slip, `0x25fc` to `0x261c`).
3. `0x53` (Linux `A_DBG`) is written `0x20000`, the single-step bit, which halts the DSP.
4. 21 instructions are written from instruction 16.
5. `0x53` is written 0 and the DSP runs.

| Instructions | Operation | Effect |
|---|---|---|
| 16, 17 | `iACC3` | AC'97 outputs left and right = FX bus 0 and 1 |
| 18, 19 | `iACC3` | GPR0, GPR1 = external inputs `0x0a`, `0x0b` (Linux: the second ADC, left and right) |
| 20 | `iINTERP` | GPR2 = GPR1 + 0.5 x (GPR0 - GPR1), the mono mix |
| 21 to 26 | `iACC3` | external outputs 4, 5 (headphone), 8, 9 (analog front) and 0, 1 (digital front) = GPR0, GPR1 |
| 27 to 30 | `iACC3` | analog centre `0x0a` and centre `0x02` = GPR0 + GPR2; analog LFE `0x0b` and LFE `0x03` = GPR1 + GPR2 |
| 31 to 34 | `iACC3` | analog rear `0x0e`, `0x0f` and digital rear `0x06`, `0x07` = GPR0, GPR1 |
| 35, 36 | `iACC3` | ADC capture `0x16`, `0x17` = AC'97 inputs (external inputs 0 and 1) |

So playback reaches the AC'97 codec only, the second ADC is monitored on every other output, and recording takes the AC'97 input. The roles of the output numbers are Linux's names; what a given card wires to each jack is a board question.

## Interrupts

Established (call list): `emu_dd.o` imports no interrupt allocation or connection call, so the IRIX driver does not take interrupts, and it never reads IPR. It does write INTE once (`0x2804`, see Bring-up sequence), so the part is left with source enables set that nothing services; whether the card then asserts `INTA#` is not known. The public Linux driver enables sources through INTE and reads IPR (established). Which PCI interrupt pin the card uses on an SGI host is unknown; the configuration space of the card was not captured, and the published hinv listings give only vendor and device IDs; would be settled by a configuration-space dump of a card.

## DMA and descriptor formats

Established (Linux driver): the part is a PCI bus master. A page table, whose base is written to PTB, maps 4 KiB pages of host memory for the voice engine; each voice has two map registers (MAPA, MAPB) that point at its pages; capture engines (ADC, effects, microphone) use a base address and a size code (ADCBA, FXBA, MICBA with their size registers). For 32-bit page-table entries the Linux driver sets an expanded-memory bit in HCFG when `address_mode` is 0. IRIX (**established**, `emu_init_device`, `emu_memalloc` `0x308c`, `emu_voice_setup` `0x2fbc`, `emu_start_dma` `0x18ec`, read in full):

- At attach it allocates a 4 KiB page table (512 entries used) and an 8 KiB silent page, takes their bus addresses, writes the page-table bus address to PTB (`0x40`), and fills every entry with `(silent page bus address << 1) | entry index`, the same shifted form the Linux driver uses in its 31-bit address mode. The 64 voices' two map registers (`0x0c`, `0x0d`) are set to the silent page address shifted left one with `0x1fff` ORed in (the Linux 31-bit-mode mask). The tank cache base (`0x41`) and size (`0x44`) are cleared.
- Each stream has a kernel-allocated sample ring buffer. A small allocator hands out runs of 4 KiB pages from a bitmap over the 512 entries, and for each page it overwrites the entry with `((ring buffer bus address + page offset) << 1) | entry index`. What the voices and the record registers then do with these buffers is in [Voices and streams](#voices-and-streams).
- IRIX uses the 31-bit address mode on an Audigy (HCFG bit 18 clear); Linux uses the unshifted 32-bit mode. A page-table entry therefore reaches only bus addresses below 2 GB. The playback buffer, page table and silent page are mapped with `pciio_dmamap_alloc`, the record buffer with `pciio_dmatrans_addr`. **Inferred** (6.5.7 bridge source): the first is the mapped window at `0x40000000`, which fits; the second is the direct window, which only the record base register, a full address, takes.

## Voices and streams

**Established** (`emu_create_device` `0x1438`, `emu_voice_setup` `0x2fbc`, `emu_voice_write` `0x2ca8`, `emu_voice_start` `0x2a8c`, `emu_voice_stop` `0x2bb8`, `emu_voice_invalidate_cache` `0x29b0`, `emu_start_dma` `0x18ec`, `emu_update_dev` `0x1af4`, `postswap` `0x1d40`, `emu_set_rate` `0x930`, read in full). There is one stereo playback stream and one stereo record stream.

Playback uses voices 0 and 1 only, over a 4096-byte buffer of 1024 frames in one page of the table. Samples are interleaved signed 16-bit (left first, **inferred** from the send routing below); the kernel's ring holds 32-bit words and `postswap` takes bits 23:8 of each. Both voices get `CPF` bit 15 (stereo), loop start (`PSST`) at the first frame of the page, loop end (`DSL`) 1024 frames later and current address (`CCCA`) 28 frames after the start, all counted in frames. `CCCA` bits 31:24 are 0 (16-bit, interpolator ROM 0). Both map registers (`MAPA`, `MAPB`) point at the silent page.

The send routing is `0x0c01000d` in `0x7e` (buses `0x0d`, 0, 1, `0x0c` for sends A to D) and `0x3f3f3f3f` in `0x7c`. Voice 0 sends only B, at 255 (`PTRX` low byte), to bus 0; voice 1 sends only C, at 255 (`PSST` top byte), to bus 1. Every other send amount is 0.

Per voice, `emu_voice_write` then sets `CVCF` and `VTFT` to `0xffff`, `Z1` and `Z2` to 0, `ATKHLDV` `0x7f7f`, `DCYSUSM` `0x7f`, `ENVVOL`, `ENVVAL`, `LFOVAL1` and `LFOVAL2` `0x8000`, the other modulation registers 0, and `PEFE` to filter envelope 127 and pitch envelope 0. The cache is then invalidated through `CD0` to `CD3` and `CCR`. `emu_voice_start` writes `IFATN` `0xff00`, `VTFT` and `CVCF` `0xffffffff`, `DCYSUSV` `0x7f7f` (channel-enable bit clear), clears the voice's stop-on-loop bit, writes the pitch target (`PTRX` bits 31:16), on voice 0 also the current pitch (`CPF` bits 31:16), and `IP`. Stop zeroes the pitch target and current pitch, sets `IFATN`, `VTFT` and `CVCF` to `0xffff`, writes `IP` 0 and sets the stop-on-loop bit.

Pitch: the linear value is `(rate << 8) / 375` halved and rounded, so `0x4000` is 48 kHz (the same as Linux `emu10k1_calc_pitch_target`). `IP` is the driver's table-driven base-2 logarithm of `rate x 11185`, shifted right 8, about `0xe000` at 48 kHz with `0x1000` per octave.

Rates are rounded to 8000, 11025, 12000, 16000, 22050, 24000, 32000, 44100 or 48000 Hz. The requested-rate boundaries are 9512, 11512, 14000, 19025, 23025, 28000, 38050 and 46050 Hz.

Playback position is polled: read voice 0 `CCCA` (register `0x08`), take bits 23:0, subtract the loop start and count two samples per frame. A model must advance `CCCA` at the programmed rate and wrap it from loop end to loop start.

Record: `ADCBA` (`0x46`) takes a 4096-byte buffer (2048 samples), `ADCBS` (`0x4a`) is written 0 then 15 (Linux: 4096 bytes), and `ADCCR` (`0x42`) is written 0 and then the rate code ORed with `0x30` (both channels). The rate codes are 0 to 8 for 48000, 44100, 32000, 24000, 22050, 16000, 12000, 11025 and 8000 Hz, as in Linux. The position is register `0x63` (Linux `A_ADCIDX`), read as a byte offset into the buffer. From each 32-bit word the driver takes the low half as the earlier sample and the high half as the next, and widens both to 32 bits shifted left 8. Stopping record only clears a software flag: `ADCBS` and `ADCCR` are left set, so the card goes on writing the buffer.

## Byte order

Established (lane arithmetic from `emu_ac97_write`, above): the CPU is big-endian and the bridge window gives a byte at register offset `n` at CPU address `n ^ 3` and a halfword at `n ^ 2` (the byte at register `+0x1e` is at CPU `+0x1d`, the data register's low byte at `+0x1f`, the halfword at register `0x1e` at `+0x1c`), the same arrangement the [ICE1724 page](../ice1724/README.md#windows-and-byte-lanes) documents. The registers are little-endian PCI registers; that is the Linux driver's assumption (established). All DMA maps ask for `PCIIO_DMA_DATA | PCIIO_WORD_VALUES` (flags `0x2020`), so the bridge byte-swaps within 32-bit words: the card reads the CPU's page-table words and sample words as the same numbers (**inferred** from the flag's meaning in the public `pciio` header).

## Error behaviour

Established (`emu_error_handler` `0x1c0`, registered with the bridge error call from `emu_create_subsys`, read in full): for bridge error types 5, 6, 9 and 10 it prints "DMA Write Error", "DMA Read Error", "PIO Write Error" or "PIO read error" (anything else "Unknown Error Type") with the unit, the code, the mode and the PCI address, and returns a handled status; it touches no device register. The IRIX driver never reads IPR, so it reports no part-level fault. Unknown: the part's own error flags and abort behaviour; the Linux header names a PCI-error interrupt bit (`IPR_PCIERROR` `0x00200000`, enabled by `INTE_PCIERRORENABLE` `0x00000800`), whose behaviour on this card is not known. Would be settled by Creative register documentation, none held, or a deliberate bus error on a real card.

## Timing and ordering

Established (code read): `emu_ac97_write` tests bit 7 of the byte at `0x1e` once before touching the codec, stores the address then the data byte, and waits 25 microseconds (above); `emu_ac97_read` stores the address and reads the data with no wait. The driver never polls a voice or capture register for completion; it reads `CCCA` or `A_ADCIDX` when the audio framework asks for the position (see [Voices and streams](#voices-and-streams)). Established (Linux): the indexed access is always PTR then DATA; the Audigy IR-enable path holds delays of 500 and 100 microseconds between GPIO steps.

## Revision differences

Established: the hinv revision is the PCI revision byte plus `0xa0` (`emu_create_subsys`, above), and published hinv captures read `A3` or `A4` ([captures](../../software/kernel/audio-drivers.md#published-hinv-captures)), so the cards in SGI machines are PCI revision 3 or 4. Established: the IRIX driver runs the same sequence on both and never branches on the revision. The Linux driver changes behaviour by revision and subsystem ID (revision 4 is Audigy 2: different HCFG bits, second indexed set). Unknown: which of those differences the revision 3 part has; would be settled by Creative register documentation, none held.

## Software expectations

The IRIX driver (IP35 build only, absent from IRIX 6.5.22) registers `1102:0004`, maps window space 8 for 32 bytes, sets config byte `0x0d` and PCI priority 1. Detail and sources: [audio drivers](../../software/kernel/audio-drivers.md).

To run it, a model needs:

- the indexed pairs at `0x00`/`0x04` and `0x20`/`0x24`, with registers that read back, in particular `PTRX`, `CPF` and `0x76`;
- `HCFG` and the GPIO register `0x18` reading back what was written;
- the AC'97 ready bit (`0x1e` bit 7) set, and a codec whose register `0x02` reads back;
- voices 0 and 1 fetching through the page table, `CCCA` advancing, and `A_ADCIDX` advancing during record;
- the DSP effect of the fixed program: bus 0 and 1 to the AC'97 output, AC'97 input to the capture buffer. It need not interpret other programs.

It takes no interrupt. `emu_ioctl` (`0xac`) only publishes a hardware-graph name, and open and close do nothing.

## Errata and driver workarounds

No erratum is published. **Established**, against the Linux `snd_emu10k1_init` for an Audigy 2: IRIX writes `HCFG` `0x61` without Linux's auto-mute and joystick bits, writes `SRCMULTI_ENABLE` `0xff00ff00` where Linux writes all ones, leaves `A_IOCFG` bit `0x04` clear (it clears `0x44`, then sets `0x40`) where Linux sets all of `0x44`, and does none of the P16V, IR or card-specific steps.

Driver behaviour a model will see (**established**, code read):

- Only general register `0x5ff` is cleared ([Effects program](#effects-program)).
- The AC'97 high byte is never written, so mute (bit 15) and the left-channel gain and record source in bits 12:8 and 10:8 do not reach the codec.
- Record is not stopped in hardware ([Voices and streams](#voices-and-streams)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: an audio controller with no pixels; sample formats are inside the voice engine and not read |
| algorithms | [Effects program](#effects-program), and the pitch and rate arithmetic in [Voices and streams](#voices-and-streams). Unknown: the voice engine's interpolator ROM coefficients and the curve of the send and volume levels (IRIX uses only 0 and full scale); would be settled by Creative documentation, none held, or measuring a card's output |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Unknown: the card is an add-in Creative board with audio, FireWire and game-port functions (published hinv listings, [audio drivers](../../software/kernel/audio-drivers.md#published-hinv-captures)). No SGI document held names it; SGI sold a "basic" PCI audio card for these hosts, and the Audigy is inferred to be it (same page). Its SGI name, subsystem ID, interrupt pin and connectors are not captured, and hinv prints only vendor and device IDs; would be settled by an SGI price list or option sheet that names the card, or a configuration-space dump of one |

Checklist: complete

## Cold read

Last read at 9f23700a on 2026-12-28. QEMU `sgi-origami` (`470ea4fa985a`) has no model or manual page for this part, so the read was this page against the public Linux driver, as an implementer would take it. It left these page gaps, now closed: the effects program and audio routing, which voices play and what their address fields count, sample format, rates and position reporting, record behaviour, the DMA address limit and what a model has to provide.

Hardware-only gaps, each with its route above: power-on register, general-register and microcode values; whether a byte store to the AC'97 data register completes the write; which revision 4 behaviour a revision 3 part has; the part's PCI error behaviour; interrupt pin and whether the enabled sources assert it; interpolator coefficients and level curves; the card's SGI name, subsystem ID and jack wiring.
