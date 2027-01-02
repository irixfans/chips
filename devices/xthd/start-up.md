# XT-HD start-up: XG, FPGA loading and the GIF

Status: **first pass, sampled against the binaries by a second reader.** Tags and labels are as in [attach.md](attach.md). Register fields
are in [registers.md](registers.md).

## XG initialisation (kernel, at attach, reset and error)

K35X 0x3a84, in order:

1. Control `0x24` = widget number, interrupt target in bits 25:22, and `0x3200`, then read back.
2. Interrupt destination lower, upper, and vectors.
3. Water marks `0x74`: keep bits 27:16, set bits 15:0 to `0x3f40`, clear bits 31:28.

Control bit 17 is set by graphics initialisation. Established.

## Start-up acceptance (video daemon)

The video daemon's library decides whether the board is usable, in `xthdInit` (L 0x53e3c10). The steps, in order. Established.

| Step | Address | What it checks | On failure |
|---|---|---|---|
| 1 | 0x53e3c44 | ioctl `0x68647608`: the driver's version is 2 | mis-match message, device refused |
| 2 | 0x53e3cb4 | ioctl `0x68647609`: set the video unit | refused |
| 3 | 0x53e3ce4 | ioctl `0x6864760a`: the driver's unit equals the daemon's | refused |
| 4 | 0x53e3d04 | library data allocation | refused |
| 5 | 0x53e3d80 | ioctl `0x6864760f`: 1024 bytes of one-wire text | refused |
| 6 | 0x53e4110 | the one-wire text ([rules](#the-one-wire-text)); downrev warnings | warnings only, start-up goes on |
| 7 | 0x53e34c0 | hardware initialisation, the table below | `xthdInit: can init xthd device (index = N)` |
| 8 | 0x53e3b30 | node allocation | `can init xthd videod nodes` |
| 9 | 0x53e5270 | event thread | not checked |

Step 7, in order:

| Order | What | Compared | On failure |
|---|---|---|---|
| a | load the GIF image | the file exists and holds exactly 126866 data bytes; DONE clear, then INIT set, then DONE set | `Failed to load GIF FPGA`, refused |
| b | reset ioctl `0x6864760b`, argument 3 | XG and map RAM reset, no GIF initialisation | `couldn't reset boardnum`, goes on |
| c | `hint_1`, only with a daughtercard | as below | refused |
| d | `hdoc_1`, `oxcc_2`, unpacker, `vif_1`, packer, `ixcc_2` | as below | refused |
| e | reset ioctl, argument 4: [GIF initialisation](#gif-initialisation-kernel) | DONE; bits 31:8 of `0x800064` are `GIF` | `couldn't reset boardnum`, goes on |
| f | packer and unpacker words (L 0x53e4ce0) | writes only | not checked |
| g | open `/hw/video/xt-hd/<unit>p0` and `p1` | the open succeeds | `can't open`, refused |

Nothing in these steps compares the version byte of `0x800064`: the library never reads the word, and the kernel only prints the byte
when its verbose level is raised (K27X `xthd_init_gif`, `.text` 0x4464). The only board values read are the DONE and INIT bits of
`0x120000`, the ready bits of the byte ports and, in the kernel, the XG registers, `0x800064` and the one-wire port. No daughtercard
register is read in step 7.

### The one-wire text

`xthdParseNicInfo` (L 0x53efb00) looks for `Key:value` fields separated by `;` and searches forward only, so a part's `Part`, `Serial`
and `Revision` must come in that order. The value of `Revision` needs a `;` after it: without one the parser returns no position and the
next search dereferences null. Established.

| Rule | Detail | Grade |
|---|---|---|
| Which part is the main board | the first `Part` value that contains `1282` (L 0x53e4154). If the first `Part` does not, it is taken as the daughtercard and the next one as the main board | established |
| Suffix | the decimal number from the tenth character of `Part` (`030-1282-NNN`), low 8 bits | established |
| Main board revision letter | the first character of `Revision`. It does not affect the warning or the image names | established |
| `main board ... is downrev hardware` | printed when the suffix equals 1 (L 0x53e3db4). A warning only | established |
| Image names | with a suffix below 2 the library asks for `gif_1`, `hdoc_1`, `vif_1`, `packer_*` and `unpacker_*` without `.xla` (L 0x53e34fc, 0x53e35d0, 0x53e3698, 0x53e36fc, 0x53e3764). The 1.2 product ships only the `.xla` names, so such a board fails step a and start-up ends | established (the names asked for and the files in the product) |
| What a model presents | suffix 2 or higher, for example `030-1282-002`, with any revision letter | established (software use) |
| Packer and unpacker words | 0xd00 for a suffix below 2, or suffix 2 with a revision letter below `D`; otherwise 0x1000 (L 0x53e4ce0) | established |
| Daughtercard present | the text contains `Name:HDTV_GENLOCK` (L 0x53e3db8) | established |
| Daughtercard warning | `genlock board ... is downrev hardware` when its suffix is below 4 (L 0x53e3ec4). A warning only | established |

A board without the daughtercard is accepted: `hint_1` is skipped and nothing else in start-up depends on it. Established.

Both guide revisions print a sample board `030-1282-001` rev A with a daughtercard `030-1382-003` rev A. The 1.2 library cannot start
that main board, which suggests it predates the release or needs images from an earlier one (**inferred**).

## FPGA loading (library)

The kernel loads nothing. The video daemon's library maps the window and loads bitstreams from
`/usr/dmedia/ucode/xthd/` (L 0x53f0a9c), Intel HEX `.mcs` files. Programming is through `0x120000` for the GIF and through
`0x80000c`, `0x800004` and `0x880004` for the FPGAs behind it. Established.

The library's table of FPGAs (L 0x540fa38) gives each one's length, select and masks. A file must hold exactly that many data bytes or
it is refused (L 0x53f20d0). Established.

| Order | Image | Select in `0x80000c` | Bytes | DONE, INIT bits of `0x120000` |
|---|---|---|---|---|
| 1 | `gif_1.xla` | none, serial through `0x120000` | 126866 | 0, 1 |
| 2 | reset ioctl (argument 3) | | | |
| 3 | `hint_1`, only with a daughtercard | 0x40 | 35428 | 14, 15 |
| 4 | `hdoc_1.xla` | 0x08 | 104066 | 12, 13 |
| 5 | `oxcc_2` | 0x20 | 218976 | 8, 9 |
| 6 | the unpacker image of the default packing | 0x02 | 104066 | 4, 5 |
| 7 | `vif_1.xla` | 0x04 | 104066 | 10, 11 |
| 8 | the packer image of the default packing | 0x01 | 104066 | 2, 3 |
| 9 | `ixcc_2` | 0x10 | 218976 | 6, 7 |
| 10 | reset ioctl (argument 4), then packer and unpacker words and the pipe nodes | | | |

The order is at L 0x53e34c0. Established. Every packer, unpacker and colour converter image in the product has the length in the table,
except `ixcc_0` and `oxcc_0`, which hold 218980 bytes and so would be refused. The FPGAs have to stay configured across the widget reset
of step 2: the GIF is loaded before it and step 10 requires GIF DONE (**inferred**). Changing the pixel packing or colour conversion loads
the matching `packer_*`, `unpacker_*`, `ixcc_N` and `oxcc_N` image.

GIF (L 0x53f0ef0, 0x53f12f8, 0x53f1474):

1. Store `0x300`, then `0x100`, then `0x300` to `0x120000` (bit 9 low and high again, inferred to be the programming pin).
2. DONE must read 0. Poll INIT up to 1000 times until it reads 1.
3. Store `0x200`, `0x300`. For each byte, eight pairs `byte | 0x200`, `byte | 0x300`, the byte unshifted in bits 7:0. Nothing is read
   during the bytes. The kernel's byte ioctl does the same eight pairs.
4. INIT must read 1. Give ten clock pairs (`0x200`, `0x300`), then poll DONE up to 10 times with no further clocks.

The others (L 0x53f1720, 0x53f1bcc, 0x53f1eec):

1. GIF DONE must read 1. Write `select | 0x80`, `select`, `select | 0x80` to `0x80000c`.
2. The FPGA's DONE must read 0. Poll its INIT up to 1000 times until it reads 1.
3. Write each byte. Before the last byte, INIT must read 1.
4. Poll DONE up to 10 times.

So DONE is read before the first byte, where it must be 0, and polled only after the last one. The library's bus delay is repeated
stores of 0 to `0x6c`. Established.

### Byte ports and ready

| FPGA | Select | Block offset | Byte stored to | Polled before each byte |
|---|---|---|---|---|
| packer | 0x01 | 0x0800 | `0x880804` | `0x800804` bit 7 |
| unpacker | 0x02 | 0x1000 | `0x881004` | `0x801004` bit 7 |
| `vif_1` | 0x04 | 0x1800 | `0x881804` | `0x801804` bit 7 |
| `hdoc_1` | 0x08 | 0x2000 | `0x882004` | `0x802004` bit 7 |
| `ixcc_2` | 0x10 | 0x2800 | `0x802804` | nothing |
| `oxcc_2` | 0x20 | 0x3000 | `0x803004` | nothing |
| `hint_1` | 0x40 | 0x3800 | `0x883804` | `0x803804` bit 7 |

For the five handshaked FPGAs the loader polls bit 7 at `0x800004` plus the block offset, up to 10 times, until it reads 1, and then
stores the byte to `0x880004` plus the same offset. A colour converter byte is one store to `0x800004` plus the offset, with no poll.
Established.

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

## Controls that depend on the daughtercard

Read from the `XTHD.so` installed by HD I/O 1.2 on an IRIX 6.5.30 disk (sha256
`36de7104d6779822300d16afe932da87fa3731016433e1135561cfbbe97e148a`). Its hash is not the product file's (tag L); the start-up
routine sits at the same address, 0x53e3c10, so the addresses are used alike. Nothing here was run.

At start-up the library records one flag, daughtercard fitted, from the one-wire text containing `Name:HDTV_GENLOCK` (stored at
0x53e3de0). No register is read for it. Established.

### E-E mode

`VL_XTHD_EE_MODE` (control `0x5854484e`, name `xthd_ee_mode_ctl`) makes the digital output transmit a copy of the digital input,
which the owner's guide says needs the output genlocked (007-3968-003 p. 21). Established.

| Step | Video drain node, set | Result | Grade |
|---|---|---|---|
| 1 | daughtercard flag clear (L 0x53eb9e0 to 0x53eb9e8, exit 0x53ebc50) | `VLBadControl` (7), whatever the value, with no message | established |
| 2 | loopback on at the video source (L 0x53ec268 to 0x53ec2a0) | `VLBadAccess` (10), whatever the value | established |
| 3 | value 0, listed as `E-E Mode Enable` (L 0x53ec304) | sets HDOC word (block `0x2000`) bit 23 and VIF word (block `0x1800`) bit 2 | established |
| 4 | value 1, listed as `E-E Mode Disable` (L 0x53ec2ac) | clears both bits | established |

The value list is at L 0x540ded8. The control's entry in the control table (L 0x540e3b0) points to it. A read needs no
daughtercard and returns 1 while HDOC bit 23 is clear (L 0x53ec3d0), which is how the drain node starts (L 0x53eb630 to
0x53eb648). The set does not look at timing, format, sync, control use or whether the node is transferring. So a program that
writes 1 only to turn E-E off still needs the daughtercard. Established.

### Sync without the daughtercard

Setting `VL_SYNC` to `VL_SYNC_GENLOCK` on the drain returns `VLBadValue` (2) with `Genlock board not present, bad VL_SYNC value`
(L 0x53ece90, 0x53ed0e8). The new value is stored before that check (L 0x53ebec8), and a set equal to the stored value returns
success at once (L 0x53ebb08). The same holds for `VL_SYNC_SOURCE` (stored at 0x53ebf38, compared at 0x53ebe88). So a second
set of the same value is accepted although the first failed. Established.

### What the flag turns on

| Where | What the library then needs | Grade |
|---|---|---|
| FPGA loading (L 0x53e3574) | `hint_1`, as in [FPGA loading](#fpga-loading-library) | established |
| drain node set-up (L 0x53eb688 to 0x53eb6b4) | the genlock initialisation (L 0x53f0300 on): indirect registers 1, 3, 5, 19 and 20, an I2C controller and the EEPROM behind it. If it fails, set-up returns `VLBadIoctl` (17) | established (the order and the return); unknown (what each read must give) |
| sync set to genlock (L 0x53ecf44, 0x53ed088 to 0x53ed0bc) | pixel clock selection, the DAC and genlock configuration | established (software use) |
| event thread (L 0x53e5d94 to 0x53e5dc0) | with sync set to genlock, reads indirect register 13 and warns about calibration when its low 12 bits exceed 32 | established |

## Daughtercard

With a genlock daughtercard the library reaches an indirect register file through `0x803804` and `0x80380c`. Behind it
are pixel clock selection (74.25 or 74.176 MHz), a DAC and an I2C controller with an EEPROM of calibration values
(L 0x53ee5b0 to 0x53f07f0). The index accesses are established; the parts are **unknown**.
