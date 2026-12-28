# mace_video_out

MACE video output channel registers and the chip-level hardware configuration word (`VHW_CFG`, with the revision code).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video output and genlock channel, the analog video encoder feed, the digital camera (O2Cam, "moosecam" in the specification) and D1 video path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [MACE video: capture, playback and framelock](mace-video.md)
- [What IRIX programs on the video channels](../mace_video_in/irix-capture.md)

## Behaviour checklist

The output channel, the chip-level configuration register and the facts shared with the two input channels are all on [the MACE video page](mace-video.md); answers there apply to both directions unless a row says otherwise.

| Section | Answer |
|---|---|
| register map | [Registers](mace-video.md#registers), [registers.md](registers.md) |
| reset values | [Reset values](mace-video.md#reset-values) |
| bring-up sequence | [Bring-up sequence](mace-video.md#bring-up-sequence) |
| interrupts | [Interrupts and status](mace-video.md#interrupts-and-status) |
| DMA and descriptor formats | [DMA and descriptor formats](mace-video.md#dma-and-descriptor-formats) |
| byte order | [Byte order](mace-video.md#byte-order) |
| error behaviour | [Error behaviour](mace-video.md#error-behaviour) |
| timing and ordering | [Timing and ordering](mace-video.md#timing-and-ordering) |
| revision differences | [Revision differences and the hinv video version](mace-video.md#revision-differences-and-the-hinv-video-version) |
| software expectations | [Driver access](mace-video.md#driver-access) |
| pixel formats and arithmetic | [Pixel and buffer formats](mace-video.md#pixel-and-buffer-formats) |
| algorithms | [Filtering and conversion](mace-video.md#filtering-and-conversion) |
| errata and driver workarounds | [Agreement and conflicts](mace-video.md#agreement-and-conflicts-with-what-this-repository-already-holds) |
| board wiring | [Ports and routing](mace-video.md#ports-and-routing), [External connections and signal polarity](mace-video.md#external-connections-and-signal-polarity) |

Checklist: complete

## Cold read

Last read at 259d84ed153c on 2026-12-28, against QEMU `sgi-origami` b9ee65669ee1 (`hw/mips/sgi/mace-video.c` and the video section of `docs/system/mips/sgi/hardware/mace.rst`). The gaps a model writer could close from documents or software are answered on [the video page](mace-video.md); none that changes device behaviour is left open there.

Hardware-only gaps, each with what would settle it on the video page or [IRIX capture](../mace_video_in/irix-capture.md):

- reset values other than control, status and the configuration enables
- silicon behaviour for a narrow or undefined access, a 32-bit access to half a time stamp pair, and a configuration write while DMA is enabled
- which field MSC bit 0 and the D1 field ID name, and the descriptor and time stamp races at a field boundary
- FIFO depth, error recovery, and what is transferred after a clip or raster overrun
- filter taps, phase and line ends, the last scaled line and its rounding, the dither scaling, and widening between 1-, 5- and 8-bit components
- the alpha byte of captured YUVA and ABGR, and alpha stream encoding on D1
- zero or mismatched line widths, a zero or out-of-range genlock delay, and mipmap levels below the ones IRIX reads
- the camera button's polarity and the general-purpose input's re-assertion after a status read

Model approximations and omissions against this page:

- a field's data moves at once when the raster passes its last line, with no FIFO, so cause 7 never occurs
- clip and padding registers are latched at start of field
- the non-square filter is linear interpolation, and the scaler divides by the weights it has and rounds
- 10-bit YUV is carried as eight bits, and capture dither is not applied
- the alpha register supplies the alpha of every format that has one; 1- and 5-bit components are truncated on capture and repeated on playback
- the start-of-field counts are ignored, and the host signal assumes IRIX's values
- the alpha stream, embedded D1 codes and ancillary data, error correction, the general-purpose pins and the audio-sync and framelock outputs are absent
- an `EAV_SAV` of all ones, odd and even rasters of different line width, and a tiled field offset off a 512-byte boundary are not handled as described
- input sources are host files or a test pattern, not D1 streams; only port E is recorded
