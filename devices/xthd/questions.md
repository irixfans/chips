# XT-HD (XT-HDIO) open questions

Every unknown of the [HD I/O board unit](README.md), with the smallest read-only test or the document that settles it. "Held
media" means the IRIX releases and software sets examined. Physical reads need the repository owner's agreement first; none is proposed
here because every question below has a software or document route that has not been tried yet.

| # | Unknown | Smallest test | Route class |
|---|---|---|---|
| 1 | The kernel driver, its registers, interrupts and DMA | answered from the XT-HD 1.2 product: [attach](attach.md), [registers](registers.md), [interrupts](interrupts.md), [DMA](dma.md) | answered |
| 2 | Which XIO slots take the board in an Onyx2, an Origin 2000 and a GIGAchannel | the owner's guide (007-3968-002 and -003, held) names only the host families (SGI 2000 and 3000 series and the Origin200 GIGAchannel) and gives no slot table; an Onyx2 or Origin 2000 hardware guide table of XIO option slots would | missing document |
| 3 | The hardware-graph path and device node names | answered: `video/xt-hd`, nodes `<unit>p0` and `<unit>p1` ([attach](attach.md)) | answered |
| 4 | Whether `controller 2` in the guide's `hinv` sample is fixed or depends on the system | the system's I/O configuration pass assigns it through a driver ioctl; a second `hinv` from a system with the board shows how it counts | missing capture |
| 5 | What the `version 0x0` word of the `hinv` line counts | answered: the inventory state word, stored as 0 ([attach](attach.md#attach)) | answered |
| 6 | Whether the board loads FPGA images and from which files | answered: the video library does, [start-up](start-up.md#fpga-loading-library) | answered |
| 7 | Whether the GIF of this board is the DM2 and DM3 design | answered against the DM3: same design, other offsets ([comparison](dm3-comparison.md)) | answered |
| 8 | The Onyx 350, Tezro and Fuel fit | a hinv capture of such a system with the board; the DM3 guide names the DM3 as those systems' video option and mentions no HD I/O | missing capture |
| 9 | The name and file list of the inst product | answered: `xthd` and `xthd_dev`, with `XTHD.so` ([sources](README.md#sources)) | answered |
| 10 | Which controls and formats Inferno 5.x and 6.x set at start-up, and what a missing board does after the `vlOpenVideo` failure message | read Inferno 6.2.5's video classes for the `XTHD` family; no Inferno program binary is among the media examined (the Discreet application notes read 4.7.2 earlier) | missing binary |
| 11 | Whether `libDlVideoDeviceXthd` of Flame 9.0 and 7.6 OCT2 opens the same Video Library device as Inferno's `XTHD` class | read `libDlVideoDeviceXthd` and `libDlVideoDeviceVl` from the open call down. Neither library is in this repository's binary set or the Library (a Library search for the name on 2026-12-17 found nothing); both are on Flame media the Discreet application notes have seen | missing binary |
| 12 | The reason the DM2 driver kept the HD I/O names (`xthd_`, `XTHD_GIF_*`) | the HD I/O driver is a sibling with the same XG front end and GIF design ([comparison](dm3-comparison.md)); no shipped file states the history | inferred: shared lineage |
| 13 | What the guide's UST and MSC statement means for a model | answered by the driver: buffers are stamped from the field interrupt's counters ([DMA](dma.md#completion-and-errors)) | answered |
| 14 | Whether the public Linux and BSD tables carry any widget identity for the component type | they do not; the identity is in the IRIX source and the PROM ([identity](README.md#2-identity-as-the-software-prints-it)) | answered |

Tried and empty: a string search of the held IRIX trees (6.5.22 and 6.5.30 for IP27, IP30, IP32 and IP35, and the graphics releases)
for `XT-HDIO`, `xt-hd`, `XTHD_`, `xthd_` and `HDTV1` finds the line in `sbin/hinv` and nothing else in the kernels; `hinv` is the positive control for
that search. The IP27 and IP35 PROMs do name the board (`init_klcfg_xthd`). The DM2 driver's leftover strings came from a separate read of that set. The DIVO set holds one Video Library module, `DIVO.so`.

Tried and empty, second search (by product name, not by file): a name-only listing of 190 held IRIX 6.5, video and digital-media install discs found no product or subsystem named `xthd`, `hdio`, `xt-hd` or `vl_xthd`. The one match is a documentation figure, `XTHD.cable.gif`, on the IRIX 6.5.6 Overlays disc; it is a picture of the cabling, not a driver. The HD I/O 1.2 software disc (part 812-0958-004) is not among the discs held. The listing shows product and subsystem names, not the files inside them, so a driver packaged inside a general subsystem is not ruled out; only opening the subsystem file lists, or obtaining the HD I/O disc, settles that. Rating: established (absence from the media examined), not established.

Open after the driver read:

| # | Unknown | Smallest test | Route class |
|---|---|---|---|
| 15 | Status-ring word 0 bits 31:24 and entry bytes 8 to 0x7f | a capture of the ring | missing capture |
| 16 | What the FPGA images do to pixel byte order | write a known pattern through loopback on a board and read it back | missing capture |
| 17 | Whether the IP35 board-reset widget reset is safe on a compute node where the DM3 driver skips it | read the library's reset callers; a run on an Origin 3000 | missing capture |
| 18 | Reset values of every register | read before firmware on a board | missing capture |
| 19 | The library's colour-converter, lookup-table, timing and genlock arithmetic | read `XTHD.so` | held, not read |
| 20 | The widget revision number | read the widget identification register on a board | missing capture |
| 21 | What bits 31:8 of the XG configuration word read, and what widget status bit 5 encodes | read both on a board in a known slot | missing capture |
| 22 | What the constant bits of widget control (`0x3200`), of the DMA control shadows and of raster word bits 24 and 26 do | read the library's raster set-up for bits 24 and 26; the rest needs a board or the GIF configuration | held, not read |
| 23 | The parts behind the daughtercard's indirect registers | partly answered: a PCF8584-style I2C controller, an ICS1523 at I2C `0x26` (both inferred) and an EEPROM at `0x50` ([daughtercard](genlock.md#5-i2c-through-the-controller)). The DAC, the bridge logic and the EEPROM part need a photograph or a board schematic | missing capture |
| 24 | Whether the GIF start and ring-pointer words reset state in the board | loopback transfers on a board with and without the store | missing capture |
| 25 | How the board steps from line to line: the stride, and the direction under DMA control bit 12 (vertical flip) and bit 9 (interleaved) | loopback transfers of a numbered-line pattern; or read the library's raster set-up | held, not read |
| 26 | The one-wire part's family and memory layout. The library's side is answered: it takes both parts from one text, marked by `Name:HDTV_GENLOCK` ([daughtercard](genlock.md#1-what-makes-the-library-accept-the-card)) | read the kernel's one-wire routines; a read of the part on a board | held, not read |
| 27 | How DONE and INIT behave, and what the programming pulses do. The sequence software expects is answered ([start-up](start-up.md#fpga-loading-library)); when a board raises DONE is not | capture the port during a load | missing capture |
| 28 | The rate of the time counter at `0x80006c` and what it reads back | read the driver's time synchronisation and the ring's use of word 0 | held, not read |
| 29 | The GIF identity's version byte. No software read for it compares it ([start-up](start-up.md#start-up-acceptance-video-daemon)) | a read on a board, or decode `gif_1.xla` | missing capture |
| 30 | Which slot the board takes first, and whether it clears valid bits itself | loopback transfers with the ring captured | missing capture |
| 31 | When the board sends a pipe's interrupt, as distinct from when it writes the ring entry | a capture of both during a transfer | missing capture |
| 32 | What an access to the GIF window does before the GIF is loaded, the IP35 PROM's store to `0x800024` included | accesses on a board before the load | missing capture |
| 33 | Whether an earlier HD I/O release ships the images without `.xla` that a main board suffix below 2 asks for, and what those boards are | obtain HD I/O 1.0 or 1.1 media (the 1.1 disc is part 812-0958-004) | missing binary |
| 34 | Whether `ixcc_0` and `oxcc_0`, four bytes longer than the library accepts, are ever selected | read the colour-space selection in `XTHD.so` | held, not read |
| 35 | The suffix and revision of shipped HD I/O boards | a one-wire read or `hinv -m` from a system with the board | missing capture |
| 36 | What the daughtercard's indirect registers, I2C controller and EEPROM must return for the library's genlock initialisation to succeed | answered: no value read can fail it ([daughtercard](genlock.md#4-genlock-initialisation-in-order)) | answered |
| 37 | What makes a board raise the output pipe's sync-lost and sync-gained flags, and what bit 4 of the library's path word selects ([daughtercard](genlock.md#8-lock-and-reference-as-software-learns-of-them)) | a capture of the status ring while the reference is removed and restored; read the path set-up in `XTHD.so` | missing capture |
