# mace_video_in

MACE video input channel registers (two channels, 1 and 2, one register set each).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video capture channels, camera and analog video input, the digital camera (O2Cam, "moosecam" in the specification) and D1 capture path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

What the IRIX driver and library program on these channels, and what they leave at its default, is on [IRIX capture](irix-capture.md).

The notes for both video input channels and the output channel are in [mace_video_out/mace-video.md](../mace_video_out/mace-video.md). The decoder and camera that feed the inputs are set up over I2C, on [O2 media modules](../../platforms/ip32/media-modules.md#module-bring-up-and-control).

## Input channel facts the register file depends on

- The status register clears the causes it returns when read; bit 0 (DMA active) and bit 10 (sync present) are live and stay. A write has no effect (read-only fields; the summary table's "read/write" is taken as a slip). Printed pages 36 and 37.
- In the configuration register bits 0 (channel) and 1 (D1 decoder) are enables, not resets: 1 runs, 0 holds in reset, and the channel powers up in reset. The specification says the channel should be in reset while any other field changes. Printed page 37.
- The alpha registers are defined by the specification (printed page 50, table 19), one copy per field; the IRIX driver writes 0xff to both.
- Reset values: control and status are all zero (section 2.3.5, printed pages 34 and 36). The reset value of every other register is unknown: the specification gives none and no shipped software reads one before writing it; it would be settled by reading an unwritten register on an O2 before the video driver's first write, which needs the repository owner's approval. A model that zero-fills them is making a policy choice.
- The O2 PROM loads both input channels the same way when the `videotiming`, `videoinput`, `videooutput` and `videogenlock` variables are all set and both video chips answer: it writes 0 to control and then to configuration, writes both clip banks, the line width, both alpha registers (0xff) and the field offset, then stores the configuration with its enables set, 0x100e3 for 525 lines or 0x100a3 for 625, with the input source ORed in (established: PROM 4.18, sha256 `11230c35...`, block loader `0x81002534`). On the factory environment it touches neither channel ([A/V set-up](../../software/firmware/ip32/prom-firmware-video-i2c.md#part-2-av-timing-and-the-video-chips-0x810018f0-to-0x81002a48)).

## Behaviour checklist

All behaviour is described once, with the output channel and the shared configuration register, on [the MACE video page](../mace_video_out/mace-video.md); the input-only facts (capture clip, scaling, alpha, loopback sources, sync present) are in its input sections.

| Section | Answer |
|---|---|
| register map | [Registers](../mace_video_out/mace-video.md#registers), [registers.md](registers.md) |
| reset values | [Reset values](../mace_video_out/mace-video.md#reset-values) |
| bring-up sequence | [Bring-up sequence](../mace_video_out/mace-video.md#bring-up-sequence) |
| interrupts | [Interrupts and status](../mace_video_out/mace-video.md#interrupts-and-status) |
| DMA and descriptor formats | [DMA and descriptor formats](../mace_video_out/mace-video.md#dma-and-descriptor-formats) |
| byte order | [Byte order](../mace_video_out/mace-video.md#byte-order) |
| error behaviour | [Error behaviour](../mace_video_out/mace-video.md#error-behaviour) |
| timing and ordering | [Timing and ordering](../mace_video_out/mace-video.md#timing-and-ordering) |
| revision differences | [Revision differences and the hinv video version](../mace_video_out/mace-video.md#revision-differences-and-the-hinv-video-version) |
| software expectations | [Driver access](../mace_video_out/mace-video.md#driver-access) |
| pixel formats and arithmetic | [Pixel and buffer formats](../mace_video_out/mace-video.md#pixel-and-buffer-formats) |
| algorithms | [Filtering and conversion](../mace_video_out/mace-video.md#filtering-and-conversion) |
| errata and driver workarounds | [Agreement and conflicts](../mace_video_out/mace-video.md#agreement-and-conflicts-with-what-this-repository-already-holds) |
| board wiring | [Ports and routing](../mace_video_out/mace-video.md#ports-and-routing), [External connections and signal polarity](../mace_video_out/mace-video.md#external-connections-and-signal-polarity) |

Checklist: complete

## Cold read

Last read at a2c6a60eb48a on 2026-12-28, against this page, the pages it links and QEMU `sgi-origami` 9cdc774dee56 (`hw/mips/sgi/mace-video.c` and the video section of the MACE manual page). The model now maps the channels, takes IRIX's one-store enable and handles every pixel format, the filter, both scalers, tiled and mipmapped buffers. Software gaps closed in this pass: the PROM's bring-up order and which field leads a frame ([first line and field parity](irix-capture.md#first-line-and-field-parity)). No gap an implementer needs is left that shipped software or the specification could answer.

Hardware-only gaps. The linked pages say what would settle each:

- Reset values of every register but control and status, and the channel reset state of the configuration bits other than the enables.
- Silicon behaviour outside what software does: a configuration write while DMA is enabled, narrow or 32-bit accesses, a zero or mismatched line width, a clip past the incoming line or field, a filter count one below even.
- Pixels: the filter's taps and phase, the last scaled line's weight and the rounding, chroma at the line ends, the dither scaling, how alpha becomes one bit, whether ABGR32 and YUVA take the alpha register.
- DMA: FIFO depth and recovery after an error, what a partly used tile holds, whether a 2 by 1 mipmap level is written, how an address below `0x40000000` reaches RAM.
- Fields: which D1 field ID value is odd, whether the O2Cam alternates parity, whether MSC bit 0 names the field starting or ending, whether enabling DMA copies a queued descriptor.
- The general-purpose input: whether its cause returns after a status read while the pin is active, and the camera button's polarity.
- Loopback with inconsistent input and output timing.

Where the model differs from these pages (model work, not open questions):

- The start-of-field count is ignored. A field starts on the raster's first line and the fed picture sits where IRIX's default clips begin.
- Mipmap levels are averaged after conversion to RGB. The specification filters in YUV and puts mipmap generation before colour conversion (printed pages 13 and 21).
- The dither bit is logged and ignored.
- There is no FIFO, so cause 7 is never raised, and nothing drives the general-purpose input, so status bit 9 is never set.
