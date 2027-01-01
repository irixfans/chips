# XT-HD widget identity and driver attach

Status: **first pass, sampled against the binaries by a second reader.** Read from the XT-HD 1.2 driver for IP35 (tag **K35X**) and IP27
(**K27X**) and from its video library module (**L**); hashes are in the [README](README.md) sources table. Addresses
are `.text` offsets for the driver and virtual addresses for the library. Labels are **established** (read from the
binary), **inferred** and **unknown**. A driver says what software expects, not what the board does.

Addresses below are K35X. The IP27 build (K27X) has Hub code the IP35 build does not: after mapping the window, attach
makes a hub device-flags call, and a routine (K27X 0x3ae0) that, for Hub revisions and tunables
(`xthd_hub_io_crb_enable`, `xthd_hub_io_crb_cnt`) it selects, rewrites bits 7:4 of the 64-bit Hub register at
`0x9200000001c003a8` (node number in bits 39:32). That is a host-side workaround, not a board register. Established from the two builds' imports and the IP27
disassembly. The board accesses were read in K35X; the rest of K27X was not compared instruction by instruction.

## Identity

The driver registers for widget **part 0xc102, manufacturer 0x2aa** (K35X 0x0). It creates `video/xt-hd` in the
hardware graph. Established. The library reads the board's one-wire identity through the driver: the main board part
number contains `1282`, a part named `HDTV_GENLOCK` marks the optional genlock daughtercard, and the main board
suffix and revision select the image names and some packer and unpacker values
([start-up](start-up.md#the-one-wire-text)). Established.

## Attach

Attach is at K35X 0x3d0 and board initialisation at 0x93c. In order:

1. Map a 16 MiB window of the widget.
2. Read the XG configuration word (`0x64`). Subsystem (bits 2:0) must be 1, otherwise the map is freed and attach fails.
   Bits 5:3 give the map-RAM size and bits 7:6 its type; both are only printed.
3. Read the one-wire identity at `0x9c`. It must contain `Name:HDTV1`, otherwise the driver reports that the device is
   not an XTHD and fails.
4. Read widget status (`0x0c`). Bit 5 set prints a warning that the XIO slot is the 400 MB/s kind; attach goes on.
5. For each of the two pipes: allocate and map a 2 KiB status ring and four 16 MiB slot mappings.
6. Allocate and connect three interrupts: XG error and one per pipe ([interrupts.md](interrupts.md)).
7. Initialise the XG ([start-up.md](start-up.md)), invalidate 0x8000 map-RAM entries and create the two pipe nodes with
   mode 0600.

All established. Attach touches no GIF register and loads no FPGA.

The character node gets a hardware inventory record of class 12, type 13, controller -1, unit 0 and state 0, which is
why `hinv` prints version 0x0 (K35X 0x7b4). The video daemon sets the unit with an ioctl. The system's I/O
configuration pass assigns the controller number through a separate ioctl. Established.

## Error paths

A wrong subsystem code or identity string fails attach as above. The driver imports no timeout routine, so it has no
watchdog for a board that stops producing fields (established from the import table).
