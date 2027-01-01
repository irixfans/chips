# XT-HD against the DM3 contract

Status: **first pass, sampled against the binaries by a second reader.** Tags and labels are as in [attach.md](attach.md). "Same" means the
same window offset and the same use by software; it does not show the same silicon. DM3 offsets and values are from
[the DM3 map](../dm3/registers.toml).

**Verdict.** The XG front end can be shared with the DM3 model. The GIF has the same design (map RAM, status ring, slot
valid and done bits, FPGA loading) but its DMA block and the words after it sit at other offsets, three ring flags differ
and there is no breakout-box link. A shared model needs the GIF offsets and flag bits as parameters.

## XG, map RAM and FPGA loading

| Offset | DM3 name | XT-HD |
|---|---|---|
| `0x0c` | widget_status | same |
| `0x24` | widget_control | same fields; the constant is `0x3200`, DM3's `0x4200` |
| `0x2c` | xg_req_timeout | same |
| `0x34`, `0x3c` | int_dest | same |
| `0x5c` | xg_int_vectors | same, including `0x20100` and which pipe each vector serves |
| `0x64` | xg_config | same |
| `0x6c` | xg_error_cause | same bits; XT-HD re-arms the interrupt after an error and resets the widget first, DM3 leaves it masked |
| `0x74` | xg_water_mark | same |
| `0x94`, `0x9c` | map-RAM error address, one-wire | same |
| `0x100000` | map_ram | same format, same size used, same board address layout |
| `0x120000` | fpga_prog | same bits 0 to 13; bits 15:14 are HINT, DM3's CLINK |
| `0x800004`, `0x80000c` | gif_reset, gif_prog_control | same; select 0x40 is HINT, DM3's CLINK |

## GIF DMA block

| Register | DM3 | XT-HD |
|---|---|---|
| pipe DMA control | `0x800014`, `0x80003c` | `0x800014`, `0x80002c` (same bits and shadows) |
| start address | two per pipe, `0x80001c`/`0x800024`, `0x800044`/`0x80004c` | one per pipe, `0x80001c`, `0x800034` |
| raster word | `0x80002c`, `0x800054` (bits 25:0) | `0x800024`, `0x80003c` (bits 26:0) |
| second raster word | `0x800034`, `0x80005c` | absent |
| ring pointer reset, pipe 1 / 0 | `0x800064` / `0x800074` | `0x800044` / `0x800054` |
| start word, pipe 1 / 0 | `0x80006c` / `0x80007c` | `0x80004c` / `0x80005c` |
| GIF identity | `0x800084` | `0x800064` |
| time counter | `0x80008c` | `0x80006c` |

## Status ring

Same ring size, entry size, word 0, valid bit, field-interrupt bit 7, done bits 11:8 and aborted bits 15:12.

| Item | DM3 | XT-HD |
|---|---|---|
| field parity used to correct the counter | bit 6 | bit 1 |
| input signal and error bits | 2 to 5 | 2 to 5, with other combinations ([interrupts.md](interrupts.md)) |
| output error | bit 4 | bit 4, or bit 2 without bit 3 |
| breakout-box link bits 18, 19 | yes | absent |
| signal-loss watchdog in software | yes | absent |

## FPGA registers

| Block | XT-HD against DM3 |
|---|---|
| packer `0x800804`-`0x800854`, unpacker `0x801004`-`0x80104c` | same offsets; values not compared |
| video input `0x801804`, `0x80180c`, `0x80182c` | same offsets; DM3's active-line registers `0x801884`-`0x801894` are never written by the XT-HD library |
| video output `0x802004`-`0x802074` | same offsets and roles; other constants (for example width + 59 and `0x3b000` at `0x80201c`) |
| video output `0x80207c`, `0x802084` | written by the XT-HD library; the DM3 library does not write them |
| colour converters `0x802804`, `0x803004` | four words each, in the layout DM3's diagnostic images use, not the DM3 library's |
| `0x803804`, `0x80380c` | HINT indirect registers; DM3 has its CLINK block here |
