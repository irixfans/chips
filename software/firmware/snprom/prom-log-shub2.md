# The SHub 2 PROM variable log (`setenv`, `printenv`, `initlog`)

Where the SHub 2 PROM keeps variables such as `NoACPIIO`, and how to build a flash image that holds one. Image:
`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256
`3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, read in an `ia64-linux-gnu-objdump` listing. The SHub 1
form is in [efi-boot.md](efi-boot.md#prom-variables). Grades as in [AGENTS.md](../../../AGENTS.md). The image below was not
booted and is not compared with a real machine's log.

## Where

The log starts at offset 0 of the node's flash window, `0xff00_0000` in the node's MMR window (`0x3_ff00_0000` global for
NASID 0); the PROM image starts at offset `0x40_0000`
([the flash open](../../../devices/shub/shub2.md#the-flash-open-and-the-lbi-byte-registers)). (established)

| Block | Header | Records |
|---|---|---|
| 0 | `0x00000` | `0x00100` to `0x1ffff` |
| 1 | `0x20000` | `0x20100` to `0x3ffff` |

The blocks are **128 KiB** (`0xff4eb880` sets the four bounds; `0xff4eb5b0` reads header `n` at `(base + n) << 17`; the open at
`0xff4ec020` is passed base 0 by `0xff4e6aa0`). SHub 1 uses 64 KiB blocks at `0x0` and `0x10000`. The rest of the format is
the same. (established)

## Header, 28 bytes

| Offset | Size | Contents |
|---|---|---|
| `0x00` | 16 | `0xff` |
| `0x10` | 4 | `0x504c4f49`, little-endian: bytes `49 4f 4c 50` |
| `0x14` | 4 | 1 (version; the open does not test it) |
| `0x18` | 4 | generation |

The open (`0xff4ec020`) accepts a block by the magic alone. With both valid it uses the larger generation (unsigned), block 0 on
a tie. `initlog` writes generation 1 on blank flash (the larger old value plus 1 otherwise, `0xff4ec3d6` to `0xff4ec406`), and
compaction writes the old value plus 1 into the other block (`0xff4ebe40` to `0xff4ebe9c`). (established)

## Record, 64 bytes

| Offset | Contents |
|---|---|
| `0x00` | low nibble: type; high nibble: number of the processor that wrote it |
| `0x01` | name, up to 14 bytes, NUL-terminated if shorter |
| `0x10` | value, up to 47 bytes, NUL-terminated |

Types: `0xf` erased, ends the scan; `0` cancelled; `1` variable; `2` and `3` other kinds (compaction keeps 1 and 2). Records
are 64 bytes apart from block offset `0x100`. The terminator is the first erased record, except that an erased record at
`0x100` is stepped over ([the first record](#the-first-record-and-a-blank-log)). There is no checksum
in the header or in a record. Bytes the strings do not cover stay `0xff` in a record the PROM appends to erased flash
(its copy, `0xff426ea0`, writes one NUL and does not pad). (established: `0xff4eb8f0` builds a record, `0xff4ecd90` and
`0xff4ec920` scan, `0xff4ecb90` finds the free slot; the writer number's source, `cr.lid` bits, is **inferred** to be the
processor)

Updates: the PROM overwrites in place if only 1 bits need clearing, else it sets the old record's type to 0 and appends.
`initlog` erases both blocks and writes the block 0 header. (established for the erase and header; the in-place test is read
in [efi-boot.md](efi-boot.md#prom-variables) for SHub 1 and its SHub 2 counterpart is **inferred**)

## The first record, and a blank log

The open sets the cursor to `0x100` of the chosen block (`0xff4ec200` to `0xff4ec220`). "First record of a type"
(`0xff4ec640`) reads there and, when that record is erased or of another type, calls "next" (`0xff4ec920`), which adds 64
before it tests for the end. So an erased record at `0x100` is skipped once. `initlog` writes only the header (`0xff4ec280`
to `0xff4ec4dc`). The first `setenv` after it looks the name up, which leaves the cursor at `0x140`, and the append takes
the first erased record from the cursor (`0xff4ecb90`, from `0xff4ed1ec`), so it lands at `0x140` and `0x100` stays
erased. A record written at `0x100` is read too. (established; an emulated boot's `initlog` and `setenv` left generation 1
and the record at `0x140`)

On a blank log the open returns -2 and every variable reads as unset (`0xff4ec180`). The wrapper `0xff4e69b0` then
initialises the log only if its caller's flags have bit 0; `getenv` passes 0 (established). Which other boot paths pass
bit 0 is not traced (**unknown**), and so is what a real machine's flash holds at power-on.

## Image holding `NoACPIIO=1`

Fill `0x00000` to `0x3ffff` with `0xff`, then set:

| Offset | Bytes |
|---|---|
| `0x00010` | `49 4f 4c 50` `01 00 00 00` `01 00 00 00` |
| `0x00100` | `01` `4e 6f 41 43 50 49 49 4f 00` (`NoACPIIO`) |
| `0x00110` | `31 00` (`1`) |

Another variable is another 64-byte record of the same shape at `0x140`, `0x180` and so on. The PROM reads `NoACPIIO` for the
local node and treats a value that parses to non-zero as set (`0xff5831cc` to `0xff583210`). (established as a reading of the
code; an emulated boot with this image read the variable, which is model behaviour). A zero or missing value makes the
same code set bit 2 of the OS-feature word and call SAL `0x0200005c` (`0xff583210` to `0xff583336`), which reveals the
full ACPI DSDT (established); which kernels can use it is on [the early boot page](../../linux/sn2-early-boot.md#which-kernels-need-noacpiio).

A model that only serves reads is enough for this. `setenv` and `initlog` also need the store path of the flash class in use
([writing the flash](../../../devices/shub/shub2.md#the-flash-open-and-the-lbi-byte-registers)).
