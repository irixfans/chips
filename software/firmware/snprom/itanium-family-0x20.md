# What the SN2 PROMs do for Itanium family 0x20 (Montecito, Montvale)

Question. What do the snprom 10.54 images carry for processors with `cpuid[3]` family `0x20`, and where do they branch on family or model?

Images: `shub1snprom.bin` (SAL 5.04, sha256 `51ccf9ad...`, mapped at `0xffa00000`) and `shub2snprom.bin` (SAL 1.54, sha256 `3ea83318...`, mapped at `0xff400000`), sizes and full hashes in [references/irix-files.md](../../../references/irix-files.md#sn2-firmware-and-kernels). Read in flat `ia64-linux-gnu-objdump` listings and from the image bytes. Nothing ran. "Montecito" (model 0) and "Montvale" (model 1) are the usual names for the `cpuid[3]` models; the images print neither, so the names are inferred.

## In brief

| | SHub 1 image | SHub 2 image | Rating |
|---|---|---|---|
| Rows for family `0x20` in the first (PAL version) table | none | models 0 and 1 | established |
| Records for family `0x20` in the second (stepping) table | 8 | 8 | established |
| Family `0x20` PAL_A and PAL_B images | none | a pair for model 0 and a pair for model 1 | established |
| OS halt calls on model 0 | reach PAL_B | reach PAL_B | established |
| OS halt calls on model 1 (and every other CPU) | return success, no halt | the same | established |

So the SHub 1 image carries stepping data and code paths for family `0x20` but no PAL that could start one (no FIT match for the generic PAL_A; that it cannot boot a Montecito is inferred).

## The `cpuid[3]` tables

The full SHub 2 record layout, the match rules and what each field drives are in [the SHub 2 CPU lookup page](../../../devices/shub/shub2-cpu-lookup.md). This section adds the SHub 1 side.

**Addresses (established).**

| | SHub 1 SAL_A / SAL_B copy | SHub 2 SAL_A / SAL_B copy |
|---|---|---|
| First table: masked key, PAL_A version, PAL_B version | `0xffc51648` (`0x48` bytes) / `0xffc2bf10` | `0xff6768f0` (`0x60` bytes) / `0xff6516c0` |
| Second table: full `cpuid[3]`, `0x60`-byte records | `0xffc51000` / `0xffbe0a10` | `0xff6762a8` / `0xff6018a8` |
| SAL_A search code | `cpuid[3]` reads at `0xffc4eaa6`, `0xffc4eb66` | `0xff674856`, `0xff674916` |
| SAL_B search code | `0xffaeb5c6`, `0xffaeb686` | `0xff500156`, `0xff500216` |

Each SAL_B copy is byte-identical to its SAL_A table (established, compared).

**First table (established).** The key is `cpuid[3] & 0xffffff0000` (architecture revision, family, model). SHub 1: `0x1f000000` to PAL 7.31/7.79, `0x1f010000` to 5.37/5.73, `0x1f020000` to 1.27/2.25. SHub 2: `0x1f010000` to 5.37/5.73, `0x1f020000` to 1.27/2.25, `0x20000000` to 7.46/9.68, `0x20010000` to 1.08/1.14.

**Family `0x20` records (established; the same keys and values in both images).** The key is the whole `cpuid[3]`; the last byte pair below is model and revision.

| `cpuid[3]` | Name in the record | PAL version window (A and B) | CPU test words, early / late |
|---|---|---|---|
| `0x20000104` | A1 | 1.10 to 9.99 | `0x51` / `0x10000051` |
| `0x20000204` | B0 | 2.11 to 9.99 | `0x51` / `0x10000051` |
| `0x20000304` | B1 | 3.04 to 9.99 | `0x51` / `0x10000051` |
| `0x20000404` | C0 | 3.04 to 9.99 | `0x51` / `0x10000051` |
| `0x20000504` | C1 | 7.10 to 9.99 | `0x51` / `0x51` |
| `0x20000704` | C2 | 7.10 to 9.99 | `0x51` / `0x51` |
| `0x20010004` | A0 | 0.00 to 99.99 | `0x51` / `0x51` |
| `0x20010104` | A1 | 0.00 to 99.99 | `0x51` / `0x51` |

What a row selects (established unless noted):
- **PAL image: nothing.** In SAL_A the only output is an OR of `+0x40 >> 16` into `r37`, which is zero in every record. The image is picked by PAL from the FIT, below.
- **SAL behaviour.** SAL_B uses the record for processor feature sets, bus features, CPU self-test words and the printed stepping name. The record layout is the one on the SHub 2 page; its consumers were read in the SHub 2 image only, so that they match in SHub 1 is inferred.
- **Clock and cache tables: none keyed on `cpuid[3]`** was found among the `cpuid[3]` sites below. The one cache-size effect is the `CacheSize` variable.

## PAL images and how one is chosen

**SHub 2 (established).** FIT entries of type `0x0e` (processor-specific PAL_A) and `0x01` (PAL_B) for family `0x20`:

| Image | FIT version | File offset | Size | Header dword |
|---|---|---|---|---|
| PAL_A, model 0 | 7.46 | `0x6d7540` | `0xb310` | `+0x14` = `0x20000746` |
| PAL_B, model 0 | 9.68 | `0x538000` | `0xc5df0` | `+0x10114` = `0x20000968` |
| PAL_A, model 1 | 1.08 | `0x6e2850` | `0xc060` | `+0x14` = `0x20010108` |
| PAL_B, model 1 | 1.14 | `0x600000` | `0xca0a0` | `+0x10114` = `0x20010114` |

**SHub 1 (established).** Its FIT lists PAL_A 7.31, 5.37, 1.27 and PAL_B 7.79, 5.73, 2.25, all family `0x1f`. None of the four header dwords above occurs at any 4-byte offset of the file, while the same search finds them in the SHub 2 file, so no family `0x20` PAL sits outside the FIT under an unchanged header. The alternate FIT pointer at `0xffffffc8` is zero in both images.

**Selection (established for the FIT walk).** The FIT type and version fields do not name a processor: the family and model are in the image's header dword (bytes, low to high: PAL version minor, major, model, family), and the FIT version is the PAL version. The [generic PAL_A](boot-sequence.md#the-generic-pal_a-search-and-the-hand-off-established), byte-identical in the two images, walks type `0x0e` entries, requires family and model to equal `cpuid[3]`'s and takes the highest revision. Its machine-check and INIT hand-off matches PAL_B the same way on `+0x10114`. How PAL_A 7.46 and 1.08 pick PAL_B at boot was not read (that they use `+0x10114` too is inferred).

## The PAL_PROC shim: model 0 against model 1

The routine SAL copies to `0x1fff800` and publishes as PAL_PROC (SHub 1 `0xffb12750`, file `0x112750`; SHub 2 `0xff5354d0`, file `0x1354d0`) is read in [pal-instructions.md](pal-instructions.md#pal_halt_light-entry-checks-an-os-call-pal_b-573-sal-504). Confirmed for both images (established):

1. It compares `r32` with 28 (PAL_HALT), 29 (PAL_HALT_LIGHT) and 522.
2. It reads `cpuid[3]` once (`0xffb12770`, `0xff5354f0`), extracts bits 39:16 (`extr.u r17=r17,16,24`) and compares with `0x2000`.
3. A listed index with any other value returns through `b0` with `r8` to `r11` zero.

There is one compare and no mask or second value. **Model 1 gives `0x2001`, does not match, and takes the no-halt return** for all three indexes, although the SHub 2 image carries a model 1 PAL (established for the code; what that costs on hardware was not measured). The two copies differ in the `cr.lid` field width used to find the per-CPU PAL entry (4 bits on SHub 1, 3 on SHub 2).

Linux's static PAL wrapper keeps the index in `r32` through the branch (`ia64_pal_call_static` in `arch/ia64/kernel/pal.S`, linux-sn2 `69571599c577`), so the test applies to the kernel's idle halt (established).

**Index 522** has no name in that tree's `asm/pal.h`, and it lies in the implementation-specific static range. In the Itanium 2 PAL_B 5.73 it is a variant of the PAL_HALT_LIGHT routine with a different `msr[1553]` value ([the halt section](pal-instructions.md#7-pal_halt_light-and-pal_halt-pal_b-573)). Its name and its meaning to a caller are **unknown**; a search of the Library found none, and processor-specific PAL documentation would settle it. Whether PAL_B 9.68 and 1.14 implement it was not read.

## Every `cpuid[3]` branch on family or model

Method: every `mov rN=cpuid[3]` in SAL_A, SAL_B, the SAL runtime, the EFI image, the two other expanded components (`0x13`, `0x22` drivers), found by listing all `cpuid` reads and keeping index 3. PAL_A and PAL_B are excluded. A read whose index register was set more than 40 instructions earlier would show as unresolved; the one such hit is data. The runtime, EFI, `0x13` and driver components read no `cpuid[3]`.

| Site | SHub 1 | SHub 2 | Family `0x20` effect | Rating |
|---|---|---|---|---|
| Table searches | SAL_A and SAL_B above | above | row and record as above | established |
| PAL_PROC shim | `0xffb12770` | `0xff5354f0` | model 0 only reaches PAL_B for 28, 29, 522 | established |
| Copy to per-processor memory in the switch-to-RAM path | `0xffac6bf0` | `0xff4d4460` | family compare (bits 31:24, both models): branches over the block, to `0xffac7380` / `0xff4d4fe0` | established for the branch; that the two targets do the same work is inferred |
| `CacheSize` NVRAM variable | `0xffaebfa0`, `0xffaec0c0` | `0xff500a40`, `0xff500b60` | the two routines return at once unless the family is `0x20`; with it they read `CacheSize` (the image's warning string is "cache size of %d Mb not resized to %d Mb") | established for the compare; the resize is inferred from the string |
| Version report | `0xffb20cf0` | `0xff5454f0` | no branch: the value is passed to a print | inferred |

**Cores and threads.** No `cpuid[3]` test decides them. SAL_B asks PAL_LOGICAL_TO_PHYSICAL (42) and treats a status of -1 as one core with one thread ([smp-and-timers.md](smp-and-timers.md#slave-threads-wake-and-park-established) for SHub 1, [the SHub 2 page](../../../devices/shub/shub2-cpu-lookup.md#3-madison-9m-against-montecito) for SHub 2). The shim passes 42 to PAL_B on every processor, so Linux gets the counts from PAL. It also calls SAL PHYSICAL_ID_INFO, whose SHub 1 handler does not write `r9` ([runtime services](sal/runtime-services.md), **unknown** what it leaves there).

## Unknown

| Item | Route that would settle it |
|---|---|
| Name and contract of PAL index 522 | processor-specific PAL documentation for Itanium 2 or 9000; none found in the Library |
| Why the shim passes model 0 and not model 1 | no shipped text says; an earlier or later snprom build could show the history |
| What the SHub 1 generic PAL_A does on a family `0x20` FIT miss | read the miss path of the generic PAL_A |
| How PAL_A 7.46 and 1.08 choose PAL_B | read those two images |
| Record consumers in SHub 1 SAL_B | read the callers of the search at `0xffaeb680` |
