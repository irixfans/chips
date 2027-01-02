# Montecito and Montvale (Itanium 2 9000 and 9100): what a CPU model has to report

Also known as / searched as: Montecito, Montvale, Dual-Core Itanium 2, Itanium 2 9000, Itanium 2 9100, processor family 0x20, IA-64 CPU of the Altix 4700, Altix 450 and Prism.

Family 0x20 model 0 is Montecito (Itanium 9000 series); model 1 is the 9100 series, codenamed Montvale. The Madison and McKinley facts are in [itanium2/](../itanium2/README.md); the PROM's CPU tables are in [the SHub 2 CPU lookup](../shub/shub2-cpu-lookup.md). What both PROM images do differently for family 0x20 is in [the family 0x20 page](../../software/firmware/snprom/itanium-family-0x20.md).

## Sources and grades

Grades: **established**, **inferred**, **unknown**.

- **PAL** means the Montecito PAL in the SHub 2 PROM `shub2snprom.bin` (snprom 10.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, mapped at `0xff400000`): PAL_B 9.68 at `0xff938000` and PAL_A 7.46 at `0xffad7540`. Addresses below are mapped addresses in that image. Values are read from the code, so they are established for this image. Anything computed from a model-specific register (MSR) depends on the part. `shub1snprom.bin` holds no family 0x20 PAL.
- What the reset-time `br.ia` check of PAL_A 7.46 and 1.08 is, and where a Montecito starts executing, is with the PROM's [family `0x20` images](../../software/firmware/snprom/itanium-family-0x20.md#pal_a-authentication-and-the-reset-vector).
- **SDM**: Intel Itanium Architecture Software Developer's Manual 2.3, volume 1 (245317) and volume 2 (245318).
- **RM**: Intel Dual-Core Update to the Itanium 2 Processor Reference Manual (308065-001).
- **cpuinfo captures**: Linux `/proc/cpuinfo` and sysfs trees published in the hwloc test suite, `tests/hwloc/linux/`. They are Montvale (model 1) machines.
- **Linux**: `arch/ia64` in [linux-sn2](../../references/code/linux-sn2).
- **Specification update**: Intel Itanium Processor Specification Update, April 2014 (251141-063), which covers the 9000 and 9100 series. Its errata are numbered as in that document ([errata](#errata-and-driver-workarounds)).
- Nothing here is a measurement on hardware.

## CPUID

| Register | Value | Grade and source |
|---|---|---|
| `cpuid[0]` | `0x49656e69756e6547` (`GenuineIntel`, bytes 0 to 7) | layout established (SDM vol 1 figure 3-10); the string is inferred from the cpuinfo captures' vendor line |
| `cpuid[1]` | `0x000000006c65746e` (bytes 8 to 15) | as above |
| `cpuid[2]` | 0, reads as zero | established, SDM vol 1 (ignored register) |
| `cpuid[3]` | `0x20000rr04` Montecito, `0x20010rr04` Montvale, `rr` = stepping | established, below |
| `cpuid[4]` | `0x5`: long branch (bit 0) and 16-byte atomics (bit 2); spontaneous deferral (bit 1), bit 32 (`clz`) and bit 33 clear | established for Montvale from cpuinfo ("branchlong, 16-byte atomic ops"); inferred for Montecito |

`cpuid[3]` fields (SDM vol 1 table 3-7): bits 7:0 highest register index (4), 15:8 revision, 23:16 model, 31:24 family (`0x20`), 39:32 architecture revision (0), 63:40 reserved. RM table 2-1 names family `0x20` model 0 as Montecito.

The specification update's identification table (section 4.3, `cpuid[3]` bits 39:0) lists, all established:

| `cpuid[3]` | Stepping | Parts |
|---|---|---|
| `0x20000504` | C1 | 9000 series, 1.4 to 1.6 GHz, 6 to 24 MB L3 |
| `0x20000704` | C2 | 9000 series, same range |
| `0x20010104` | A1 | 9100 series, 1.42 to 1.66 GHz, 8 to 24 MB L3 |

The split of its rows into series follows the document's product list and its PAL revision table (9000: 7.46 to 9.20 on C1 and C2; 9100: 1.08 on A1); the identification table itself names only the two together as family `0x20`. The codename Montvale is not in that document: inferred. A 1.66 GHz, 9 MB per core capture therefore matches the 18 MB 9100 part.

The product list of the Dual-Core Itanium 9000 and 9100 series datasheet (314054-002, October 2007, cover) names the 9050 at 1.6 GHz with 24 MB L3 and the 9140N at 1.6 GHz with 18 MB L3: established. Both sizes are per processor, since section 1.3 requires one cache size across a bus. Each core has its own L3, so 12 MB and 9 MB per core follow: inferred. The bus clock and ratio of these two parts are unknown. Section 2.7 sets the ratio from A[21:17]# at reset and gives no values, and the specification update's section 4.3 lists core and bus MHz for each S-spec but names no model.

The PROM's CPU tables (SAL_B, `0xff6018a8` and `0xff6762a8`, 0x60-byte records keyed on the exact `cpuid[3]`) name these steppings. Established.

| `cpuid[3]` | Stepping name in the table | PAL_A / PAL_B the FIT offers |
|---|---|---|
| `0x20000104` | A1 | 7.46 / 9.68 |
| `0x20000204`, `0x20000304` | B0, B1 | 7.46 / 9.68 |
| `0x20000404`, `0x20000504`, `0x20000704` | C0, C1, C2 | 7.46 / 9.68 |
| `0x20010004`, `0x20010104` | A0, A1 (model 1) | 1.08 / 1.14 |

The revision number is not the letter and digit: C2 is revision 7. A model presenting a stock Montecito should use a shipped value in the table, `0x20000704` (C2) being the usual one; an unlisted value is not recognised by the PROM.

## Which PAL procedures are called at boot

- **PROM** (see [SMP and timers](../../software/firmware/snprom/smp-and-timers.md) and [the PAL and SAL pages](../../software/firmware/snprom/README.md)): cache flush and info (1, 2), bus features (9, 10), frequency base and ratios (13, 14), feature get and set (17, 18, feature sets 0 to 18), version (20), halt and light halt (28, 29), PMI entry and relocation (30, 256, not on family 0x20), memory self-test (37, 258), logical-to-physical (42), and procedure 528. Grade: as on those pages.
- **Linux**: `smpboot.c` calls LOGICAL_TO_PHYSICAL (42). `setup.c` calls RSE_INFO, CACHE_SUMMARY, CACHE_INFO, VM_SUMMARY, BRAND_INFO and PROC_GET/SET_FEATURES. `tlb.c` calls VM_PAGE_SIZE, PTCE_INFO, VM_SUMMARY. `time.c` calls FREQ_RATIOS and takes the base frequency from SAL. `process.c` calls HALT_INFO, HALT and HALT_LIGHT. `sal.c` calls CACHE_FLUSH, `perf_event.c` PERF_MON_INFO, `uncached.c` PREFETCH_VISIBILITY and MC_DRAIN, `topology.c` the cache calls and CACHE_SHARED_INFO. `palinfo` can call the rest. Established for that tree.
- **PAL_MC_***: only MC_DRAIN (from the uncached allocator) and the error-injection module have callers in that tree's C code; no PROM call to procedures 21 to 27 is recorded. Inferred: not on the normal boot path.

## What this PAL returns

Status is 0 unless stated. `r9` to `r11` are the return registers.

| Procedure | Value | Grade | Where in the PAL |
|---|---|---|---|
| CACHE_SUMMARY (4) | 3 levels, 5 unique caches | established | `0xff961330` |
| CACHE_INFO (2) | table below | established | `0xff969550`, table `0xff9694a0` |
| VM_SUMMARY (8) | `r9` = `0x02041f1f020f1865` (walker, 50 physical bits, 24 key bits, max PKR 15, hash tag id 2, max DTR and ITR 31, 4 unique TCs, 2 levels), `r10` = `0x183c` (highest implemented virtual address bit 60, 24 region-id bits) | established | `0xff966840` |
| VM_PAGE_SIZE (34) | insertable and purge both `0x155557000` (4K 8K 16K 64K 256K 1M 4M 16M 64M 256M 1G 4G) | established | `0xff9667e0` |
| VM_INFO (7) | level 0 instruction and data TC: `0x202001`; level 1: `0x400808001`; page mask `0x155557000` | established | table `0xff96a6e0` |
| FREQ_BASE (13) | -1, not implemented; Linux uses `SAL_FREQ_BASE` | established | `0xff964100` |
| FREQ_RATIOS (14) | bus ratio 1/1; processor and ITC ratios computed from MSRs 1164, 1165, 1171, 1176 ([frequency ratios](#frequency-ratios)) | established | `0xff964120` |
| PERF_MON_INFO (15) | `r9` = `0x8122f0c` (12 generic pairs, width 47, cycle event `0x12`, retired event `0x08`); buffer words: PMC mask `0x7ff0000fff1`, PMD mask `0xffff00df0000fff1`, cycle mask `0xfff0`, retired mask `0xfff0`, rest 0 | established | `0xff965350` |
| MEM_ATTRIB (5) | `0xf1` | established | `0xff965220` |
| PTCE_INFO (6) | base 0, counts `0x100000001`, strides 0 | established | `0xff965b40` |
| RSE_INFO (19) | 96 stacked registers, hints 0 | established | `0xff965bd0` |
| REGISTER_INFO (39) | set 0: `0x11117f2f00ff`, `0x7`; set 1: `0xeeee80d0ff00`, `0xfffffffffff8`; set 2: `0x3fb0307`, `0x307ff`; set 3: `0xfffffffffc04fcf8`, `0xfffffffffffcf802` | established | `0xff965a40` |
| DEBUG_INFO (11) | 4 instruction and 4 data breakpoint pairs; 2 and 2 when MSR 682 bit 0 is set (taken to be multithreading) | established; the bit's meaning inferred | `0xff980da0` |
| PROC_GET_FEATURES (17) | set 0: available `0x3170074000000000`, controllable `0x3170000000000000`, status from MSRs 534, 616, 640, 755, 1180; sets 1 to 15: status 1; set 16: available and controllable `0xe7`; set 17: `1`, `1`; set 18: available `0xf3efb`, controllable `0x3efb`; above 18: -8 | established | `0xff965610`, values `0xff96adb8` |
| BUS_GET_FEATURES (9) | available `0xbdf0000020000000`, controllable `0xbdb0000020000000`, status computed | established | `0xff960ee0` |
| HALT_INFO (257) | states 0, 2 and 3 implemented and coherent; see below | established | `0xff964470` |
| VERSION (20) | minimum (read in the code): PAL_A 7.00, vendor byte `0xff`, PAL_B = revision shifted left 8; current: read from the PAL image headers the FIT lists for this family, model and revision | inferred | `0xff972dd0`, `0xff972e40` |
| COPY_INFO (30) | size `0x300000`, alignment `0x100000`; the PROM does not copy PAL on family 0x20 | inferred | `0xff963c30` |
| LOGICAL_TO_PHYSICAL (42) | the SDM layout; values come from fuse and thread-state MSRs (763, 1167, 1176, 1180, 1182); see Cores and threads | unknown | `0xff968db0`, `0xff969700` |
| FIXED_ADDR (12) | the thread's `id`/`eid` pair, from MSRs 763, 1176, 1182 | unknown values | `0xff963de0` |

RM table 3-34 gives different performance-monitor figures (width 48, 4 pairs, masks `0x3FFF` and `0x3FFFF`, cycle and retired mask `0xF0`). The PAL's values are what software on this firmware sees.

### Caches (CACHE_INFO)

| Cache | config 1 | config 2 | Size, ways, line | Load / store latency | Write |
|---|---|---|---|---|---|
| L1I | `0x10001ff07060406` | `0x310c0c00004000` | 16K, 4, 64 bytes (stride 128) | 1 / none | |
| L1D | `0x0100010007060400` | `0x310c0c00004000` | 16K, 4, 64 bytes | 1 / 0 | write-through |
| L2I | `0x0b0007ff07070806` | `0x31110c00100000` | 1M, 8, 128 bytes | 7 / none | |
| L2D | `0x0b09050707070802` | `0x310f0c00040000` | 256K, 8, 128 bytes | 5 / 7 | write-back |
| L3 (per core) | `0x03010e0707070c03` | `0x31140c00c00000` | 12M, 12, 128 bytes, unified | 14 / 7 | write-back |

Established (table), matching the latencies in RM table 2-9. The PAL patches the L3 entry: ways = 12 minus the number of ways disabled in MSR 514 (bits 32 to 43 or 48 to 59), one MB per way. A 9 MB per core part therefore reports 9M and 9 ways, which is what the cpuinfo captures' sysfs shows.

### Halt states (HALT_INFO)

Eight entries in the SDM figure 11-14 layout. Entry 0 (light halt) = `0x3000000011f82260` (exit 8800 cycles, entry 4600). Entry 1 (halt) = 0, not implemented. Entries 2 and 3 = `0x3000000014502328` (exit 9000, entry 5200). Entries 4 to 7 = 0. The power field (bits 59:32, milliwatts) is then set to 75000 if MSR 1164 bits 19:12 are 100 or more (0 counts as 100), else 58000. The call spins with code `0x7100000300010018` if MSR 1164 bit 35 is set, so a model returns 0 there. FREQ_RATIOS spins the same way (code `0x7100000500010018`).

## Model-specific instructions and registers in PAL_B 9.68

A static scan of the whole image finds 143 M-unit and 49 B-unit words that the architecture reserves (counts as in [the cross-vendor comparison](../../software/firmware/snprom/pal/cross-vendor.md)), `cpuid[3]` as the only CPUID register read (25 sites), 161 constant `msr[]` indices and 480 `msr[]` accesses whose index is computed. A static scan does not show which of them run on a given boot, so the boot-path list is **unknown**; a trace of PAL_A and PAL_B from reset would settle it.

Indirect MSR reads follow one protocol: see [the next section](#msr-690-bit-48-and-msr-1167-the-indirect-read).

The B-unit word `0x48000000` behaves in the code like `rfi`, except when `cr.iip` = `0xff000000`, where it calls a service inside the processor (inferred); [every use is classified with the PROM](../../software/firmware/snprom/itanium-family-0x20.md#every-other-use-of-the-word).

### MSRs 1225, 1552 and 1632 to 1635 are not used

| Fact | Rating |
|---|---|
| PAL_B 9.68 and 1.14 and PAL_A 7.46 and 1.08 make no `msr[]` access with a constant index of 1225, 1552 or 1632 to 1635, directly or as the register selected through `msr[1167]`. The same scan finds 1225, 1552 and 1632 to 1635 in the Madison PAL_B 5.73 and 2.25 of the same image | established |
| The scan takes each access's index from the last constant before it in the listing. It leaves 330 of 5041 accesses unresolved in 9.68 and 330 of 5975 in 1.14 (computed indices). Apart from one access it resolves wrongly across a branch target (9.68 `0xff9bbd00`), the highest index it finds is 1713 | established as the scan's limit |
| Family `0x20` PAL does not use these registers, so there is no access that depends on CPUID family or model. The constants 1552 and 1632 or 1633 that appear in 9.68 and 1.14 are not used as MSR indices | inferred |
| SAL and EFI access no MSR: no `msr[]` form in the expanded runtime, EFI, `0x13` or driver code, and those in a flat listing of SAL_A and SAL_B are data | established |
| The generic PAL_A, which both families run, writes `msr[212]` = 0 and `msr[1225]` = 4 (`0xffff83c0`, `0xffff83d0`) before its `br.ia` at `0xffff83ec`, and reads `cpuid[3]` only afterwards (`0xffff8400`). A Montecito model must accept both writes | established as code |
| Whether a family `0x20` part implements any of these registers | unknown |

### MSR 690 bit 48 and MSR 1167: the indirect read

The sequence is: clear MSR 690 bit 48, write the register's index to MSR 1167, `srlz.d`, read `msr[index]`, retry if bit 48 reads 1, then set it (established; the boot wait in PAL_A 7.46 at `0xffad7a30`, in 1.08 at `0xffae2d40`).

| Fact | Rating |
|---|---|
| Every constant-index write of MSR 690 that touches bit 48 is one of this pair, a clear before and a set after: 33 and 33 in PAL_A 7.46, 46 and 46 in PAL_A 1.08, 210 and 210 in PAL_B 9.68. The general read routine (PAL_A 7.46 `0xffae24a0`) does the same on bit 48 within the byte at bits 55:48 | established |
| Bit 48 is software state: it reads 1 after the access when something else ran the whole sequence in between and may have left MSR 1167 pointing elsewhere. Plain read/write storage satisfies the code | inferred |
| Whether hardware also sets bit 48, and whether MSR 690 and 1167 are per thread | unknown |
| MSR 1167 read through itself (index 1167) has bit 15 tested (`0xffadfacc`, `0xffadfdbc`), so it does not simply return the last value written, which would have bit 15 clear | inferred |

A nested handler's source or a trace with an interrupt inside the sequence would settle who sets bit 48.

### MSR 1166 bit 0: a hardware semaphore

| Fact | Rating |
|---|---|
| Every constant-index read of MSR 1166 in PAL_A 7.46 (6), PAL_A 1.08 (6), PAL_B 9.68 (45) and PAL_B 1.14 (48) tests bit 0 only and spins until it is 1. Every constant-index write (6, 6, 47, 49) stores `r0` | established |
| The pattern is wait, read-modify-write of configuration registers (among them 514, 1171, 1176, 1180, 1182), write 0. PAL_A's first wait clears fields of MSR 1180 and then writes 0 (`0xffad7a30` to `0xffad7b20`) | established |
| Bit 0 reads 1 when the reader has been given the semaphore, and writing 0 releases it. PAL never writes 1, and PAL_A makes no write of it before its first wait | inferred |
| It guards [MSR 1180](#msr-1180-and-msr-1182-what-the-two-cores-of-a-socket-share), which the two cores of a socket use to meet, so both cores see one semaphore | inferred |
| Specification update 251141-063 erratum 192 (p. 83) has a "thread semaphore" that PAL releases before entering low power. Earlier rounds took it to be this register. [MSR 432](#msr-432-the-lock-between-the-two-threads) is a lock between threads and fits the name too; which one the erratum means | unknown |
| Whether the read itself takes the semaphore or the processor grants it some other way, its value at reset, and its scope | unknown |

A model with one core and one thread can return 1 always. With more, returning 1 to one holder until that thread writes 0 is consistent with the code; nothing shows what real hardware returns to the others. A 9000-series PAL document, or reads of MSR 1166 from two threads of a part, would settle it.

### MSR 432: the lock between the two threads

PAL takes this lock by reading it. Addresses are PAL_B 9.68's unless marked.

| Fact | Rating |
|---|---|
| Bit 0 says the lock is held and bit 1 holds the owner, compared with `msr[763]` bit 0 | established for the compare |
| Wait loop (`0xff9b0a70` to `0xff9b0b1c`, 1.14 `0xffa7a950` region): while bit 0 is set and bit 1 names the other thread, read again. If bit 1 names this thread, spin for ever with a [code](#pal-spin-codes) ending `000d`. All such spins follow a read of 432 (PAL_A 7.46: 4 sites, 1.08: 4, PAL_B 9.68: 42, 1.14: 43) | established |
| Check: read 432 and spin with a code ending `0019` unless it is 1 \| (`msr[763]` bit 0) << 1, that is, held by this thread (`0xff9b4760` to `0xff9b478c`). All such spins follow a read of 432 (18, 21, 70, 87 sites) | established |
| Every write of 432 with a constant index stores 0, in all four images (7, 7, 49 and 51 writes). No software write makes bit 0 read 1 | established for constant indices; writes through a computed index were not resolved |
| A read that finds bit 0 clear returns 0 and takes the lock for the reading thread; later reads return 1 \| thread << 1 until a write of 0 releases it. Nothing else explains a check that passes after only reads | inferred |
| A path that must cope with already holding it saves that in `msr[690]` bit 44 and then does not release (`0xff9553e0` to `0xff9554bc`), which fits | established as code |
| Its value at reset (free, presumably) and its scope beyond the two threads | unknown |

The check at `0xff9b4760` runs only when `msr[682]` bit 7 is set and `msr[690]` bit 43 is clear. A model that returns plain storage fails it (0 read where `0x1` is expected), and one that returns a constant 1 makes thread 0 spin in the next wait loop (`0xff9b0af0` code `0x710000820001000d`, 1.14 `0xffa7a9d0` code `0x710000840001000d`). Read-takes, write-0-releases satisfies the code, with one thread or two. It rests on this code alone. Two reads of MSR 432 on a part, the second from the other thread, would settle it.

In the meeting on [MSR 616](#msr-616-bit-31-the-two-threads-meet), thread 1 releases this lock and thread 0 waits to take it.

### MSR 1180 and MSR 1182: what the two cores of a socket share

PAL numbers the logical processors of a socket as core * 2 + thread. Addresses are PAL_B 1.14's unless marked.

| Fact | Rating |
|---|---|
| The thread is `msr[763]` bit 0. The core is bit 15 of `msr[1167]` read through itself (write 1167 to 1167, read `msr[1167]`): PAL forms core << 1 \| thread from the two and sets that bit of `msr[1180]` bits 57:54 around a halt (`0xffa4d9d0`, 9.68 `0xff981a60`), and PAL_A records per-core flags by the same test (7.46 `0xffadfad0`) | inferred |
| `msr[1180]` bits 17:14 disable logical processors; PAL counts the zeros (9.68 `0xff9697ac`) | established as code, the meaning inferred |
| `msr[1182]` bits 4:3 disable cores, bit 3 core 0 and bit 4 core 1. LOGICAL_TO_PHYSICAL reports 2 cores a socket only when both stay 0 after PAL writes them as 0 (9.68 `0xff969de0` to `0xff969ec6`). PAL itself sets them from `msr[1180]` bits 51:49 (9.68 `0xff96ff1c`) | established as code; which bit is which core is inferred |
| The same procedure reports 2 threads a core when `msr[1164]` bit 28 is 0 and 1 when it is 1 (9.68 `0xff969d4c`), so that bit disables multithreading | established as code, the meaning inferred |

#### Bit 21: core 0 waits for core 1

This is the meeting at `0xffa7bb40` (9.68 `0xff9b1900` to `0xff9b199c`). Only software sets the bit: PAL on the other core.

| `msr[763]` bit 0 | Core (bit 15 above) | What it does |
|---|---|---|
| 1 | either | skips the whole meeting |
| 0 | 1 | takes `msr[1166]`, sets 1180 bit 21, releases, then reads 1180 until the bit is clear (`0xffa7b9c0` to `0xffa7bb3c`) |
| 0 | 0 | reads 1180 until bit 21 is set, takes `msr[1166]`, clears it, releases (`0xffa7bb40` to `0xffa7bd2c`) |

| Fact | Rating |
|---|---|
| The table | established as code, the core numbering inferred |
| The meeting is skipped when `msr[1182]` bit 3 or 4 is set (`0xffa7b73c` to `0xffa7b74c`, 9.68 `0xff9b165c`), and by 1.14 also when `msr[1180]` bit 52 is set (`0xffa7b66c`) | established |
| `msr[1153]` bits 17:16 must be 2, else PAL spins (`0xffa7b7ec`) | established |
| With `msr[1152]` bit 8 set, the core test is not made and both cores take the waiting side (`0xffa7b89c`) | established as code; when that happens is unknown |

A second thread does not end this wait; a second core does. A model of a one-core part can make `msr[1182]` bit 4 read 1, even after a write of 0: PAL then skips the meeting and reports one core. That rests on this code alone. A model of two cores needs 1180 and 1166 shared by the pair and bit 15 of the self-read of 1167 set on core 1.

#### Every write of MSR 1180 with a constant index

No write uses the `msr[1167]` protocol: that only selects reads. Writes through a computed index were not resolved. All are read-modify-write.

| Bits | PAL_A 7.46 | PAL_A 1.08 | PAL_B 9.68 | PAL_B 1.14 |
|---|---|---|---|---|
| 21 and 22 cleared at start (7.46 also 53:52, 59:58) | `0xffad7b10` | `0xffae2e10` | | |
| 21 set | | | `0xff948c86`, `0xff9b1836`, `0xff9b3c56`, `0xff9b6cb6` | `0xffa11086`, `0xffa4fd96`, `0xffa7ba76`, `0xffa7e126` |
| 21 cleared | | | `0xff948f16`, `0xff9b1ac6`, `0xff9b3ee6`, `0xff9b6f46` | `0xffa11316`, `0xffa50026`, `0xffa7bd06`, `0xffa7e3b6` |
| 22 set, cleared | | | `0xff948706`, `0xff948996`; `0xff9495a6`, `0xff949836` | `0xffa10906`, `0xffa10b96`; `0xffa11d06`, `0xffa11f96` |
| 49 (core 0) or 51 (core 1) | `0xffadfb80` | `0xffaeb4f0` | `0xff96ef60` | `0xffa39d20` |
| 15 and 55 (core 0) or 17 and 57 (core 1) | `0xffadfe80` | `0xffaeb950` | `0xff96f260` | `0xffa3a180` |
| 57:54, the halted thread's bit set, cleared | | | `0xff981b80`, `0xff9829c0` | `0xffa4daf0`, `0xffa4eac0` |
| 15:14, 17:16, 55:54, 57:56 | | | `0xff9af720`, `0xff9afa60`, `0xff9afdf0`, `0xff9b0080` | `0xffa79580`, `0xffa79a20`, `0xffa79da0`, `0xffa7a030` |
| 7:0, 8, 61:60 and other fields | | | `0xff96b960`, `0xff96c110`, `0xff96d240`, `0xff96d9d0`, `0xff96fb86`, `0xff96fe60`, `0xff973f60`, `0xff9ae546`, `0xff9af290` | `0xffa21670`, `0xffa36150`, `0xffa36980`, `0xffa37d70`, `0xffa3aaa6`, `0xffa3ad80`, `0xffa3ef40`, `0xffa50a60`, `0xffa785a6`, `0xffa78f50` |

In PAL_B the four bit-21 routines of 1.14 are for thread 0: those at `0xffa11086`, `0xffa4fd96`, `0xffa7ba76` and `0xffa7e126` branch past for thread 1 (`0xffa10cbc`, `0xffa4f9cc`, `0xffa7b6ac`, `0xffa7dd5c`), and so do 9.68's at `0xff948a1c`, `0xff9b15cc` and `0xff9b39ec`. The guard of 9.68's `0xff9b6cb6` was not traced.

### MSR 684 bits 11:8: a position PAL steps to 10

PAL_B 9.68 `0xff9b25d0` to `0xff9b269c`, 1.14 `0xffa7c850` to `0xffa7c91c`.

| Fact | Rating |
|---|---|
| The loop ends when `msr[684]` bits 11:8 read 10. Each pass writes `msr[682]` with bit 48 clear and bit 49 set, writes `msr[684]` with bits 42 and 48 set and bit 49 set when the field is below 10, clear when above, then clears bit 48. Afterwards it clears `msr[682]` bits 49:48 | established |
| Bits 11:8 are a 4-bit position that hardware moves one step for each pulse of bit 48, up when bit 49 is set and down when clear | inferred |
| No write of 684 changes bits 11:8: all are read-modify-write of bits 36, 42, 43, 48 and 49. So no software writes the 10 | established for constant indices |
| Both threads run the loop: thread 0 first changes `msr[529]` and `msr[16]`, thread 1 skips that, and both return to the loop's start (9.68 `0xff9b25b0`, 1.14 `0xffa7c830`) | established |
| What the position controls (a clock or voltage setting would fit), its reset value, and whether 684 is per thread or core | unknown |

A model can read 10 in bits 11:8, or step the field as above. Both rest on this code alone. An Intel PAL or platform document naming the register, or a read of it on a part, would settle the meaning. The other thread has no part in ending the loop.

### PAL spin codes

Where PAL gives up it loads a constant into `r30` and branches to itself (one bundle: two `nop.m 0x7100` and the branch). Every code in the four images is a literal `movl`; nothing assembles one.

| Bits | Content | Rating |
|---|---|---|
| 63:56 | `0x71` | established |
| 47:32 | a number for the site; the same routine has different numbers in 9.68 and 1.14 | established |
| 31:16 | 1 | established |
| 15:0 | a class: `000d` the [thread lock](#msr-432-the-lock-between-the-two-threads) is already held by this thread, `0019` it is not held by this thread. Others (`0012`, `0018`, `001e` among them) were not classified | established for the two sites' tests, the reading inferred |

The exception vectors use `r30` for another purpose, loading the vector offset.

### MSRs 520 to 522 and the word `0x108000000`

The M-unit word is the one PAL_B uses to halt, and PAL also executes it after array commands (PAL_A 7.46 has 41, 1.08 has 45). Itanium 2 does the same with `msr[1546]` ([PAL instructions](../../software/firmware/snprom/pal-instructions.md#61-the-m-word-0x108000000-and-the-cache-array-command)).

| Fact | Rating |
|---|---|
| Code writes an operand to `msr[520]` (and `msr[521]` or the registers from `msr[576]` for data), a command with bit 63 set to `msr[522]`, `srlz.d`, then the word | established |
| Command bits 63:56 take `0x82`, `0x83` and `0x84`. After a `0x82` command the code reads `msr[521]` and splits it into fields (`0xffade2c0` to `0xffade310`); before the matching `0x83` command it builds `msr[521]` from the same fields (`0xffade33c` to `0xffade370`) | established |
| `0x82` reads an array entry, `0x83` writes one, and `msr[520]` selects it | inferred |
| At `0xffae0e20` the code clears `msr[514]` bits 31:29, sets bit 8, writes `msr[521]` = 0, `msr[520]` = `0x1ffffffff` and command `0x8406001030700000`, executes the word (`0xffae0ef6`) and clears bit 8 | established |
| That command writes zero to every entry of the array that `0x8206001030700000` and `0x8306001030700000` read and write. Which array it is | inferred; the array is unknown |
| The word performs or waits for the armed command. It does not raise Illegal Operation on family `0x20`, although the architecture reserves it | inferred |
| It is the model-specific instruction that erratum 192 calls `halt.mf`, which a "Disable Model Specific Instruction" bit can turn into a General Exception | inferred |
| Where that disable bit is. The halt path sets MSR 690 bit 45 around the word, but the array commands run it without doing so | unknown |

A model that does not model the arrays can treat the word after a command with bit 63 set as complete at once. It should return 0 from the data registers after a `0x82` command as a stated approximation. The halt form (`msr[522]` = bit 62, MSR 690 bit 45) is a wait for interrupt ([the halt path](#the-halt-path)).

### The L3 lines PAL_B installs before memory

PAL_B writes a few lines into an on-chip array with the commands above and then loads from physical addresses that no memory backs. Addresses here are PAL_B 1.14's, at `0xffa00000`, unless marked 9.68.

| Field | Fact | Rating |
|---|---|---|
| `msr[520]` | bits 12:0 the line index, bits 16:13 the way | established (`0xffa1af50`, `0xffa1a670`) |
| Data, command `0x8304002000800000` with 96 in bits 47:40 | 16 quadwords, one 128-byte line, in `msr[576..579]`, `[584..587]`, `[592..595]` and `[600..603]`. PAL_B writes zeros here | established |
| Tag, command `0x8306001030700000`, in `msr[521]` | bits 2:0 state (2 to install, 0 to remove), bits 9:3 seven parity bits over the tag and state, bits 21:10 another field (0 here), bits 53:24 the tag | established |
| The array | L3: 13 index bits are 8192 sets of 128 bytes, 1 MB a way, and the way used is the last of the 12 less those `msr[514]` disables | inferred |
| The tag | physical address bits 49:20, so `0xf000` is `0xf00000000` | inferred |
| State 2 | which coherence state it is | unknown |

The parity calculation gives `0xf000000082` for tag `0xf000` in state 2.

The routines below run when `msr[622]` bit 6 is clear (`0xffa83ca0`).

1. `0xffa81610` (9.68 `0xff9b71c0`) installs sets 0 to 4 of the highest enabled way (11 on a 12 MB part) with tag `0xf000`, maps `0xf00000000` with a 256 KB data translation and loads nine quadwords with two pointers stepping 128 bytes, from `0xf00000000` and from `0xf000000c0`, the highest at `0xf00000240` (`0xffa81876` to `0xffa818c6`, 9.68 `0xff9b7426` to `0xff9b7476`). The lines are not removed.
2. 1.14 only: `0xffa81260` installs sets 0 to 7 with tag `0xf100`, loads eight quadwords 128 bytes apart from `0xf10000000` to `0xf10000380`, in physical mode, and removes the lines.

The loaded values are not used (established). So the region touched is 640 bytes at `0xf00000000` and, on 1.14, 1 KB at `0xf10000000`, not a large cache-as-RAM window; no other `movl` in 1.14 names an address in either (established for constants; a computed address would not show). The other loop in the first routine (`0xffa818f0`) inserts 128 translations and touches no memory. The line and way sizes match the L3 entry under [caches](#caches-cache_info). Why PAL does this is unknown.

A model that has no cache array needs reads of these lines to complete: RAM at those addresses that returns what the data commands wrote stands in for it. Only this code supports that.

### MSR 1163: a free-running count

| Fact | Rating |
|---|---|
| Read through `msr[1167]`; no constant-index write was found | established |
| Settle delays: after setting and clearing `msr[1171]` bit 1, PAL spins until it has advanced 100000 (`0xffa86230`, 9.68 `0xff9bc5f0`), and 30000 at a later `msr[1171]` change (`0xffa86630`, 9.68 `0xff9bcd92`) | established |
| The performance-index procedure (`0xffa381c0`) takes a type of 0 to 3, returns a fixed 100 before it has a start point, and records `msr[1163]` as that point (`0xffa38e10`). That it is PAL_GET_PSTATE (SDM vol 2, pp. 2:396 to 2:398) | inferred |
| The halt path reads it before and after the halt word and adds the difference to a per-processor total (`0xffa4dc80`, `0xffa4e6f0`; 9.68 `0xff981d30`, `0xff982730`), so it advances while the thread is halted | established for the code, the last clause inferred |
| Unit and rate. Nothing found converts it to time or compares it with `ar.itc`: no routine found reads both, and the time-weighted average only needs ratios | unknown |

The Resource Utilization Counter (`ar.ruc`) stops while a thread is inactive (SDM vol 2, section 3.3.4.3), so this is a different counter (inferred). A text search of the datasheet (314054-002), the reference manual (308065-001) and the specification update (251141-063) for a free-running counter finds only the thermal sensor's mode. Reading `msr[1163]` and `ar.itc` together on a part would give the rate. A monotonic count at any rate that reaches 100000 quickly satisfies this code, though it is not the hardware's rate.

### MSR 616 bit 31: the two threads meet

PAL_B spins on bit 31 at `0xffa85570` (9.68 `0xff9bb870`). The code's setter is software, the PAL on the other thread (inferred), not a hardware event or the `0x48000000` service (routine `0xffa853d0`):

| Step | `msr[763]` bit 0 = 0 | `msr[763]` bit 0 = 1 |
|---|---|---|
| Only if `msr[755]` bit 16 is set | waits for bit 31 to be 1 | sets bit 31, writes `msr[432]` = 0 |
| Then | [takes the lock](#msr-432-the-lock-between-the-two-threads) `msr[432]`, clears bit 31, releases it | waits for bit 31 to be 0 |

| Fact | Rating |
|---|---|
| The table above | established |
| `msr[763]` bit 0 numbers the two threads of a core, and `msr[616]` is shared between them | inferred |
| PAL_B 1.14 has four more copies of the handshake (from `0xffa7b410`, `0xffa7be40`, `0xffa7dac0`, `0xffa7e4f0`) and PAL_A one (7.46 `0xffadb6b0`, with the set at `0xffadb7c0` and the clear at `0xffadb950`; 1.08 from `0xffae6ac0`). PAL_A's start-up clears the bit (7.46 `0xffad7990`, 1.08 `0xffae2ca0`). These are the constant-index writes of bit 31 found | established |
| PAL_A sets `msr[755]` bit 16 early (the OR of `0x8000800010000`, 7.46 `0xffad7d30`, 1.08 `0xffae30a0`) and code on the way out clears it (7.46 `0xffae0110`, 1.14 `0xffa3a410`) | established |
| What an Itanium with one thread per core does here | unknown |

A model with one thread per core has nobody to set the bit. The code expects two threads. Reading `msr[755]` bit 16 as 0 skips the handshake, which is not what the hardware does; the other readers of that bit were not all read.

### The halt path

PAL_HALT (`0xff964230`) takes state 2 or 3. PAL_HALT_LIGHT (`0xff964740`) returns 0 without halting when MSR 673 bits 60 and 61 are both set, else halts as state 3. Both reach the body at `0xff981660`. Established as code; the meanings of the bits are inferred.

- It writes `msr[529]` bits 43:42 (the role Madison's `msr[1553]` bits 43:42 play, see [PAL instructions](../../software/firmware/snprom/pal-instructions.md)).
- It arms with `msr[522]` = bit 62, sets `msr[690]` bit 45, then executes the M-unit word `0x108000000` at `0xff982166`: the same encoding as Madison's halt word. It clears `msr[690]` bit 45 afterwards.
- It uses the B-unit word `0x048000000` twice (`0xff9817bc`, `0xff9818fc`).
- MSRs on the path: 258, 259, 432, 522, 529, 537, 612, 616, 640, 682, 683, 684, 688, 690, 759, 763, 765, 1163, 1166, 1167, 1171, 1180. It waits on `msr[1166]` bit 0, takes the [thread lock](#msr-432-the-lock-between-the-two-threads) `msr[432]` (spin codes such as `0x7100000e00010019`), and re-sends pending interrupts to itself from `msr[688]` bits 42 to 45 and `msr[683]` bit 4.

Linux's light halt therefore ends in an instruction a model must implement as a wait for interrupt. The stock PROM's own PAL entry shim answers halt calls with success, without halting, on every CPU except `cpuid[3]` bits 39:16 = `0x002000`, so Montvale does not reach this path there ([PAL instructions](../../software/firmware/snprom/pal-instructions.md)).

## Frequency ratios

PAL_FREQ_RATIOS returns each ratio as numerator in bits 63:32 and denominator in bits 31:0: processor in `r9`, bus in `r10`, ITC in `r11`. The MSRs are read through `msr[1167]`. Addresses are PAL_B 9.68's, then 1.14's.

| Result | How PAL forms it | Rating | Where |
|---|---|---|---|
| bus | constant 1/1 | established | `0xff971320`, `0xffa3c280` |
| ITC | numerator from `msr[1176]` bits 31:28 (9.68: codes 0 to 10 give 6 to 16; 1.14: codes 4 to 14 give 5 to 15; else -3). Denominator from `msr[1165]` bits 4:3: 4, 8, 16 or 32 | established | `0xff971350`, `0xffa3c2b0`; tables `0xff971654` and `0xff97164c`, `0xffa3c5b4` and `0xffa3c5ac` |
| processor, core code 0 | the core code is `msr[1164]` bits 11:6 when `msr[1171]` bits 5:4 are 0 or 1, else bits 5:0. Result is (multiplier x bus MHz) / bus MHz, the multiplier as in the ITC numerator. Bus MHz is 200 unless `msr[1176]` bits 26:22 select another (codes 2 to 6: 200, 7 to 11: 267, 12 to 16: 333, 17 to 21: 400) | established | `0xff970b80`, `0xffa3baa0`; table `0xff971618`, `0xffa3c578` |
| processor, other core codes | core MHz from a table (code n: 800 + 100 x (n - 3), with special entries such as 1420) / bus MHz. With `msr[1176]` bits 26:22 at 0 or 31 the bus code comes from bits 31:28, for the 1.4 and 1.6 GHz codes only | established | tables `0xff9715b0`, `0xff9715e4`; `0xffa3c510`, `0xffa3c544` |

`msr[1164]` bit 35 set makes the call spin, and `msr[1171]` bits 5:4 = 3 returns -3. No constant-index write in PAL changes `msr[1165]` bits 4:3 or `msr[1176]` bits 31:22 (writes of 1165 only set bit 2), so the hardware supplies them: inferred, since computed-index writes were not resolved. Whether they come from the A[21:17]# reset straps or from fuses is unknown. PAL_FREQ_BASE returns -1 (`0xff964100`).

The SHub 2 PROM's SAL takes the bus clock from the SHub, not from PAL:

| Fact | Rating |
|---|---|
| `SAL_FREQ_BASE` type 0 (handler `0xff5834e0`) returns the clock that `0xff420ce0` decodes from `SH2_FSB_POWER_ON_CONFIG` (`0x2001_0008`) bits 63:60: 0, 2, 4, 6 give 200, 266, 333.5, 400 MHz. Type 1 (ITC) returns -1 as the frequency | established |
| The PROM's own ITC rate is that clock times PAL's ITC ratio (`0xff425140`, `0xff425240`), or twice the clock if PAL fails (`0xff4254b0`) | established |

So the ITC runs at bus clock x multiplier / D. Where the multiplier is the real core multiplier, that is core clock / D with D = 4, 8, 16 or 32, never the core clock. This is the family `0x20` rule; the Itanium 2 PAL returns equal processor and ITC ratios ([SMP and timers](../../software/firmware/snprom/smp-and-timers.md)).

| Part | D | Rating |
|---|---|---|
| 9140N (model 1) | 4: a cpuinfo capture shows 1.6 GHz with ITC 400 MHz, and another model 1 machine 1669 MHz with 416.875 MHz (333.5 x 5 / 4) | inferred (captures not known to be SGI machines) |
| 9050 (model 0) | 4 | inferred from the model 1 captures and the PROM's fallback; no model 0 capture read |

For a 1.6 GHz part with a 400 MHz ITC on a 400 MT/s bus a model supplies: SHub `0x2001_0008` bits 63:60 = 0; `msr[1165]` bits 4:3 = 0; `msr[1176]` bits 31:28 = 2 for PAL_B 9.68 (model 0) or 7 for 1.14 (model 1), bits 26:22 = 0; `msr[1164]` bits 11:0 = 0 and bit 35 = 0; `msr[1171]` bits 5:4 = 0. PAL then returns processor 1600/200, bus 1/1 and ITC 8/4.

### MSR 1176 bits 31:28 by part

The ITC multiplier PAL reports is the core clock over the bus clock: PAL_B 9.68 reads code + 6 (codes 0 to 10), 1.14 reads code + 1 (codes 4 to 14). Every code below is **inferred** from that decode and Intel's published clocks; none was read from a part. The ratio is set at reset from the bus frequency the platform gives (datasheet 314054-002, section 2.7), so a part run on the slower bus holds the code for that bus. Bus clocks are 200, 266.67 and 333.33 MHz for 400, 533 and 667 MT/s.

| Parts | Core, bus | Code | Rating |
|---|---|---|---|
| 9010, 9030, 9040, 9050 | 1.6 GHz, 533 MT/s | 0 | inferred |
| 9050 (and 9010, 9030, 9040) on a 400 MT/s bus | 1.6 GHz | 2 | inferred |
| 9015 | 1.4 GHz, 400 MT/s | 1 | inferred |
| 9110N, 9140N, 9150N | 1.6 GHz, 533 MT/s | 5 | inferred |
| 9110N, 9140N, 9150N | 1.6 GHz, 400 MT/s | 7 | inferred |
| 9130M, 9140M, 9150M, 9152M | 1.66 GHz, 667 MT/s | 4 | inferred |
| 9020, 9120N | 1.42 GHz, 400 or 533 MT/s | | unknown: 1.42 GHz is not a whole multiple of either bus clock, and PAL has its own table entry for the core frequency |

Core clocks are on the cover of datasheet 314054-002. Bus speeds for the 9100 series are from Intel's "Itanium Processor 9100 Series" product brief; for the 9000 series, from Intel's product specification pages (retrieved January 2027). The 9015's page names 400 MT/s and lists 533 in its bus-speed field; only 400 divides 1.4 GHz evenly. No 9000-series part is 667 MT/s, which fits PAL_B 9.68 having no multiplier of 5.

## Interval timer

### A match that passed while `cr.itv` was masked

| Fact | Rating |
|---|---|
| The interrupt is raised when `ar.itc` equals `cr.itm` (SDM vol 2, section 3.3.4.2, pp. 2:32 to 2:33). With `cr.itv.m` = 1 an occurrence is discarded, not pended (section 5.8.3.6, table 5-12, p. 2:125), and local vector interrupts are edge triggered (Interrupt Architecture Guide 251350-001, section 2.2.2, p. 2-4). So unmasking after `ar.itc` has passed `cr.itm` raises nothing until the next equality | established as the architecture |
| A real Itanium 2 or Montecito does the same; no erratum on it was found in 251141-063 | inferred |

### Every PROM write of `cr.itv` and `cr.itm`

`shub2snprom.bin` was read flat, with the gzip SAL runtime, EFI, type `0x13`, type `0x23` and EFI driver components expanded. The EFI, `0x13`, `0x23` and driver components and both family `0x20` PAL_A images write neither register (established). Runtime addresses are link addresses in the expanded ELF.

| Writer | Where | What precedes an unmask | Rating |
|---|---|---|---|
| SAL `cpu_timer_cancel`: `cr.itv` = `0x10000` (masked) | runtime `0x168d0`, SAL_B `0xff4b4150` | masks only | established |
| SAL `cpu_set_interval_timer`, the only SAL unmask | runtime `0x16826`, `0x16840`; SAL_B `0xff4b40a6`, `0xff4b40c0` | `ar.itc` = 0, then `cr.itm`, then `cr.itv` | established |
| PAL interval timer self-test, each of 240 rounds | 9.68 `0xff9c9e66`, `0xff9c9e70`; 1.14 `0xffa936a6`, `0xffa936b0` | `ar.itc` = base + 100, then `cr.itv` unmasked, then `cr.itm` in the next bundle. If `cr.itv` was masked on entry, round one unmasks **before** rewriting `cr.itm` | established |
| The same test's exit: restores the saved `cr.itv` | 9.68 `0xff9ca010`, 1.14 `0xffa93850` | no `cr.itm` write; the vector is unmasked throughout the test, so this cannot unmask | established |
| PAL register test: saves, writes patterns, restores | 9.68 `0xff9c03e6` to `0xff9c06d6`, 1.14 `0xffa89c26` to `0xffa89f16` | `cr.itm` is written before `cr.itv` each time, with `psr.i` clear | established |
| PAL state restore | 9.68 `0xff962f66` (`cr.itm`), `0xff963436` (`cr.itv`), `ar.itc` at `0xff962880` | `ar.itc`, `cr.itm`, then `cr.itv` | established |
| PAL state restore | 1.14 `0xffa2ba46` (`cr.itv`), `0xffa2c726` (`cr.itm`), `ar.itc` at `0xffa2c010` | `cr.itv` first, then `ar.itc`, then `cr.itm` | established |
| `cr.itm` alone | 9.68 `0xff966526`, `0xff99f030`, `0xff9b7690` (0); 1.14 `0xffa30326`, `0xffa6d030`, `0xffa81ae0` (0) | | established |

- No site masks `cr.itv` and later unmasks it leaving `cr.itm` unwritten (established for the sites above). The callers of the PAL test and restore routines were not traced, so whether a boot runs them is unknown.
- The runtime's `cpu_timer_handler` re-arms by writing `ar.itc` = 0 alone (`cpu_reset_interval_timer`, runtime `0x16870`); `cr.itm` and `cr.itv` stay.
- The PROM's own tick does the same from flash: `0xff4254e0` calls `0xff4b40f0`, which writes `ar.itc` = 0 alone ([the erase loop it interrupts](../shub/shub2-to-shell.md#the-variable-store-erase-loop-and-the-tick-over-it)) (established).
- The Madison PAL_B images in the same PROM do mask `cr.itv` (5.73 `0xff88ea96`, 2.25 `0xff92f916`); their timer self-test writes the registers in the same order as 9.68's.

Linux (linux-sn2 `69571599c577`, `arch/ia64/kernel`) masks `cr.itv` in `fixup_irqs` (`irq.c`), `ia64_machine_kexec` (`machine_kexec.c`) and `cpu_init` (`setup.c`). It unmasks in `ia64_cpu_local_tick` (`time.c`): `cr.itv`, then a read of `ar.itc`, then `cr.itm`. `head.S` saves and restores `cr.itv` as it stands across a CPU's return to SAL. So Linux always rewrites `cr.itm` after an unmask (established as code).

## Unaligned FP loads

With `psr.ac` clear, the Montecito PAL self-test requires no fault for an 8-byte FP load at byte 1 of a 16-byte block, which crosses an 8-byte boundary, and requires a fault for one at byte 9, which crosses the 16-byte boundary ([the test](../../software/firmware/snprom/itanium-family-0x20.md#why-a-processor-gets-there-at-the-switch-to-ram)). Itanium 2 behaves this way: 4-byte and 8-byte FP loads may be unaligned within a 16-byte window (reference manual 251110-003, section 5.5, p. 42). The PAL code is established; that a 9000-series part does it is inferred from that code, and no Montecito document read states the window.

## PAL 520: the private range at 0x1000000

The SHub 2 PROM calls PAL procedure `0x208` (520, in the SDM's implementation-specific range) with a base, a size in `r30 + r31` and, to leave the mode, three zeroes ([why it matters](../shub/shub2-to-shell.md#4d-two-faults-when-two-processors-have-distinct-crlid)). The handler is in PAL_B 9.68 at `0xff971670`, PAL_B 1.14 at `0xffa3c5e0` and PAL_A 7.46's recovery PAL_PROC at `0xffadd3e0`; the addresses below are 9.68's.

| Fact | Where |
|---|---|
| Returns -2 for a base with a zero size or with bits 62:50 set, -6 for more than 1 MB per L3 way that `msr[514]` leaves enabled, -4 for more than 4 MB, -5 for a base not 1 MB aligned | `0xff971690` to `0xff97177c` |
| Installs tags with `msr[521]` (state 3, seven parity bits, tag = address >> 20), the index in `msr[520]`, command `0x8406` in bits 63:48 of `msr[522]`, then word `0x108000000` | `0xff971c20` to `0xff971f26` |
| Sets `msr[480]` bits 17, 32 and 33, bits in `msr[16]` and `msr[32]`, and `msr[616]` bit 41; marks the used ways in `msr[514]` bits 23:16, the way chosen from the thread number (`msr[763]` bit 0) | `0xff971a20` to `0xff971b40`, `0xff971cbc`, `0xff9720a0` |
| A second enable with `msr[616]` bit 41 set sets bit 52; a disable with bit 52 set only clears it, so the last of two leaves the mode | `0xff9718d0`, `0xff971b60`, `0xff972160` to `0xff9721b0` |
| The last disable clears the same bits | `0xff972370` to `0xff9724e0` |

All established as code in 9.68; 1.14 has the same entry checks and tag commands. That the result is RAM held in the calling core's own L3, unseen by other cores, is inferred from the code and from [what the PROM needs](../shub/shub2-to-shell.md#4d-two-faults-when-two-processors-have-distinct-crlid). Which of the three copies the PROM's early call reaches is unknown; `b1` at `0xff4b3cfc` on a running model names it.

## The processor id in r33

At the hand-off to SAL_A, `r33` is the SDM's processor identifier: `proc_id` in bits 15:0, the `id` and `eid` read-only masks in bits 39:32 and 47:40 (SDM vol 2, section 11.2.2.2). Family `0x20` PAL builds only bits 3:0 (masks 0), and does not read `msr[1559]`. PAL_FIXED_ADDR (PAL_B 9.68 `0xff963de0`) builds the same value.

Inputs, each but the first read by writing the index to `msr[1167]` and reading `msr[index]`:

| Name | Source |
|---|---|
| T (thread) | `msr[763]` bit 0, read directly |
| C (core) | `msr[1167]` bit 15, read through itself. Forced to 0 when `msr[1182]` bit 3 or 4 is set; also when `msr[1152]` bit 8 is set, in PAL_B 1.14 and PAL_A 1.08 only |
| b19, b20 | `msr[1176]` bits 19 and 20 |
| the layout bit | `msr[1176]` bit 17 |

| `r33` bit | `msr[1176]` bit 17 = 0 | bit 17 = 1 |
|---|---|---|
| 0 | b20 | C |
| 1 | b19 | b19 |
| 2 | C | b20 |
| 3 | T | T |

The layout is established as code; reading `msr[763]` bit 0 as the thread and `msr[1167]` bit 15 as the core is inferred, as in [what the two cores share](#msr-1180-and-msr-1182-what-the-two-cores-of-a-socket-share).

| Image | `msr[763]`, core bit, `msr[1176]` 20:19 | Bit 17 test and the deposits | Branch to SALE_ENTRY |
|---|---|---|---|
| PAL_B 9.68, first builder | `0xff9b481c`, `0xff9b48bc`, `0xff9b494c` | `0xff9b4a8c` to `0xff9b4acc` | `0xff9b4afc` |
| PAL_B 9.68, second builder (sets reason 0 at `0xff9b599c`) | `0xff9b5edc`, `0xff9b5f7c`, `0xff9b600c` | `0xff9b614c` to `0xff9b618c` | after `0xff9b6196` |
| PAL_B 1.14, first builder | `0xffa7ecec`, `0xffa7eeec`, `0xffa7ef7c` | `0xffa7f0bc` to `0xffa7f0fc` | `0xffa7f19c` |
| PAL_B 1.14, second builder (sets reason 0 at `0xffa7fcac`) | `0xffa801ec`, `0xffa803ec`, `0xffa8047c` | `0xffa805bc` to `0xffa805fc` | after `0xffa80676` |
| PAL_A 7.46, recovery check | `0xffad815c`, `0xffad81fc`, `0xffad828c` | `0xffad83cc` to `0xffad840c` | after `0xffad8486` |
| PAL_A 1.08, recovery check | `0xffae34dc`, `0xffae36cc`, `0xffae375c` | `0xffae389c` to `0xffae38dc` | after `0xffae3956` |

All established. The two builders in each PAL_B use the same formula; which one a cold reset takes was not traced. The other hand-offs in PAL_B are INIT and machine check.

PAL_A's `r33` goes only to SAL_A's recovery check. It does not pass the slice on to PAL_B, which reads the registers again (established). PAL_A's constant-index writes of `msr[1176]` change bit 14 or bit 18 (7.46 `0xffad8106`, `0xffadfc30`), not 17, 19 or 20; PAL_B's either set other bits or write back a saved value. So the hardware supplies those three (inferred; computed-index writes were not resolved).

SAL_A turns `r33` into `cr.lid` bits 24:23 as [the SHub 2 page](../shub/shub2-to-shell.md#4c-three-stops-after-found-n-objects-on-a-model) describes. With `SH2_PROCESSOR_TYPE` (`0x2_2011_0010`) reading 0, either of these gives slice 0 and slice 1:

| Choice | Slice 0 | Slice 1 (`cr.lid` = `0x800000`) |
|---|---|---|
| bit 17 = 0: the core number | `msr[1176]` bits 20:19 and 17 clear, `msr[1167]` bit 15 = 0 | the same `msr[1176]`, `msr[1167]` bit 15 = 1, `msr[1182]` bits 4:3 = 0 (and `msr[1152]` bit 8 = 0 on 1.14) |
| bit 17 = 1: as on Itanium 2 | `msr[1176]` bit 17 set, 20:19 clear (`0x20000`) | bits 17 and 20 set, 19 clear (`0x120000`); other bits as before |

With bit 17 = 0, two single-core sockets that differ only in b19 get slices 0 and 2, not 0 and 1. What a real 9000 or 9100 part holds in bit 17, what the bit means, and what `SH2_PROCESSOR_TYPE` reads beside one are unknown; reads of `msr[1176]`, of the register and of `cr.lid` on an Altix 4700 would settle them.

Itanium 2 is different: PAL_B 5.73 (`0xff848b22`, `0xff848b38`) and 2.25 (`0xff8e90f2`, `0xff8e9108`) set `r33` bits 3:1 to `msr[1559]` bits 21:19 (established). With the register reading 0, `cr.lid` bit 23 is then `msr[1559]` bit 20 and bit 24 is bit 19.

## Cores and threads

| Fact | Grade and source |
|---|---|
| A Montecito socket has up to 2 cores, each with 2 hardware threads; each core has its own L1, L2I, L2D and L3 | established, RM and datasheet 314054-002 |
| LOGICAL_TO_PHYSICAL returns logical count (bits 15:0), threads per core (23:16), cores per socket (39:32), physical package id (55:48); the second word thread id (15:0) and core id (47:32); the third the thread's `id`/`eid` | established, SDM vol 2 |
| With threading on, a 2-core part reports 4 logical, 2 threads, 2 cores; off, 2, 1, 2 | inferred from the layout |
| LOGICAL_TO_PHYSICAL returns -1 when `msr[1180]` bit 13 is clear and counts logical processors from [bits 17:14](#msr-1180-and-msr-1182-what-the-two-cores-of-a-socket-share); cores and threads per core come from `msr[1182]` and `msr[1164]`; two logical processors share a cache when 1180 bit 23 is set | established as code (`0xff969700`, `0xff968e40`, `0xff96cd40`), bit meanings inferred |
| The PROM's per-thread interrupt address: SAL_A writes `cr.lid` = slice << 23 (`0xff674b80`); the slice comes from two bits of the processor id, swapped (`0xff6747e0`, SHub register `0x220110010` choosing bits 2:1 or 3:2) | established as code |
| PAL's hand-off `id`/`eid` separates siblings by [`r33` bit 3](#the-processor-id-in-r33), which SAL_A uses for the slice only when `SH2_PROCESSOR_TYPE` is not 0. How siblings end up distinct when it reads 0 | unknown; trace a threaded boot |
| SAL reports one MADT local-SAPIC entry per CPU table entry, `id` = pid >> 8, `eid` = pid & 0xff; Linux brings up what is listed | established, [the OS hand-off tables](../../software/firmware/snprom/os-handoff-tables.md) |
| The PROM counts slices with LOGICAL_TO_PHYSICAL and parks extra threads in light halt until woken by interrupt vector 0 | established, [SMP and timers](../../software/firmware/snprom/smp-and-timers.md) |
| Linux groups CPUs from LOGICAL_TO_PHYSICAL and `SAL_PHYSICAL_ID_INFO`; threads are ordinary CPUs, and `CONFIG_SCHED_SMT` only informs the scheduler | established, `smpboot.c` |

The cpuinfo captures show both shapes. `256ia64-64n2s2c` (family 32, model 1, revision 1, 1669 MHz, ITC 416.875 MHz) and `128ia64-17n4s2c` ("Dual-Core Intel Itanium Processor 9140N", ITC 400 MHz) report 2 siblings per socket, core ids 0 and 1 and thread id 0: two cores, no second thread, whether by part or by firmware setting is unknown. `8ia64-2s2c2t` reports 4 siblings with 2 threads per core. That these captures come from SGI machines is not established.

## Byte order

Nothing model-specific: the held dual-core reference manual (308065-001) and the specification update have no text on byte order (searched `endian` and `PSR.be`). The rules are the architecture's.

| Fact | Rating |
|---|---|
| `PSR.be` (bit 1) selects the order of data references: 0 little-endian, 1 big-endian. It is in the user mask, so any privilege level can change it (`sum`, `rum`, `mov psr.um`). `PSR.up` beside it is the user performance monitor enable, not a byte-order bit (SDM vol 1 section 3.2.3, vol 2 table 3-2) | established |
| Instruction fetch and IA-32 data references are always little-endian (SDM vol 2 table 3-2) | established |
| The register stack engine has its own bit, `RSC.be`. The VHPT walker follows `DCR.be`, and every interruption loads `DCR.be` into `PSR.be` (SDM vol 2, table 3-5 and the register stack and VHPT chapters) | established |
| After reset `PSR.be` and `DCR.be` are 0 (SDM vol 2 section 11.2.2). SAL hands the OS loader `PSR.be` = 0, `DCR.be` = 0 and a little-endian `RSC`, runs little-endian itself, and a SAL call has `PSR.be` = 0 on entry and exit (SAL specification 245359-009, sections 3.2.4 and 8.1). A PAL procedure call also requires 0 (SDM vol 2, table 11-56) | established as the specifications |
| Family `0x20` PAL does switch to big-endian. PAL_A 7.46 and 1.08 run a SHA-1 loop between `sum 0x2` and `rum 0x2` (`0xffadc9c0` to `0xffadcd70`, 1.08 `0xffae7ed0` to `0xffae8280`). PAL_B 9.68 has predicated `sum 0x2` / `rum 0x2` pairs at `0xff986066`/`0xff986086`, `0xff9866f0`/`0xff986700`, `0xff986e60`/`0xff986e70`, `0xff989060`/`0xff9890b0` and `0xff9a2816`/`0xff9a2836` (1.14: `0xffa54066`, `0xffa546f0`, `0xffa54f20`, `0xffa57060`, `0xffa705e6` and their partners). So a model must honour `PSR.be` on data loads, or the hash comes out wrong (that consequence is a reading of the code, not observed) | established |
| The rest of the PROM stays little-endian. No `sum 0x2` or `rum 0x2` was found in code of SAL_B, the expanded SAL runtime, EFI or its drivers (SAL_B's listing hits sit in data). The `cr.dcr` writes in `shub2snprom.bin` restore a saved value, set bit 2, store `r0` or belong to the PAL register test, which writes patterns and restores. Read from a flat `objdump` listing; `mov psr.l` with a computed value was not traced | inferred |
| Linux runs little-endian: its one `cr.dcr` write in `cpu_init` leaves `IA64_DCR_BE` clear and no code in `arch/ia64` sets `psr.be`. A user process may set it: `IA64_PSR_UM`, which ptrace and signal return restore, includes `be` (linux-sn2 `69571599c577`) | established for that tree |

**Memory-mapped registers.** `PSR.be` governs uncacheable references like any other data reference, and the SDM defines no other swap (inferred). The Altix firmware and Linux therefore reach SHub registers little-endian (inferred; [SHub byte order](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides), [widget register halves](../shub_ii/README.md#how-the-itanium-sees-widget-registers)). Where a big-endian heritage chip needs swapping, the bridge does it: [PIC `swap_direct`](../pic/README.md#device-register-bit-19-swap_direct-which-level-swaps), [TIOCP `mem_swap`](../tiocp/README.md); [TIOCE has none](../tioce/README.md#byte-order-inferred). SN2 Linux copies the PIC device register's swap bit into its 32-bit translation entries and defines `PCI64_ATTR_SWAP` but never sets it (established, `pcibr_dma.c`).

## Errata and driver workarounds

Numbers and statuses are those of specification update 251141-063, whose tables for the 9000 series (section 3.5) and 9100 series (section 3.6) cover processor and PAL errata together. The SHub 2 PROM carries PAL_B 9.68 and 1.14, the newest releases in those tables (established). The rows marked Fixed carry no mark for 9.68 (9000) or 1.14 (9100), so this PROM's PAL has those fixes (established as the tables). They include 147 (`ar.itc` not initialised at reset), 161 (PAL_FREQ_RATIOS reports 1400 MHz for a 1.42 GHz part), 165 (hang when a code request completes during PAL authentication), 189 (wrong logical processor count on single-core parts) and 192 (General Exception from a corrupted model-specific-instruction disable bit).

Not fixed, and within reach of firmware, an OS or a model (all established as the document's text):

| No. | Series | Erratum |
|---|---|---|
| 8 | 9000, 9100 | `ptc.g` can deadlock on a two-processor system |
| 66 | 9000, 9100 | `PSP.cr` reads 0 at the INIT hand-off to SAL; software is to take it as 1 |
| 70 | 9000, 9100 | `br.ia` with `BSPSTORE` not equal to `BSP` may not fault (the PROM's use of `br.ia` at reset is [read here](../../software/firmware/snprom/boot-sequence.md#the-bria-sites-what-they-are-not-established-and-what-they-might-be-inferred)) |
| 80 | 9000, 9100 | A one-byte uncacheable access to a reserved part of the upper processor interrupt block can raise BINIT |
| 116 | 9000, 9100 | `ptc.e` may purge the other thread's translations |
| 123 | 9000, 9100 | With two threads, some illegal opcodes may not raise Illegal Operation |
| 174 | 9000, 9100 | PAL_CAR_INIT called in cacheable mode may lose cache-as-RAM lines |
| 230 | 9000, 9100 | PAL clears `PSR.mfl`, `mfh` and `pk` at the PALE_CHECK, PALE_INIT and PAL_PMI exits; use `IPSR` |
| 236 | 9000, 9100 | PAL_TEST_PROC phase one corrupts the protection key registers |
| 237 | 9000, 9100 | A load under 8 bytes may forward wrongly with `PSR.ac` set; clearing it avoids the case |

Machine-check, performance-monitor, lockstep, IA-32 and virtualisation errata are not listed. A model need not reproduce any of these: none is behaviour that firmware or Linux was found to depend on (inferred).

What software does for this family:

| Workaround | Rating |
|---|---|
| The stock PROM's PAL entry shim returns success from the halt calls without halting on every CPU but family `0x20` model 0 ([PAL instructions](../../software/firmware/snprom/pal-instructions.md)). Which problem that avoids is not stated there | established |
| The Linux workaround for McKinley erratum 9 is patched out unless the CPU is family `0x1f` model 0 (`patch.c`), and the Merced ones are built only with `CONFIG_ITANIUM`. No workaround naming Montecito or Montvale was found in `arch/ia64`; the family appears in its performance-monitor support | established for linux-sn2 `69571599c577`, by text search |
| Linux keeps its register stack kernel-entry workaround when PAL_RSE_INFO reports 96 or fewer stacked registers, as this PAL does. It is not tied to a numbered erratum here | established |
| Linux's handlers run with `PSR.ac` clear (`PSR_DEFAULT_BITS` is 0) and nothing in it calls PAL_TEST_PROC, so the kernel itself does not meet 237 or 236. A user process that sets `um.ac` can meet 237 | inferred |
| The SN2 workarounds for the node and I/O chips are not processor errata: [SHub](../shub/README.md#what-differs-on-shub-2-from-the-kernels-branches), [TIOCE](../tioce/README.md#register-access-workaround-established-provider-revision-a-only) | established |

Unknown: which problem the halt shim avoids, whether SGI's SAL applies 66 in its INIT handler, and whether the PROM's PAL_TEST_PROC call runs phase one and restores the keys. Reading those two SAL paths would settle the last two; an Intel or SGI note naming the shim's reason would settle the first.

## Unknown, and what would settle it

- `cpuid[3]` revision and `cpuid[4]` on a shipped Montecito Altix: its `/proc/cpuinfo`.
- The values a part holds in `msr[1165]` bits 4:3 and `msr[1176]` bits 31:22: reads on a part, or its cpuinfo for the resulting ratios ([frequency ratios](#frequency-ratios)).
- Which reserved words and MSRs run on the boot path: an instruction trace of this PAL from reset.
- The unit and rate of `msr[1163]`: it and `ar.itc` read together on a part.
- Reset values of the thread and fuse MSRs (763, 1176, 1180, 1182) and so LOGICAL_TO_PHYSICAL's values: read their consumers in PAL_A.
- Whether a read of `msr[432]` takes the lock: two reads on a part, the second from the other thread.
- What `msr[684]` bits 11:8 position: an Intel document naming the register.
- The values `SAL_PHYSICAL_ID_INFO` returns: read its SHub 2 handler; the SHub 1 reading found `r9` not written.
- The vendor strings, and the current-version word of PAL_VERSION: palinfo output from such a machine.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CPUID](#cpuid), [MSRs in PAL_B](#model-specific-instructions-and-registers-in-pal_b-968), [MSR 690 and 1167](#msr-690-bit-48-and-msr-1167-the-indirect-read), [MSR 1166](#msr-1166-bit-0-a-hardware-semaphore), [MSRs 520 to 522](#msrs-520-to-522-and-the-word-0x108000000), [L3 lines](#the-l3-lines-pal_b-installs-before-memory), [MSR 1163](#msr-1163-a-free-running-count), [MSR 616](#msr-616-bit-31-the-two-threads-meet), [MSR 432](#msr-432-the-lock-between-the-two-threads), [MSR 1180 and 1182](#msr-1180-and-msr-1182-what-the-two-cores-of-a-socket-share), [MSR 684](#msr-684-bits-118-a-position-pal-steps-to-10), [MSRs not used](#msrs-1225-1552-and-1632-to-1635-are-not-used) |
| reset values | Unknown for the MSRs: see [unknown](#unknown-and-what-would-settle-it) |
| bring-up sequence | [PAL procedures at boot](#which-pal-procedures-are-called-at-boot), [cores and threads](#cores-and-threads), [the processor id](#the-processor-id-in-r33) |
| interrupts | [Interval timer](#interval-timer); thread addressing under [cores and threads](#cores-and-threads); the rest is architectural (SDM vol 2) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and defines no descriptor format (RM 308065-001 describes none) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [PAL spin codes](#pal-spin-codes); machine-check behaviour not read |
| timing and ordering | [Cache latencies](#caches-cache_info), [halt latencies](#halt-states-halt_info), [frequency ratios](#frequency-ratios), [interval timer](#interval-timer) |
| revision differences | [CPUID](#cpuid) |
| software expectations | [PAL procedures at boot](#which-pal-procedures-are-called-at-boot), [returns](#what-this-pal-returns) |
| pixel formats and arithmetic | Not applicable: a general-purpose processor |
| algorithms | Not applicable: no device-specific hash, filter or checksum |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Which chips sit beside the CPU is a platform matter, see [SHub](../shub/README.md) |

Checklist: complete
