# mace_audio

MACE audio block: the codec reset, presence and command registers, and the three stereo DMA channels (one input, two output) with their ring control, read and write pointers and depth. Offsets are from the block base (constant BASE). The codec's own registers are in the [AD1843 page](../ad1843/README.md), the MSC/UST pairs are on the [MACE timer page](../mace_timer/README.md) and the audio interrupt causes are on the [MACE ISA page](../mace_isa/README.md). Channel index 0 is the capture channel, 1 is playback 1 (block 0x40) and 2 is playback 2 (block 0x60).

Also known as: O2 audio controller, MACE audio interface, a3 audio, `mavb`, `sgio2audio`, the ring-buffer audio DMA, audio codec command register, volume button latch.

Source: published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [MACE audio interface and AD1843 codec](mace-audio.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Registers](registers.md#registers) (Reset column, MACE tables 27 to 34); [Bring-up sequence](mace-audio.md#bring-up-sequence) for what software finds |
| bring-up sequence | [Bring-up sequence](mace-audio.md#bring-up-sequence) |
| interrupts | [Interrupts](mace-audio.md#interrupts) |
| DMA and descriptor formats | [DMA rings](mace-audio.md#dma-rings), [Sample words in memory](mace-audio.md#sample-words-in-memory) |
| byte order | [Byte order](mace-audio.md#byte-order) |
| error behaviour | [DMA rings](mace-audio.md#dma-rings) (FIFO underflow and overflow are fatal until channel reset; a full or empty ring is not an error) |
| timing and ordering | [Serial link](mace-audio.md#serial-link), [Reset and startup](mace-audio.md#reset-and-startup), [Time stamps](mace-audio.md#time-stamps) |
| revision differences | Unknown: whether MACE 1.0 audio differs from 2.0 (the 2.0 specification records no audio change); would be settled by a MACE 1.0 specification (none held, Library search found none) or a first-revision O2 register capture - see [Revision differences](mace-audio.md#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations and workarounds](mace-audio.md#software-expectations-and-workarounds), [Bring-up sequence](mace-audio.md#bring-up-sequence) |
| pixel formats and arithmetic | [Sample words in memory](mace-audio.md#sample-words-in-memory) (sample layout and the 24-to-16-bit clip rule; the block has no pixels) |
| algorithms | [PCM formats and law coding](mace-audio.md#pcm-formats-and-law-coding), [Sample rates](mace-audio.md#sample-rates) |
| errata and driver workarounds | [Software expectations and workarounds](mace-audio.md#software-expectations-and-workarounds) |
| board wiring | [Analog routing and levels](mace-audio.md#analog-routing-and-levels), [Codec topology](mace-audio.md#codec-topology) |

Checklist: complete

## Cold read

Last read at bdfe89af4436 on 2026-12-28, against the QEMU model `hw/mips/sgi/mace-audio.c`. What is left needs hardware or
the logic design: what a 32-bit access reads and whether the registers repeat every 128 bytes or 16 KiB; why the
codec-present bit reads 1 before software releases the codec; writes to an engine-owned pointer; MSC with DMA disabled;
the capture FIFO depth, a capture memory error and a partial ADC-valid pair; playback underflow timing; the clip rule on
silicon; the codec's use of register address bits above 4; the DAC gain timeout; command latency, INIT, start-up and
power-down times; companding ties; MACE 1.0 differences; the connector wiring, XCTL pins and external sync input.
Where the model has to choose, the page's sections give what shipped software tolerates. Software gaps closed in this
pass: the narrow Ethernet flush access, the channel labels, the ring base address, the playback word layout, the
volume-bit header conflict and the IRIX mask and time stamp handling.
