# XT-HD start-up: XG, FPGA loading and the GIF

Status: **first pass, sampled against the binaries by a second reader.** Tags and labels are as in [attach.md](attach.md). Register fields
are in [registers.md](registers.md).

## XG initialisation (kernel, at attach, reset and error)

K35X 0x3a84, in order:

1. Control `0x24` = widget number, interrupt target in bits 25:22, and `0x3200`, then read back.
2. Interrupt destination lower, upper, and vectors.
3. Water marks `0x74`: keep bits 27:16, set bits 15:0 to `0x3f40`, clear bits 31:28.

Control bit 17 is set by graphics initialisation. Established.

## FPGA loading (library)

The kernel loads nothing. The video daemon's library maps the window and loads bitstreams from
`/usr/dmedia/ucode/xthd/` (L 0x53f0a9c). Programming is through `0x120000` for the GIF and through `0x80000c`, `0x800004`
and `0x880004` for the FPGAs behind it. Established.

| Order | Image | Select in `0x80000c` |
|---|---|---|
| 1 | `gif_1.xla` | none, serial through `0x120000` |
| 2 | reset ioctl (argument 3): XG and map RAM reset, no GIF initialisation | |
| 3 | `hint_1`, only with a genlock daughtercard | 0x40 |
| 4 | `hdoc_1.xla` | 0x08 |
| 5 | `oxcc_2` | 0x20 |
| 6 | the unpacker image of the default packing | 0x02 |
| 7 | `vif_1.xla` | 0x04 |
| 8 | the packer image of the default packing | 0x01 |
| 9 | `ixcc_2` | 0x10 |
| 10 | reset ioctl (argument 4): GIF initialisation with the `0x800004` store, no widget reset; then packer and unpacker words, open the two pipe nodes | |

The order is at L 0x53e34c0. Established. The FPGAs have to stay configured across the widget reset of step 2: the GIF
is loaded before it and step 10 requires GIF DONE (**inferred**). Changing the pixel packing or colour conversion loads the matching
`packer_*`, `unpacker_*`, `ixcc_N` and `oxcc_N` image.

GIF bytes: drive the programming pin through bits 9:8 of `0x120000`, require DONE (bit 0) clear, wait for INIT (bit 1),
then clock each byte with eight pairs of stores, the byte unshifted in bits 7:0, `byte | 0x200` then `byte | 0x300`; DONE must rise within ten further clock pairs (L 0x53f0ef0). The
kernel's byte ioctl does the same eight pairs. For the others: select, pulse bit 7, require DONE clear, poll INIT, write
each byte, then require DONE (L 0x53f1720, 0x53f1bcc, 0x53f1eec). The library's bus
delay is repeated stores of 0 to `0x6c`. Established.

### Byte ports, ready and done

| FPGA | Select | Block offset | Byte stored to | Polled before each byte |
|---|---|---|---|---|
| packer | 0x01 | 0x0800 | `0x880804` | `0x800804` bit 7 |
| unpacker | 0x02 | 0x1000 | `0x881004` | `0x801004` bit 7 |
| `vif_1` | 0x04 | 0x1800 | `0x881804` | `0x801804` bit 7 |
| `hdoc_1` | 0x08 | 0x2000 | `0x882004` | `0x802004` bit 7 |
| `ixcc_2` | 0x10 | 0x2800 | `0x802804` | nothing |
| `oxcc_2` | 0x20 | 0x3000 | `0x803004` | nothing |
| `hint_1` | 0x40 | 0x3800 | `0x883804` | `0x803804` bit 7 |

For the five handshaked FPGAs the loader polls bit 7 at `0x800004` plus the block offset and then stores the byte to
`0x880004` plus the same offset; a colour converter byte is one store to `0x800004` plus the offset, with no poll
(**established**, L). The offsets, and that ready reads 1, are **inferred** from the DM3, whose loader has the same
selects and DONE and INIT bits ([DM3 firmware loading](../dm3/firmware-load.md)).

DONE reads 1 once an FPGA is loaded (**established** as what the loader requires). INIT reading 1 when the FPGA is ready
for data is **inferred**: the loader waits for it, and the DM3's loader waits for 1.

## GIF initialisation (kernel)

Runs from the reset ioctl (K35X 0x3dec): require DONE, require `GIF` in `0x800064`, then clear the error state (K35X
0x3a00: read `0x6c` and report it if non-zero, store 0 to `0x2c`, write the value read from `0x6c` back), set control
bit 17, then for each
pipe write 0 to DMA control, map the status ring, reset the ring pointer, zero the ring and write the initial control
shadow; zero the time counter (`0x80006c`) and, when asked, write 0 to `0x800004`. Established.

## Reset and detach

The reset ioctl with bit 0 zeroes DMA control on a configured GIF, resets the widget, reruns XG initialisation and
invalidates 0x8000 map entries. Bits 0 or 2 clear the video-enable shadows. With bit 1 clear it also runs GIF
initialisation, and bit 2 asks for the `0x800004` store. Detach writes 0x10 then 0 to each DMA control and clears
control bit 17. Established.

The state expected after a full start is: every FPGA's DONE bit set, both DMA controls at their shadows with no valid
bit, both video enables clear and the error cause 0 (**inferred** from the sequence; no reset value is known).

## Daughtercard

With a genlock daughtercard the library reaches an indirect register file through `0x803804` and `0x80380c`. Behind it
are pixel clock selection (74.25 or 74.176 MHz), a DAC and an I2C controller with an EEPROM of calibration values
(L 0x53ee5b0 to 0x53f07f0). The index accesses are established; the parts are **unknown**.
