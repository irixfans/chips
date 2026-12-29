# R5000 CP0: Config, Status, PageMask, LLAddr and FCR31 fields

This unit holds the field positions and masks for the R5000 processor's Config, Status, PageMask, LLAddr and FCR31 registers, as the NEC VR5000 user's manual lays them out. The constants are in [registers.toml](registers.toml), generated to [registers.md](registers.md). The reading of those five, the sources, the grades and most unknowns are on [devices/r5000](../r5000/README.md). This page adds the rest of what a model needs from CP0: the register list, exception entry, Wired and the cache tag registers, and what the O2 fixes. Only the five registers have constants here. The layouts of Index, Random, EntryLo0 and EntryLo1, Context, XContext, BadVAddr and EntryHi are tabled on the R5000 page under [Joint TLB](../r5000/README.md#joint-tlb), those of Cause, EPC, Count and Compare under [Cause, EPC, Count and Compare layouts](../r5000/README.md#cause-epc-count-and-compare-layouts), and CacheErr and ECC under [Error behaviour](../r5000/README.md#error-behaviour).

Also searched as: R5000 Config register, Config EC EP SB SS EW SC BE EM EB SE IC DC IB DB K0, Status XX CU FR RE BEV SR CE DE IM KX SX UX KSU ERL EXL IE, PageMask `0x01ffe000`, LLAddr, FCR31, `R5KCFG`, `R5KCP0`, VR5000 CP0, R5000 exception vectors, XTLB refill, Wired, TagLo, TagHi, CACHE op codes, R5000 O2 interrupt line, R5000SC 180 MHz secondary cache.

Nothing here was read from silicon. Page numbers are from the NEC *VR5000/VR5000A User's Manual*, U11761EJ6V0UM00.

## CP0 register list

The part implements registers 0 to 6, 8 to 17, 20 and 26 to 30. The manual reserves 7, 18, 19, 21 to 25 and 31, so it documents no Watch pair and no performance counters. Established (Table 1-1, printed p. 39). What an access to a reserved number does is unknown; a read and write of each on a part would settle it.

- **Wired (6):** bits 5:0, the rest reads zero. It is 0 after reset, and writing it sets Random back to 47. Established (printed p. 127).
- **ECC (26) and CacheErr (27):** see [Error behaviour](../r5000/README.md#error-behaviour).
- **TagLo (28) and TagHi (29):** 32-bit read/write. TagHi is undefined for both caches. Index Store Tag ignores the parity field and computes it. Established (printed pp. 132-134).

| TagLo format | Fields |
|---|---|
| primary | `PTagLo` 31:8 (physical address 35:12), `PState` 7:6 (0 invalid, 3 valid, 1 and 2 reserved), 5:1 undefined, `P` 0 (even tag parity) |
| secondary | `STagLo` 31:15 (physical address 35:19), 14:13 zero, `SState` 12:10 (0 invalid, 4 valid, others reserved), 9:0 zero |

## Processor modes

Status KSU is 0 for kernel, 1 for supervisor and 2 for user. EXL or ERL forces kernel mode. KX, SX and UX turn on 64-bit addressing for the matching space. Established (Table 6-1, printed p. 103). The table gives no meaning to KSU 3; a user-mode probe on a part would settle it.

The TLB has no multiple-match detection and no shutdown bit. Two matching entries give an undefined result without damaging the TLB. Established (section 6.1.2).

## Exception entry

Reset, soft reset and NMI go to `0xffffffffbfc00000`. Everything else goes to a base plus an offset. Established (Tables 7-10 and 7-11, printed pp. 157-158).

| Exception | BEV = 0 | BEV = 1 |
|---|---|---|
| TLB refill, EXL = 0 | `0xffffffff80000000` | `0xffffffffbfc00200` |
| XTLB refill, EXL = 0 | `0xffffffff80000080` | `0xffffffffbfc00280` |
| cache error | `0xffffffffa0000100` | `0xffffffffbfc00300` |
| all others | `0xffffffff80000180` | `0xffffffffbfc00380` |

With EXL set, a TLB refill takes the general vector and EPC is not updated (printed p. 145). Refill or XTLB refill is chosen by the space of the failing address and its KX, SX or UX bit, not by the current mode. This differs from the R4000. Established (printed pp. 158-159). The manual disagrees with itself on the supervisor segment at `0xffffffffc0000000`: the note says KX selects its vector, Table 7-12 says SX. Unknown: a refill there with SX and KX different would settle it.

Priority, highest first: reset, soft reset, NMI; then on the instruction fetch address error, TLB refill, TLB invalid, cache error, bus error; then overflow, trap, syscall, breakpoint, reserved instruction, coprocessor unusable and floating point; then on the data access address error, TLB refill, TLB invalid, TLB modified, cache error, bus error; interrupt last. Established (Table 7-13, printed p. 160).

## CACHE operation codes

Bits 17:16 of the instruction name the cache (0 primary instruction, 1 primary data, 3 secondary, 2 reserved) and bits 20:18 the operation. Without CP0 access the instruction takes Coprocessor Unusable. Unlisted combinations, uncached addresses and secondary operations with no secondary cache are undefined. Established (section 3.4, printed pp. 72-74).

| Code | Instruction | Data | Secondary |
|---|---|---|---|
| 0 | Index Invalidate | Index Writeback Invalidate | Flash Invalidate |
| 1 | Index Load Tag | Index Load Tag | Index Load Tag |
| 2 | Index Store Tag | Index Store Tag | Index Store Tag |
| 3 | | Create Dirty Exclusive | |
| 4 | Hit Invalidate | Hit Invalidate | |
| 5 | Fill | Hit Writeback Invalidate | Page Invalidate |
| 6 | Hit Writeback | Hit Writeback | |

Index Load Tag also uses the low address bits to pick the doubleword whose parity lands in ECC.

## What the O2 fixes

- **Interrupt lines.** CRIME reaches IRIX on IP2 alone, which is `Int*[0]` or Interrupt register bit 0. IP0 and IP1 are the software interrupts, IP7 is the Count/Compare clock, and the kernel treats IP3 to IP6 as stray. Established (IRIX 6.5.7 IP32 interrupt table; the 6.5.30 kernel dispatch is on [the CRIME page](../crime/README.md#interrupt-registers-0x10-to-0x28)). The CRIME 1.5 draft groups its causes onto IP2 to IP6, but it describes the R10000 board. Whether CRIME 1.1 drives an R5000 by pin or by external write is unknown; software cannot tell, and a CRIME 1.1 specification would settle it.
- **Timer interrupt.** Stream bit 11 is clear, so IP7 is the internal timer and `Int*[5]` does not reach it. Inferred: the PROM and IRIX both run their clock from Compare and IP7.
- **Count rate.** Half the pipeline clock, stream bit 18 clear. Inferred: the PROM and IRIX assume it and still print the rated clock, and a public Linux boot report measured a 100.25 MHz timer on a 200 MHz R5000 ([module page](../../platforms/ip32/r5000-module.md#product-and-specimen-evidence)). This narrows the open item on the R5000 page.
- **Secondary cache.** A 200 MHz module has 1 MiB, so SC = 0 and SS = 1. A published `hinv` listing of a 180 MHz R5000 O2 (PROM 4.13) prints 512 Kbytes, so SC = 0 and SS = 0 there. The sizes are established as printed; the Config values are inferred from the IRIX size rule.
- **Byte order.** Big-endian, BE = 1.
- **EC and EP.** No held source gives them. The PROM (4.8, 4.18) and IRIX 6.5.30 never read either, so a model may pick any legal code ([module page](../../platforms/ip32/r5000-module.md#proposed-tuple-and-unresolved-inputs)). A raw Config read on an identified module would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CP0 register list](#cp0-register-list), [CACHE operation codes](#cache-operation-codes), [Config](../r5000/README.md#config), [Status](../r5000/README.md#status), [Joint TLB](../r5000/README.md#joint-tlb), [Cause, EPC, Count and Compare layouts](../r5000/README.md#cause-epc-count-and-compare-layouts), [LLAddr](../r5000/README.md#lladdr), [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu) and the constants in [registers.md](registers.md#constants). The part has no Config1 register (inferred from the manual's register figure) |
| reset values | [Reset entries](../r5000/README.md#reset-entries). The Config K0 and SE reset values and unset Status bits are undefined in the manual; any value an emulator loads for them is its own choice, not a reset value |
| bring-up sequence | [Reset signals and sequence](../r5000/README.md#reset-signals-and-sequence) and [Boot-mode stream](../r5000/README.md#boot-mode-stream) |
| interrupts | [Interrupts and the Interrupt register](../r5000/README.md#interrupts-and-the-interrupt-register), [Exception entry](#exception-entry) and [What the O2 fixes](#what-the-o2-fixes) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and no descriptors. Its only inbound path is the external write to the Interrupt register, under Interrupts |
| byte order | [Byte order](../r5000/README.md#byte-order) |
| error behaviour | [Error behaviour](../r5000/README.md#error-behaviour) and [Exception entry](#exception-entry) |
| timing and ordering | [Timing and ordering](../r5000/README.md#timing-and-ordering) |
| revision differences | [Revision differences and errata](../r5000/README.md#revision-differences-and-errata) |
| software expectations | [Software expectations](../r5000/README.md#software-expectations) |
| pixel formats and arithmetic | [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu): rounding mode, flush-to-zero and which operations raise Unimplemented Operation. There are no pixel formats |
| algorithms | [Joint TLB](../r5000/README.md#joint-tlb) (Random replacement, Wired entries) and [Error behaviour](../r5000/README.md#error-behaviour) (byte parity on the primary caches) |
| errata and driver workarounds | [Revision differences and errata](../r5000/README.md#revision-differences-and-errata) |
| board wiring | Interrupt, timer and cache straps are under [What the O2 fixes](#what-the-o2-fixes). Unknown: which O2 module nets feed ModeIn, BigEndian and VccOk; would be settled by an R5000 module schematic or a CRIME 1.1 specification (see [the connector page](../../platforms/ip32/cpu-module-connector.md)) |

Checklist: complete

## Cold read

Last read at e51ee91bf67b on 2026-12-28: 11 gaps fixed, 14 hardware-only, 13 model approximations listed below.

The model read is QEMU `sgi-origami` 0530deaf1b40. Hardware-only gaps:

- Reset values the manual leaves undefined: K0, SE (and whether stream bit 12 loads it), CU, FR, KSU and PageMask.
- Whether Config bit 3 is writable.
- What an access to a reserved CP0 number does, including the Watch numbers 18 and 19.
- What KSU 3 means.
- Which of KX or SX picks the refill vector in the supervisor kernel segment.
- What XX clear does to integer MOVN, MOVZ, MOVF and MOVT.
- Which enable the FS flush honours, and rounding of results that do not trap.
- What Config SS code 3 does.
- Secondary index addressing, and secondary CACHE and parity behaviour.
- Which stream bit (12 or 15) sets secondary presence.
- Silicon errata for revision 2.1.
- The O2 module's EC and EP.
- The module nets for ModeIn, BigEndian and VccOk.
- Whether CRIME 1.1 interrupts by pin or external write.

Model approximations:

- K0 resets to 2 and SE to 0.
- Config bit 3 is read-only zero.
- Status resets to BEV and ERL only; CU, FR and KSU are zero.
- PageMask resets to 0.
- SS is fixed at 1 MiB, which fits the 200 MHz module but not the 180 MHz one.
- EC and EP are 0 on the O2 machine.
- WatchLo and WatchHi accept writes and never trap.
- A Config1 register exists as model metadata.
- A MIPS IV floating-point instruction with XX clear in user mode raises Reserved Instruction; the manual says Unimplemented Operation.
- LLAddr takes the physical address after a load-linked that hits the data TLB; Appendix F says virtual.
- There are no cache tags: CACHE operations have no effect and Index Load Tag returns nothing stored.
- CacheErr reads zero and no Cache Error exception is raised.
- The boot-mode stream is not read.
