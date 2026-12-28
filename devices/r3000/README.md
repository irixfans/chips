# R3000A processor and R3010 floating point unit (the Indigo IP12's CPU and FPU): CP0, TLB, caches, FCSR

The processor and floating point chips of the R3000 Indigo and the Personal IRIS 4D/30 and 4D/35 (board IP12). How the board uses them is on
[the IP12 page](../../platforms/ip12/README.md).

Also searched as: R3000, R3000A, R3010, R3010A, R2000A/R3000, MIPS I, IP12 CPU, 4D/35 CPU, `R2010A/R3010` (the `hinv` FPU line), PRId, FCR0, FPIR.

## Sources

- IDT *R30xx Family Software Reference Manual*, revision 1.0 (1994), cited by printed chapter and page (`3-4`). It covers the R3000A and the
  R3051, R3052, R3071 and R3081, which share its control registers. Chapter 8 describes the R3081's floating point unit and says it is the
  R3010 core, so FPU facts from it are established for the R3081 and inferred for the R3010. The R3041 and R3081-only registers do not apply.
  No R3000A or R3010 hardware manual or data sheet is held.
- The IRIX 5.3 IP12 kernel (`unix.IP12`, sha256 `90f5688b...`) and PROM 4.0.1 Rev C (070-8088), cited by address.
- IRIX 6.5.7 public source: the PRId definitions and the `hinv` processor tables.
- SGI *Hardware Developers Handbook*, version 2.0: CPU clock rates and printed revisions.
- Linux `arch/mips` (`cpu.h`, `cpu-r3k-probe.c`, `mm/c-r3k.c`, `mm/tlb-r3k.c`, commit `db2ddb871435`).

Everything below is from the manual unless it says otherwise. Nothing is a hardware read.

## Identity

- **PRId (CP0 register 15)**: read-only; bits 15:8 are the implementation, 7:0 the revision, 31:16 reserved (3-4). Established. The
  implementation is **2** for the R2000A, R3000 and R3000A: the IRIX 6.5.7 header and Linux both say so (established), as does the manual's
  probing text (7-4). The manual's encoding table (3-4) says 3 and is wrong for this part. The revision byte is major in bits 7:4, minor in
  3:0; IRIX and Linux name major 3 the R3000A, 2 the R3000, 1 the R2000A (and implementation 1 the R2000). The Indigo's `hinv` prints
  "R2000A/R3000 ... Revision: 3.0", so its word is `0x00000230`: **inferred**, no raw read is held.
- **FPIR (CP1 control register 0, FCR0)**: bits 15:8 implementation, 7:0 revision. The implementation is 3 for this FPU and 0 with none; the
  manual says the revision "contains no relevant software data" (7-4, 8-8). Established. `hinv` on the Indigo prints "R2010A/R3010 ...
  Revision: 4.0" (established for that machine), so the word is `0x00000340` (**inferred**). The IRIX 6.5.7 tables would call major 3 or more
  an R3010A, major 2 an R3010 and major 1 an R2010A.
