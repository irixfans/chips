# XT-HD interrupts

Status: **first pass, sampled against the binaries by a second reader.** Tags and labels are as in [attach.md](attach.md).

## Sources

| Source | Serves | Vector field of `xg_int_vectors` (`0x5c`) |
|---|---|---|
| video 0 | pipe 1, input | bits 7:0 |
| video 1 | pipe 0, output | bits 16:9 |
| XG error | none | bits 25:18 |

All three share one destination, written to `0x34` and `0x3c`, and one CPU. The vectors are stored with `0x20100` ORed
in (K35X 0x3a84). Established. There is no interrupt status or mask register for the video sources: the handler reads
only the status ring in memory and writes nothing to the board.

## XG error interrupt

The handler (K35X 0x1945c) resets the widget first, then reads the cause word (`0x6c`), records it for both pipes,
writes the value back and expects 0, prints one message per set bit, and for bits 12 and 13 prints the map-RAM address
from `0x94`. It then reruns XG initialisation and, if the GIF is configured, sets control bit 17 again, so the next
error interrupts too. When the cause reads 0 after the reset, the handler prints a message and returns without
reinitialising, so software expects the cause to survive the widget reset. Established (the path; K35X 0x198e4),
inferred (the expectation). Write-one-to-clear is **inferred**. The bit names are the field names of
`xg_error_cause` in [registers.md](registers.md).

## Status-ring flags

The names in the third column are the driver's use, not the board's definition.

| Bit | Pipe 0 (output) | Pipe 1 (input) |
|---|---|---|
| 0 | entry valid | entry valid |
| 1 | field ID | field ID |
| 2 | with bit 3 clear: transfer error and sync lost | with bit 5: error and sync lost |
| 3 | with bit 2: sync gained | transfer error |
| 4 | transfer error | sequence lost |
| 5 | not used | input changed: sync lost when bit 2 is set, gained when clear |
| 7 | field interrupt | field interrupt |
| 11:8 | slot 0 to 3 done | same |
| 15:12 | slot 0 to 3 aborted: transfer-error event after completion | same |

Bit 6 and bits above 15 are not tested. Established (masks checked in the disassembly at K35X 0x18470 to 0x18be4).

On a field interrupt the driver reads the host clock, widens word 0, and advances its field counter by 1, or by 2 for
interleaved interlaced frames outside the repeat-one-field mode. For an interlaced raster it adds 1 more when bit 1 is clear and the counter is odd. It
posts a field event when DMA control bit 16 is set.

Events delivered to the library: 8 buffer complete, 0x10 sequence lost, 0x20 transfer error, 0x40 sync lost, 0x80 sync
gained, 0x100 field.
