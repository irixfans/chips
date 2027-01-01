# XT-HD DMA: map RAM, the two pipes, the status ring

Status: **first pass, sampled against the binaries by a second reader.** Tags and labels are as in [attach.md](attach.md). Offsets are byte
offsets in the board's 16 MiB window. Pipe 0 is output (host to video), pipe 1 input.

## Map RAM

The board has its own address space of 16 KiB pages, translated by the map RAM at `0x100000 + 4 * (address >> 14)`.
The driver writes no host address into any other register (K35X 0x14eb0, 0x15458). Established.

| Entry | Value |
|---|---|
| valid | bit 29 set, bits 27:2 the system DMA address of the page shifted right 14 |
| invalid | bit 28 set, with a count running down to 0 in the low bits |

Entries are plain 32-bit big-endian stores; the driver swaps no bytes here or in the ring. Pixel byte order is set by
the packer and unpacker images and no shipped software read here states it (**unknown**).

| Region of board address space | Address |
|---|---|
| pipe 1 slot k, k = 0 to 3 | `k * 0x1000000` |
| pipe 0 slot k | `0x4000000 + k * 0x1000000` |
| pipe 0 status ring | `0x8000000` |
| pipe 1 status ring | `0x9000000` |

Each ring and each mapped buffer has invalid entries before and after it (`0x4000` on each side). A transfer is at most
16 MiB, 1024 pages; larger requests return error 7. Established.

## One transfer

The DMA ioctl takes a pipe and a media-library buffer list and runs until the last buffer (K35X 0xa03c). At most five
buffers are outstanding per pipe. Four slots are used in rotation. Established.

1. Clear the pipe's start word (`0x80005c` pipe 0, `0x80004c` pipe 1), then store `shadow | 0x10000` to DMA control.
2. For each buffer, write its map entries and then `shadow | 0x10000 | (1 << slot)` to DMA control. In the
   repeat-one-field mode the first slot is held until the second is ready and both are written back to back.
3. Video enable is bit 0 of `vif_enable` on input, set before the first valid bit, and of `hdoc_enable` on output, set
   after it.
4. At the end, drain the slots, clear the video enable and store the bare shadow.

On an error return that the XG error handler did not cause, the driver first stores `shadow | 0x10` (abort). When the
XG handler recorded an error it leaves both the abort and the video enable alone. Established.

| DMA control bits | Meaning |
|---|---|
| 3:0 | slot valid |
| 4 | abort |
| 9, 10 | set from the raster configuration: interleaved frames; repeat-one-field mode |
| 12 | set from the raster block's flip flag (**inferred**) |
| 16 | set on every arming store; the driver posts field events only when it is set. Whether it tests its shadow or reads the register back is not recorded (**unknown**), and so is what the board does with the bit |

Pipe 0 starts from `0xea040`, pipe 1 from `0xa040`.

## Raster and start address

The library gives the driver a raster block (K35X 0x4834). The driver stores, per pipe:

- `pipe_raster` (`0x800024`, `0x80003c`): bits 11:0 line length in 32-bit words (even), bits 23:12 lines per field,
  bits 24 to 26 three mode flags of which bit 25 is progressive.
- `pipe_start_addr` (`0x80001c`, `0x800034`): 0, or for a vertical flip the byte offset of the last line. It must be
  below 16 MiB.

A progressive raster that is not interleaved is rejected. Fields and frames are not delimited in the data: the board is
given a line length and a field length, and reports one status entry per event. Established.

## Status ring

One ring per pipe of **16 entries of 0x80 bytes**. Only the first two words are used (K35X 0x17444). Word 0 is a 24-bit
counter that the driver widens to 64 bits. Word 1 holds the flags ([interrupts.md](interrupts.md)). The host clears
flag bit 0 with an atomic and, copies the entry, advances modulo 16 and stops at an entry whose bit 0 is clear. No
register acknowledges an entry. Graphics initialisation zeroes the ring and stores 0 to the ring-pointer register
(`0x800054` pipe 0, `0x800044` pipe 1), which is **inferred** to reset the board's write index.

## Completion and errors

Each entry's DONE bits release slots in order. A buffer is stamped with the field counter and counter word of the
newest field entry, or of the one before it when the newest was processed less than 8 ms earlier (K35X 0x155b8). A
completion out of slot order only posts a transfer-error event.

A transfer returns error 5 when the XG error handler has run. Errors flagged in the ring post events but do not fail the
call. Other returns: 22 for bad arguments, 11 when the board is not running, 12 for a buffer that is missing or too
small, 7 above 16 MiB. Established.