- **FPU presence** is not read from the CPU. The PROM (`0xbfc15f44`) and kernel (`fp_find`, `0x800059c0`) read bit 0 of PIC1
  [`sysid`](../pic1/README.md#register-map): set means no FPU, and only when clear does the kernel read FCR0. Established.
- **No Config, Count or Compare** on the R3000A: only the R3081 and R3041 have Config, and only the R3041 the other two (3-3). Established. So
  there is no timer interrupt.

## Status and Cause

Status is the MIPS I layout (3-4 to 3-6). Established.

| Bits | Field | Meaning |
|---|---|---|
| 31:28 | CU3..CU0 | coprocessor usable; with CU1 clear every FPU instruction is unusable even in kernel mode; CU0 lets user mode run CP0 instructions, which kernel mode always may |
| 25 | RE | reverse the byte order of user-mode loads and stores |
| 22 | BEV | 1 selects the uncached ROM vectors |
| 21 | TS | TLB shutdown: set when an address matches two TLB entries, cleared only by reset; set by reset on a part with no TLB |
| 20 | PE | cache parity error occurred; no exception. Writing 1 clears it (IDT boot code, and the PROM writes `0x20100000` at `0xbfc0f13c`) |
| 19 | CM | result of the last isolated data-cache load: software takes 1 as a miss |
| 18 | PZ | parity bits written as zero and not checked |
| 17, 16 | SwC, IsC | swap the caches; isolate the data cache; IsC is not initialised by reset |
| 15:8 | IM | interrupt mask: six pin inputs and two software bits |
| 5:0 | KUo, IEo, KUp, IEp, KUc, IEc | three-deep stack of kernel/user and interrupt-enable bits; KUc 1 is user mode, 0 kernel; IEc 1 enables interrupts |

An exception pushes the stack (KUc, IEc become 0: kernel mode, interrupts off) and `rfe` pops it (3-6). The manual's prose gets the KU
sense backwards; the IRIX kernel enters user mode by writing Status `0xff0c` and running `rfe` (`0x80002794` to `0x800027ac`), which leaves
KUc 1. Established. An interrupt is taken when IEc is 1 and a Cause pending bit and its mask bit are both set.

The manual's 3-6 says CM is set when
the isolated load would have hit. Its 5-5 and 5-8, its size probe, and Linux `c-r3k.c` (which sizes the cache line by it) all treat set as a
miss. Software's reading is established; the chip's is **inferred** to match.

Cause: BD bit 31, coprocessor number (CE) 29:28, pending interrupts 15:8, exception code 6:2 (3-7). Bits 9:8 are read/write and hold the value
last written, 15:10 follow the six inputs, and the hardware applies no priority among the eight (3-6, 3-7). Established. Exception codes: 0
interrupt, 1 TLB modification, 2 TLB load or fetch, 3 TLB store, 4 and 5 address error (load or fetch, store), 6 and 7 bus error (fetch, data
load; none for a store), 8 syscall, 9 break, 10 reserved instruction, 11 coprocessor unusable, 12 overflow (3-7, 3-8). Established. A word for
a coprocessor whose CU bit is clear takes coprocessor unusable with its number in CE (3-5, 3-7).

## CP0 registers and vectors

| Number | Register | Fields | Access |
|---|---|---|---|
| 0 | Index | entry in 13:8, P (probe failed) in bit 31 | read/write entry; set by TLBP |
| 1 | Random | 13:8, 63 down to 8 | read-only |
| 2 | EntryLo | PFN 31:12; N, D, V, G in 11:8 | read/write |
| 4 | Context | PTEBase 31:21 writable; bad VPN in 20:2, set by a fault | |
| 8 | BadVAddr | faulting address | set by hardware |
| 10 | EntryHi | VPN 31:12, ASID 11:6 | read/write |
| 12 | Status | above | |
| 13 | Cause | above | |
| 14 | EPC | resume address | read/write |
| 15 | PRId | above | read-only |

(3-3, 3-4, 6-3, 6-4). Established. The IP12 kernel and PROM use no other CP0 number. Linux writes register 3 (the R3081's Config) on any part
with revision major 3 to see whether it is an R3081, so an R3000A must take that access without an exception and without changing its cache
size (`cpu-r3k-probe.c`; established for what Linux does). What the other numbers read on the chip is **unknown**; the R3000 hardware
manual would settle it.

| Exception | BEV 0 | BEV 1 |
|---|---|---|
| TLB miss on a kuseg address | `0x80000000` | `0xbfc00100` |
| every other exception | `0x80000080` | `0xbfc00180` |
| reset | `0xbfc00000` | |

(4-3). Established. EPC holds the faulting instruction's address, or that of the branch when it is in a delay slot, and then Cause.BD is set
(3-7).

## TLB

Fully associative, 64 entries of one 4 KB page, 6-bit ASID, with N (uncached), D (writable), V and G bits (6-1, 6-2). Random is a free-running
counter that counter that resets to 63, decrements every clock and wraps from 8 to 63, so TLBWR never writes entries 0 to 7 (6-4, 6-6). TLBWI writes the
entry named by Index, TLBWR the one named by Random, TLBR reads Index's entry into EntryHi and EntryLo, TLBP sets Index (bit 31 alone when
nothing matches). A match needs the VPN and G or the current ASID, whatever V says (6-3, 6-5, C-3 to C-6). A duplicate match sets Status.TS
(3-5, 6-5). Established.

A TLB exception loads BadVAddr, puts address bits 30:12 in Context 20:2, and puts the faulting VPN in EntryHi with the ASID kept (6-4, 6-5).
No matching entry takes the refill vector for kuseg and the general one for kseg2; a matching entry with V clear takes the general vector; a
store to an entry with D clear raises TLB modification (4-2, 4-3, 6-2, 6-6). A user-mode access above `0x7fffffff`, or a misaligned halfword,
word or jump target, is an address error that sets BadVAddr (3-7, 3-8). Established. Address segments: kuseg below `0x80000000` mapped; kseg0 `0x80000000` cached and kseg1 `0xa0000000` uncached, both the
low 512 MB unmapped; kseg2 `0xc0000000` mapped, kernel only (2-8, 2-9).

## Caches: isolation and swap

IP12 has external 32 KB instruction and data caches, written through ([IP12 caches](../../platforms/ip12/README.md#caches-and-statusisc-swc)).
The sizes and line refill are board properties (the refill width is a PIC1 strap, [IP12 refill width](../../platforms/ip12/caches.md)). The manual
describes the R30xx on-chip caches, direct-mapped, physically indexed and tagged, with one-word data lines (5-1 to 5-3); the R3000A's line and tag
format are **unknown** and the R3000 hardware manual would settle them.

With IsC set every data load and store goes to the data cache and never reaches memory or the bus, even through kseg1 or an uncached TLB entry; a
word store writes the line, a partial-word store invalidates it; instruction fetches still read memory (3-6, 5-3, 5-5). With SwC also set the data
side reaches the instruction cache (5-3). Software sizes and flushes the cache in this mode and tests Status.CM (5-3 to 5-8). Uncached references
(kseg1, an N page) neither consult nor change the cache (5-2). The family does not snoop: a device that writes memory, DMA included, leaves a stale
cached word until software invalidates it (5-1, 5-6). Established. The manual says it is "unlikely that it will ever be useful" to swap the caches
without isolating (5-3).

## R3010 FPU

16 double registers as even and odd pairs, even registers only for double operands, no FR bit (2-1, 8-6; an odd double operand is **unknown**). FCSR
(FCR31) layout (8-6, 8-7): condition bit 23, unimplemented-operation 17, cause 16:12, enables 11:7, flags 6:2 (each field bit 4 invalid, 3 divide by
zero, 2 overflow, 1 underflow, 0 inexact), rounding mode 1:0; other bits read and must be written zero. Modes: 0 nearest, 1 toward zero, 2 toward
plus infinity, 3 toward minus infinity. CFC1 and CTC1 reach FCR0 and FCR31 (7-4); CTC1 of FCSR changes the bit BC1T tests (13-2). Established.

**The manual contradicts itself on ties**: it says round to nearest goes toward zero on a tie (8-1, 8-7) and also that results follow IEEE 754
(8-6), which breaks ties to even. The chip's rule is **unknown**; an R3010 data sheet or a test on a board would settle it.

Instructions listed: add, sub, mul, div, abs, mov, neg, the cvt forms between single, double and word, the sixteen compares, BC1T, BC1F, LWC1, SWC1,
MTC1, MFC1, CFC1, CTC1 (8-9 to 8-11, B-27 to B-29). Round, trunc, ceil and floor to word are assembler macros built from CFC1, CTC1 and CVT.W with
another rounding mode (9-29). Established.

**FCR30** (the exception instruction register of the older R2360 board) is not an R3010 register. The kernel reads it only when FCR0's
implementation is 1 (`fp_intr`, `0x80011030` to `0x80011044`). The PROM's register save reads it, and the restore writes it back, whenever
Status.CU1 was set (`0xbfc0ed80`, `0xbfc0eec0`), so CFC1 and CTC1 of register 30 must not fault. Established. What the R3010 returns there is
**unknown**; no software uses the value.

## Interrupts

Eight sources appear in Cause bits 15:8: two software bits (9:8) and six input pins, INT0 to INT5 (bits 15:10), each with a mask bit in
Status.IM; software sets priority (3-6, 3-7). Established. On IP12 INT0 (bit 10) is the FPU, INT1 and INT2 the INT2 local 0 and local 1 groups, INT3
and INT4 the 8254 counters and INT5 PIC1 ([IP12 interrupts](../../platforms/ip12/README.md#interrupts)).

An enabled FP exception and the unimplemented-operation case reach the CPU as an interrupt, not a trap (4-1, 8-6); on the R3000 the pin is wiring
(3-9), commonly INT3 (4-13) but INT0 on IP12. The kernel expects the interrupt to be precise. For an interrupt taken from user mode its entry
code (`intrnorm`, `0x800097c8`) saves the instruction at EPC, and the one after it when Cause.BD is set. `fp_intr` emulates the saved FP
instruction and resumes past it, or posts SIGFPE if it is not an FP arithmetic instruction. So software expects EPC to name the FP instruction
or the branch before it; established for what the kernel does. For the R3081's on-chip unit the manual says the same, and that with the
exception disabled the destination is left unchanged and denormals, NaNs, underflow and an out-of-range CVT.W go to software through the
unimplemented-operation bit (8-4, 8-6 to 8-8); that the R3010 does the same is **inferred**. The line is a level that stays asserted until
software clears the cause and enable bits of FCSR (**inferred** from the kernel's stray-interrupt path, which writes zero to FCSR).

## Reset values

Reset puts the CPU in kernel mode (KUc 0) with interrupts off (IEc 0), BEV 1, TS 0 (with a TLB), Random 63, and PC `0xbfc00000` (4-3, 6-4, 7-1). SwC
and IsC, the TLB and the caches are undefined (5-4, 7-1); the manual says most other registers keep their value (7-1). Established. Software
relies on nothing else: the PROM writes Status to BEV alone (`0xbfc00204`) and Cause to zero (`0xbfc00208`) before anything, initialises the TLB
and sizes the caches, and the kernel writes FCSR to zero (`fp_init`, `0x80005a00`) before using the FPU. FCSR's reset value is **unknown**.

## Bring-up sequence

PROM Rev C: Status = BEV and Cause = 0 (`0xbfc00204`, `0xbfc00208`); PIC1 setup; then, in a routine run before the diagnostics (`0xbfc01110`), exception vectors
copied to RAM (`0xbfc0f704`) and all 64 TLB entries written with EntryHi `0x80000000`, EntryLo 0 (`0xbfc00664`). Start-up code sizes the caches and the
diagnostics test them ([IP12 caches](../../platforms/ip12/README.md#caches-and-statusisc-swc)).

Kernel: `start` (`0x800026f0`) writes Status 0, EntryHi 0 and Context PTEBase `0xff800000`; `mlsetup` sizes and flushes the caches and flushes the
TLB; `coproc_find` (`0x800158e4`) reads PRId, reads `sysid` bit 0 and FCR0, waits 10 microseconds and writes FCSR 0. Established.

## DMA and descriptor formats

The processor has no DMA engine. DMA on this board is the HPC1's and PIC1's, and the caches do not snoop it (see the caches section above).

## Byte order

The processor takes its endianness at reset (the manual, 3-5); IP12 runs big-endian (the kernel is a big-endian ECOFF). Status.RE reverses the
order for user-mode loads and stores only (3-5, A-3). Established. How the reset pins select it on the R3000 itself is **unknown**; the R3000
hardware manual would settle it, and no software depends on it.

## Error behaviour

Bus errors raise codes 6 (fetch) or 7 (data load). A store has no bus error: stores go through a write buffer, so the board reports a failed one
by interrupt (PIC1, INT5, [IP12 memory and bus errors](../../platforms/ip12/README.md#differences-by-device)). A cache parity error sets Status.PE
and takes no exception (3-5); external caches were what the bit was for. Address errors are codes 4 and 5. Established. What the chip does after
TLB shutdown is **unknown** (the manual warns of damage in some implementations; a hardware test would settle it, and no software provokes it).

## Timing and ordering

- **Clock**: the Indigo runs at 33 MHz, the 4D/30 at 30 MHz and the 4D/35 at 36 MHz (Handbook, which also lists 40 MHz for IP12). Established.
- **The kernel measures the clock** (`findcpufreq`, `0x80002bb8`): it times 1024 instructions of a cached loop with the 8254's 1 MHz counter 2,
  takes one instruction per clock, and picks the nearest of 8, 12, 16, 20, 25, 30, 33, 36, 40, 50, 67, 75 and 100 MHz (table at `0x80158530`). A
  result below 10 or above 1000 ticks is retried ten times and then gives 0. The PROM's delay calibration times a similar uncached loop and
  falls back on Random counting down once per instruction
  ([IP12 delay calibration](../../platforms/ip12/README.md#prom-delay-calibration-and-the-divisor-at-0x3809d4)). Established.
- **Write buffer**: the CPU posts stores (four entries, 5-9). The kernel drains it with an uncached read of PIC1 `cpuctrl` (`flushbus`,
  `0x8000ac2c`); its `wbflush` is empty, and no kernel code tests the write-buffer condition with BC0F. Established.
- **Multiply and divide** take 12 and 35 clocks and interlock on MFHI and MFLO; do not start one within two instructions after MFHI or MFLO
  (the manual's multiply/divide section). Established.
- **Hazards**: the hardware does not detect them (1-7, 13-1 to 13-3, A-4). The instruction after a load may not use the loaded register (LWL and
  LWR excepted); results of MFC0, MTC0, MFC1, MTC1, CFC1 and CTC1 are not available to the next instruction; BC1T and BC1F need one instruction
  after the compare (two after CTC1 to FCSR); an interrupt-enable change by MTC0 takes effect between the second and third following instructions;
  a TLB write takes two instructions to reach instruction translation. A branch in a delay slot is undefined. Established as the manual's rules.
  The PROM and IRIX 5.3 boot without load delays being modelled, with one dead-end exception
  ([IP12 load delay slots](../../platforms/ip12/README.md#load-delay-slots)). What the chip does when software breaks a rule is **unknown**; no
  software is known to depend on it.

## Reserved instructions

Every R30xx implements MIPS I, and an instruction that does not exist takes an exception (1-4, 4-1). Coprocessor 0 accepts MFC0, MTC0, TLBR,
TLBWI, TLBWR, TLBP and RFE; RFE and the TLB instructions are coprocessor unusable in user mode unless CU0 is set (A-6, A-22, C-1 to C-6).
Established. That the MIPS II and later opcodes (branch-likely forms, LL, SC, traps, conditional moves, SYNC, CACHE, PREF, the 64-bit
operations, ERET) take the reserved instruction exception is **inferred**: the manual lists none of them. Whether REGIMM `rt` 3, the MIPS II
`BGEZL`, runs as `BGEZ` on this chip is **unknown**; the IRIX 5.3 runtime linker is reported to rely on it, and reading `rld` out of the 5.3
media ([IP12 binaries](../../references/ip12-binaries.md)) would settle whether it does.

## Revision differences

The PRId table above separates R2000, R2000A, R3000 and R3000A; Linux tells an R3081 from an R3000A by whether Config changes the cache size.
The R3010 and R3010A differ by FCR0 major 2 and 3 (IRIX 6.5.7 tables). The
Handbook lists R3000 revisions 1.6, 2.0 and 3.0 and FPU revisions 1.5 to 4.0 as printed by IRIX. Established. No behaviour difference between these
revisions is documented in a held source (**unknown**; a MIPS errata sheet would settle it).

## Software expectations

Beyond the sections above, the following is what the IP12 PROM, IRIX 5.3 and Linux rely on.

- Writing 64 TLB entries with the same kseg0 VPN is harmless (PROM `0xbfc00664`, kernel `flush_tlb` `0x800040c0`): a model must not set TS or
  complain, since no address in kseg0 is ever translated.
- The kernel's refill handler (`utlbmiss`, `0x8000ff48`) keeps EPC in `k1` and loads the PTE through Context, so a miss in kseg2 inside it must
  take the general vector and keep the first exception's mode bits in the old pair of the Status stack.
- `get_cpu_irr` (`0x800029ac`) reads PRId only if a write of BEV reads back, and takes implementation 0 as revision 1.5.
- Linux's TLB code puts a `nop` around TLB register writes and TLB operations (`tlb-r3k.c`).
- Random must fall as instructions run (PROM calibration, `0xbfc2c500`).

## Errata and driver workarounds

No silicon errata list is held (**unknown**; a MIPS or LSI errata sheet would settle it). The known traps are the manual's own errors (PRId
implementation on 3-4, CM on 3-6, the tie rule on 8-1) and the delay-slot rules above. The IP12 kernel's `coproc_find` carries no R3000-specific
workaround. Established.

## Board wiring

On IP12 INT1 to INT5 come from INT2, and INT0 from a PAL that combines INT2's `INTR0` with the FPU's `FPINT`; the R3000A's own `FPINT` pin has no wire
on the HP-1 drawing ([IP12 parts](../../platforms/ip12/README.md#the-parts-hp-1-schematic-032-8044-003-revision-c-36-sheets-public),
[IP12 interrupts](../../platforms/ip12/README.md#interrupts)). The board's strap resistors and its caches' refill strap are read through PIC1, not the
CPU. Established.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CP0 registers and vectors](#cp0-registers-and-vectors) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and defines no descriptor |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the processor carries no pixel data |
| algorithms | [R3010 FPU](#r3010-fpu) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 17088fe61a58 on 2026-12-28: 10 gaps fixed, 7 hardware-only, 8 model approximations listed below.

Hardware-only gaps, none of which shipped software depends on except as the model notes say: the raw PRId and FCR0 words; round-to-nearest ties;
whether the R3010 is precise and uses the unimplemented-operation bit like the R3081's unit; Status.CM and the data after a partial-word store;
the cache line and tag format; what undefined CP0 numbers, odd double operands, TLB shutdown and broken hazards do; FCSR's reset value.

- An enabled FP exception interrupts at the next instruction boundary with the result written, so EPC names a later instruction. The kernel then
  reads that instruction, and emulates it or posts SIGFPE.
- The unimplemented-operation bit is never set: denormals and NaNs are computed in place instead of trapping to the kernel to be emulated.
- Ties round to even.
- CFC1 of register 30 returns FCSR and CTC1 to it is ignored.
- Status.PE, TS and RE have no effect, and SwC without IsC does not swap instruction fetches.
- The caches have one-word lines, no parity, no write buffer and a size fixed in the CPU type.
- Hazards and load delays are not modelled, and `BGEZL` runs as `BGEZ`.
- Random and the clocks follow emulated time, not instructions, so the kernel's clock measurement and the PROM's calibration depend on how the
  model's timers run.
