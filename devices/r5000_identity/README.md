# R5000 identity: PRId, FCR0, reset entries and cache geometry

This unit holds the constants for the R5000 processor's identity words, the values a cold reset and a warm entry set, the primary and secondary cache geometry, the joint TLB size and the physical address width, as the NEC VR5000 user's manual gives them. The constants are in [registers.toml](registers.toml), generated to [registers.md](registers.md). The reading, the sources, the grades and the unknowns are on [devices/r5000](../r5000/README.md); this page adds to them only the FCR0 field layout in the register map row below.

Also searched as: R5000 PRId, `0x2321`, `0x2310`, FCR0, implementation byte `0x23`, `COLD_RANDOM`, `COLD_WIRED`, `PHYS_ADDR_BITS`, `PRIMARY_SETS`, VR5000 identity, O2 R5000 `hinv` revision 2.1.

Nothing here was read from silicon. The observed identity words come from one public `hinv` capture of an O2 and are graded inferred in [registers.md](registers.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Config](../r5000/README.md#config), [Status](../r5000/README.md#status), [Joint TLB](../r5000/README.md#joint-tlb), [Cause, EPC, Count and Compare layouts](../r5000/README.md#cause-epc-count-and-compare-layouts), [LLAddr](../r5000/README.md#lladdr), [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu) and the constants in [registers.md](registers.md#constants). FCR0 is read-only: implementation `0x23` in bits 15:8, revision in bits 7:0 as major and minor nibbles, bits 31:16 reserved (NEC manual section 8.6.1, printed p. 187, Table 8-2). The part has no Config1 register (inferred from the manual's register figure) |
| reset values | [Reset entries](../r5000/README.md#reset-entries). The Config K0 and SE reset values and unset Status bits are undefined in the manual; any value an emulator loads for them is its own choice, not a reset value. The shipped software overwrites them before use, see [What software relies on after reset](#what-software-relies-on-after-reset) |
| bring-up sequence | [Reset signals and sequence](../r5000/README.md#reset-signals-and-sequence) and [Boot-mode stream](../r5000/README.md#boot-mode-stream) |
| interrupts | [Interrupts and the Interrupt register](../r5000/README.md#interrupts-and-the-interrupt-register) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and no descriptors. Its only inbound path is the external write to the Interrupt register, under Interrupts |
| byte order | [Byte order](../r5000/README.md#byte-order) |
| error behaviour | [Error behaviour](../r5000/README.md#error-behaviour) |
| timing and ordering | [Timing and ordering](../r5000/README.md#timing-and-ordering) |
| revision differences | [Revision differences and errata](../r5000/README.md#revision-differences-and-errata) |
| software expectations | [Software expectations](../r5000/README.md#software-expectations) |
| pixel formats and arithmetic | [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu): rounding mode, flush-to-zero and which operations raise Unimplemented Operation. There are no pixel formats |
| algorithms | [Joint TLB](../r5000/README.md#joint-tlb) (Random replacement, Wired entries) and [Error behaviour](../r5000/README.md#error-behaviour) (byte parity on the primary caches) |
| errata and driver workarounds | [Revision differences and errata](../r5000/README.md#revision-differences-and-errata) |
| board wiring | Unknown: which O2 module nets feed ModeIn, BigEndian, VccOk and Int*[5:0]; would be settled by an R5000 module schematic or a CRIME 1.1 specification (see [the connector page](../../platforms/ip32/cpu-module-connector.md)) |

Checklist: complete

## What software relies on after reset

O2 PROM 4.18, addresses as flash addresses. **Established** unless noted.

- **Config K0 and SE.** The first stage writes K0 = 3 (read at `0xbfc0063c`, write at `0xbfc00650`) and clears SE (`0xbfc01b3c`) before it uses a cache. No reset value of either field reaches a cache access.
- **Status.** Before the first full write (`0x34410080` at `0xbfc00634`) the PROM reads only bits 19 and 20 (`0xbfc003a8`), BEV (`0xbfc00588`) and SR (`0xbfc00604`). A cold reset defines BEV and SR, and bit 19 is reserved in the manual. The FPU clear at `0xbfc00458` to `0xbfc00518` saves and restores the old word, which the full write then replaces. A model can load zero into every Status bit the reset does not set.
- **Config1.** No Config read with select 1 is in the code of PROM 4.18, the IRIX 6.5.22 IP32 kernel, its standalone diagnostic and debugger, or the IP32 kernel link objects. Linux (db2ddb871435) reads it in neither its R5000 CPU probe nor its R5000 primary cache probe. What a part returns for select 1 is unknown, and none of the software read here depends on it.

## O2 secondary cache sizes

The R5000 O2 modules do not all carry the same secondary cache, and the identity words do not tell them apart. SS and SC are how Config says which.

| Module | Secondary | Config | Evidence |
|---|---|---|---|
| 200 MHz | 1 MiB | SC = 0, SS = 1 | [the R5000-200 module page](../../platforms/ip32/r5000-module.md) |
| 180 MHz with secondary cache | 512 KiB | SC = 0, SS = 0 | A published `hinv` listing headed R5000SC 180 MHz (sgidepot.co.uk, `hinv020.txt`): revision 2.1, FPU 1.0, PROM 4.13. **Established** for that machine |
| 180 MHz without | none | SC = 1 | A `hinv` listing posted 2001-06-19 (linux.org.ru, topic 92636): revision 2.1, FPU 1.0, PROM 4.0, no secondary cache line. **Inferred** from the missing line; a [stock list](../../platforms/ip32/cpu-modules.md) has a 180 MHz R5000PC module |

The Config column is **inferred** for all three rows: it applies the IRIX sizing rule (512 KiB shifted left by SS when SC is clear) to the printed sizes. No raw Config word from these modules is held.

## Cold read

Last read at f666f39590e6 on 2026-12-28, against the QEMU R5000 definition at 0530deaf1b40: 2 gaps fixed (the software's use of K0, SE, Status and Config1 before and after reset; the secondary sizes of the 180 MHz modules), 4 hardware-only.

The model has a Config1 register that the part does not, picks K0 = 2 and SE = 0 where the manual leaves them undefined, and builds only the 200 MHz module's 1 MiB secondary. No software read above can see the first three. The last is a choice of module; a model of a 180 MHz module takes SS and SC from the table.

- What a part returns for `mfc0` of Config select 1: a read on a part.
- The K0 and SE values after cold reset: a raw read on a part before firmware runs.
- The Status bits a cold reset leaves unset: the same read.
- The O2 module net wiring in the checklist: an R5000 module schematic or a CRIME 1.1 specification.
