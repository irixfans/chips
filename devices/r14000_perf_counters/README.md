# R14000 performance counters

This page covers the CP0 register 25 performance counters that the MIPS R12000, R14000 and R16000 expose: the four control and counter pairs, the control field positions, the counter width and overflow bit, and the event numbers SGI's profiling guide names. The constants are in [devices/r14000_perf_counters/registers.toml](registers.toml), generated to [devices/r14000_perf_counters/registers.md](registers.md).

Also searched as: performance counters, perfctr, hwperf, perfex, evctr, PRFCNT, PRFCRTL, r1nkperf, CP0 25, `$25`, Perf Control, Perf Counter, event select, IP7 overflow, hardware counter, SpeedShop, R12000, R14000, R16000.

Nothing here was read from silicon or from a running machine, and no R14000 processor manual is held. The R14000 claims rest on the IRIX 6.5.30 IP35 kernel and PROM, a public driver and SGI's guide. Established on the R14000 means shipped software does it; it does not mean the silicon was measured.

## Sources and grades

- Linux, `arch/mips/kernel/perf_event_mipsxx.c` in the pinned tree (lines 191-207 and 817-824; counter count by CPU, selectors, 32-bit reads). The driver's access wrappers, programming, interrupt handling, counter count and CPU selection. It shows what software expects. A driver fact is inferred for the R14000, not measured.
- Linux `arch/mips/include/asm/mipsregs.h` in the pinned tree (lines 900-905, 2019-2039). The generic control field names and positions.
- SGI, *SpeedShop User's Guide*, 007-3311-011, Table 4-3 (printed p. 61). It gives the hardware counter events for the R12000, R14000 and R16000, with event 0 as cycles. Established for the event numbering.
- IRIX 6.5.30 IP35 kernel and IP35 PROM 6.210, disassembled; functions and addresses are given where used. IRIX 6.5.7 source for the R10000 and R12000 kernels (the event names and control fields the 6.5.30 code still uses). Established.
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, March 2001, U10278EJ4V0UM00, printed pages 247 (Figure 11-23, control register format), 248 (Table 11-24, R12000 counter events) and 250 (Table 11-27, control field definitions). Established for the R12000. The same manual is cited in [devices/r12000a_variant/README.md](../r12000a_variant/README.md).

Established means a shipped binary, the IRIX source or a published manual states the fact for the part it names. Inferred means a public driver or a reasoned reading shows it. Unknown items are listed at the end.

Page 250 of the NEC manual says in one place that the R12000 has two counters, while its definition and access table give four. Use the definition and the table.

## Register selection

Each pair has a control register and a counter register, both in CP0 register 25. The Linux driver uses these selectors, and the NEC access table gives the same map for the R12000:

| Pair | Control selector | Counter selector |
|---|---:|---:|
| 0 | 0 | 1 |
| 1 | 2 | 3 |
| 2 | 4 | 5 |
| 3 | 6 | 7 |

For the R12000, NEC defines four pairs with independent state. For the R14000 the IRIX 6.5.30 IP35 kernel reads and writes all four pairs through selectors 0 to 7 (`r1nkperf_control_register_set` at `0xc000000000063648` and its three siblings), and on processor implementation `0x0e` or `0x0f` it treats them alike (established). It uses pair 3 to count event 8. Whether all four pairs accept every event on silicon is not established (see the unknowns).

## Control fields

The same positions come from the IRIX headers, the generic Linux header and, for the R12000, NEC.

| Bit | Name | Meaning | R14000 grade |
|---|---|---|---|
| 0 | EXL | count at exception level | established |
| 1 | K | count in kernel mode | established |
| 2 | S | count in supervisor mode | inferred |
| 3 | U | count in user mode | established |
| 4 | IE | overflow interrupt enable | established |
| 9:5 | event | five-bit event select | established |

The IRIX kernel writes `0x11a` (event 8, IE, U and K) to control 3, and the PROM writes `0x2` and `0x22` to controls 0 and 1. IRIX passes a user's EXL bit through unchanged. It removes the S bit from every user-supplied event specifier (`r1nk_perf_init_counters`, `0xc00000000007ad38`), so IRIX never exercises it on any processor.

The S bit is defined for the R12000 (NEC Table 11-28). The Linux driver sets bit 2 in control writes on the R14000 unless the request excludes the hypervisor class, so the R14000 is expected to accept it (inferred). Writing it is no proof that the bit sticks or counts.

Which control bits the R14000 stores is unknown: no source states a write mask. The R12000 layout is bits 9:5 event, 4 IE, 3:0 count enables, 16:10 the conditional, trigger and level fields, and bits 31:17 reserved and reading zero except the R12000A syndrome in control 0 (NEC Figure 11-23), inferred for the R14000.

The NEC manual also documents three R12000 fields. The R14000 status of each is unknown:

- Conditional count, bits 14:10 of each control register: bits 12:10 the value, bit 13 enable, bit 14 invert.
- Trigger, bits 16:15 of control 0.
- L1 or L2 selector, bit 15 of control 3.

IRIX keeps each event specifier in 16 bits and writes it to the control register as it stands apart from S, so it would pass bits 10 to 15 a program set; no shipped kernel path sets them.

The NEC manual states that ERL disables counting for the R12000, and its Table 11-28 makes EXL count only when ERL is clear. Whether the R14000 does the same is inferred from lineage. The R10000 manual treats Status KSU = 3 as user mode, so U is expected to count there too (inferred).

## Events

The numbers are those of SGI's table for the R12000, R14000 and R16000, and the IRIX R12000 list agrees (established for the numbering):

| Event | Meaning |
|---:|---|
| 0 | processor clock cycles |
| 1 | decoded instructions |
| 2 | decoded loads |
| 3 | decoded stores |
| 4 | miss handling table occupancy |
| 5 | failed conditional stores |
| 6 | resolved conditional branches |
| 7 | quadwords written back from the secondary cache |
| 8 | correctable ECC errors on secondary-cache data |
| 9 | primary instruction-cache misses |
| 10 | secondary instruction-cache misses |
| 11 | instruction way mispredictions in the secondary cache |
| 12 | external interventions |
| 13 | external invalidations |
| 14 | ALU and FPU forward progress (SGI's guide marks it unimplemented) |
| 15 | retired instructions |
| 16 | executed prefetch instructions |
| 17 | primary data-cache misses by prefetches |
| 18 | retired loads |
| 19 | retired stores |
| 20 | retired conditional stores |
| 21 | retired floating-point instructions |
| 22 | quadwords written back from the primary data cache |
| 23 | TLB misses |
| 24 | mispredicted branches |
| 25 | primary data-cache misses |
| 26 | secondary data-cache misses |
| 27 | data way mispredictions in the secondary cache |
| 28 | external interventions that hit in the secondary cache |
| 29 | external invalidations that hit in the secondary cache |
| 30 | miss handling table entries accessing memory |
| 31 | stores or prefetches exclusive to a secondary-cache block |

The R10000 has a different, per-counter list (16 events on each of two counters), and these numbers do not apply to it. SGI calls retired instructions graduated instructions. Event 0 counts processor clock cycles. The retired-instruction events count the number retired in a cycle, so a clock-cycle counter cannot stand in for them.

IRIX exposes 32 virtual events, 0 to 15 bound to counter 0 and 16 to 31 to counter 1. On the R12000 and R14000 it therefore adds 16 to the event when it programs counter 1 (`r1nk_perf_start_counters`, `0xc00000000007ab2c`; established). The add is conditional on a kernel count being below 3, inferred to be the two-counter mode; the other case was not traced.

Whether each event is available on each of the four R14000 pairs is not established. NEC says that on the R12000 all four counters can select any event, and IRIX treats the R14000 the same way (inferred for the R14000).

## Counter width and overflow

IRIX reads and writes each counter as a 32-bit value and takes a set bit 31 together with IE as overflow (`r12k_perf_overflow_intr`, `0xc000000000063484`; established). The Linux driver does the same. It preloads the counter with `0x80000000` minus the period. For the R12000, NEC gives four 32-bit pairs and puts the overflow interrupt on counter bit 31 (printed p. 247). Those R12000 facts are established. The R14000 wrap behaviour is not.

NEC says the R12000 keeps counting after an overflow. The R14000 rule is not established.

Both Linux and IRIX write zero to a control register to disable a pair before they load the counter, and then write the control to start it. The IP35 PROM also writes a counter while its control is zero and expects the value to stay. None of this is a reset value.

## Interrupts

NEC says the R12000's IP[7] is shared with Count and Compare. IRIX expects the same on the R14000: its Count/Compare interrupt handler on IP35 (`counter_intr`) first calls `hwperf_overflowed_intr` (`0xc00000000007f8bc`), which checks bit 31 and IE on all four pairs for implementation `0x0e` or `0x0f` and on two for the R10000. If one has overflowed it runs the counter handler and returns without acknowledging Compare, so a timer interrupt pending at the same time is taken again (established). Linux hooks its handler to the platform's performance IRQ, which is the timer's line where the platform names none (inferred).

IRIX dismisses the source by writing zero to every control register, then writing each control in use again and its counter with a value whose bit 31 is clear (`r1nk_perf_intr`, `0xc00000000007a6f8`, and `r1nk_perf_start_counters`). Model the level as any pair's bit 31 ANDed with its IE, so that clearing either drops it (inferred; see the unknowns).

## Access encodings and timing

The R12000 section of the NEC manual (printed pp. 247 and 249, Tables 11-25 and 11-26) says MTC0 and MFC0 on register 25 pick the control or counter register from the low three opcode bits: 0 control 0, 1 counter 0, 2 control 1, 3 counter 1, 4 control 2, 5 counter 2, 6 control 3, 7 counter 3. Established for the R12000. The Linux driver uses the same selectors, and so does the IRIX IP35 kernel on the R14000 (established). For general register `rt`, MFC0 is `0x4000c800 | (rt << 16) | sel` and MTC0 is `0x4080c800 | (rt << 16) | sel`; this follows from the MIPS coprocessor-move encoding with register 25 and is not a statement of the manual. MFC0 sign-extends the 32-bit value into the 64-bit register, which is the architecture's rule for MFC0 (inferred for the R14000).

Timing, from the same manual page 247 (established for the R12000, inferred for the R14000):

- Event counts update two cycles later than on the R10000.
- After an MTC0 that sets a count mode, a delay instruction is needed before software initialises the counter itself.
- Counters count one event at a time each and increment by one per event.

The counts are qualified by Status as the manual's Table 11-28 gives (printed p. 250, established for the R12000): U counts with KSU = 2, EXL = 0 and ERL = 0; S with KSU = 1, EXL = 0 and ERL = 0; K with KSU = 0, EXL = 0 and ERL = 0; EXL with EXL = 1 and ERL = 0. All counting is disabled while ERL is set. So the K enable does not count while EXL is set; software that wants to count inside exception handlers sets the EXL bit. Reaching register 25 outside kernel mode needs Status CU0, as for any CP0 register (inferred).

## Counting rules and the R12000 extras

All from the NEC manual (printed pp. 250-254), established for the R12000. Whether the R14000 or R16000 has any of them is unknown.

- **Event table.** Table 11-24 (p. 248) lists events 0 to 31. It agrees with SGI's table on the numbers this page names. Event 0 increments on each processor clock cycle, so the retired-instruction events and a cycle counter are different things.
- **Conditional counting.** Setting control bit 13 makes a counter increment only on cycles where the event's value equals the value in bits 12:10. Bit 14 inverts the test. With all of bits 14:10 zero a counter increments on every cycle the event is non-zero.
- **Triggered counting.** Setting control 0 bit 15 (one shot) or bit 16 (open) ties counters 0 and 1 to events counted by counter 2: a trigger event starts counting in counters 0 and 1, and counter 1's low 16 bits act as a window that closes on carry out of bit 15. The manual says software loads counter 1 with 2^16 minus the window size, and counters 0 and 2 with zero, before arming. Bit 15 is one shot (further triggers are ignored until the window closes). Bit 16 reloads the window on every trigger.
- **Miss-address recording.** An MTC0 to register 25 with opcode bit 3 set (low three bits ignored) copies the address of the most recently refilled primary data-cache line into counter 3's holding register; software then reads it with DMFC0 selecting counter 3. The address is a physical address at 32-byte granularity; bits 31:1 of the value are physical bits 35:5 and bits 51:48 are physical bits 39:36. Control 3 bit 15 selects whether any primary miss or only those that also miss in the secondary cache are recorded. The holding register is not writable, has no control register and raises no interrupt, and the manual says it is updated asynchronously, so it may not be the very last miss.

## Interrupt, reset and errors

- **Interrupt.** The counter asserts IP[7] when its bit 31 becomes one and the pair's IE bit is set; counting continues past overflow whether or not an interrupt is signalled (NEC p. 247, established for the R12000). IP[7] is shared with Count and Compare, so the handler must poll each source. For the R10000 the manual says the performance interrupt is cleared by writing zero to counter bit 31, and that a Compare write clears only the timer source (R10000 manual printed p. 355; NEC UM4 p. 325 reprints it; both written for two counters). Whether the R12000, R14000 or R16000 clears the same way is inferred.
- **Reset.** The cold-reset section lists the registers that have defined contents afterwards; for the counters it names only the Event field, which is set to zero (printed p. 306, for the R10000 and the R12000 as the manual combines them). The counter values, the enable bits and the interrupt enable are not listed, so they are undefined after cold reset. IRIX and the PROMs write every register they rely on before reading it, so no shipped software depends on a reset value (established). The R12000A syndrome bits are uninitialised on power up (NEC p. 254 and Appendix C.2). The R14000 and R16000 are inferred to match.
- **Errors.** Event 8 counts correctable ECC errors on secondary-cache data (NEC Table 11-24; SGI's table agrees). The R10000 manual says secondary-cache data-array correctable errors are monitored this way. On the R12000A, control 0 bits 31:23 hold the syndrome of the most recent single- or multi-bit secondary-cache error; they are read-only and writes do not change them. The syndrome is captured for secondary-to-primary refills and secondary-to-memory writebacks, not for CACHE-instruction reads. Layout and contract are in [devices/r12000a_variant/README.md](../r12000a_variant/README.md#syndrome-register-in-cp0-register-25). A reserved control bit must be written as zero and reads zero. An MTC0 to register 25 with opcode bit 3 set arms the miss-address register whatever the low bits say (NEC p. 253, R12000); other accesses outside the eight selectors are not described by any source here.

- MTC0 to a counter register transfers the low 32 bits of the general register before the writable mask applies, and MFC0 sign-extends the 32-bit value into the 64-bit register; bits 10:3 of the instruction are zero. Linux's generic ten-bit event mask serves several processors and is not an R14000 writable mask; its modern extensions and counter-discovery bits are not established as R14000 fields. Linux selects four counters for the R12000, R14000 and R16000 and two for the R10000, and its older OProfile driver accepts the R14000 and selects the R12000 profiling model. Linux's `n_counters()` in `perf_event_mipsxx.c` (lines 812-832 of the upstream file, checked against the Library copy) gives these counts. They are consumer requirements, not a processor specification.

## Software expectations: IRIX on the IP35 board

From disassembly of the IRIX 6.5.30 IP35 kernel. Established: it shows what the kernel does, not what silicon requires.

- **Identification.** The kernel treats implementation `0x0f` as `0x0e`: the same counter architecture code (`r1nk_perf_architecture`, `0xc00000000007b01c`), the same four-pair overflow check.
- **Bring-up.** `mlreset` (`0xc00000000004d950`) writes zero to control 0 and 1, then counter 0 and 1; for implementation `0x0e` or `0x0f` it does the same for pairs 2 and 3. It reads nothing first.
- **Use.** Start writes each control, then its counter (zero, or a preload for profiling). Stop writes zero to every control. The overflow handler reads the counters, stops, accumulates and restarts.
- **Secondary-cache single-bit-error monitor.** `l2_sbe_start_perfcnt` (`0xc00000000007b618`) writes `0x11a` to control 3 (event 8, IE, U and K) and `0x7fffffff` to counter 3, so one event sets bit 31. The handler `l2_sbe_intr` (`0xc00000000007b388`) checks counter 3's bit 31, then writes `0x100` to control 3 and zero to counter 3. On an R14000 it takes the error syndrome from control 0 bits 31:23, the R12000A field, so IRIX expects the field on the R14000 (the field's presence on silicon is the open item in the R12000A page).

The IP35 PROM (6.210) also uses the counters. At `0x1fc037f4` it writes zero to control 3 and counter 3, then `0xcafe0001` to counter 3, sets control 0 to `0x2` and control 1 to `0x22` with both counters zero, runs a cache-initialisation loop and writes zero to controls 0 and 1 (`0x1fc038a4`). It does not write pair 2. The IP30 PROM, which also runs on R14000 Octanes, writes zero to controls and counters 0 and 1 only (image offset `0x868`).

Linux's performance code treats counters as 32-bit values, preloads `0x80000000` minus the period and reads bit 31 with IE as overflow; it disables a pair by writing the control before loading the counter.

## Revision differences

- R10000 has two pairs and a four-bit event field at bits 8:5; the R12000 has four pairs and a five-bit field at bits 9:5 and adds conditional counting, triggers and the control 3 L1/L2 select (NEC pp. 247-253, established).
- The R12000A adds the read-only syndrome field in control 0 bits 31:23 (NEC Appendix C.2, p. 358; established).
- MIPS's R10000 silicon errata for revisions 2.3 to 2.5 (18 July 1996) list counter bugs fixed in revision 3.0: aborted integer operations counted, prefetches missing from loads issued, MADD and reciprocal square root counted twice, load and store retries counted, decoded branches counted before they resolve, and loads not counted on a cycle where a store graduates. They apply to the R10000 only and are not evidence for later parts. No R12000, R14000 or R16000 errata sheet is held here.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register selection](#register-selection), [Control fields](#control-fields), [Events](#events) and [Access encodings and timing](#access-encodings-and-timing); constants in [registers.md](registers.md) |
| reset values | Silicon values unknown on the R14000 beyond the inferred zero Event field; no shipped software depends on them, because IRIX and the PROMs write before reading. See [Interrupt, reset and errors](#interrupt-reset-and-errors) |
| bring-up sequence | [Software expectations: IRIX on the IP35 board](#software-expectations-irix-on-the-ip35-board) (zeroing order, PROM use) and [Access encodings and timing](#access-encodings-and-timing) (delay before counter initialisation) |
| interrupts | [Interrupts](#interrupts) and [Interrupt, reset and errors](#interrupt-reset-and-errors) |
| DMA and descriptor formats | Not applicable: CP0 registers only; no bus mastering and no descriptors |
| byte order | Not applicable: 32-bit register values moved with MFC0 and MTC0, so no byte lanes; the miss-address value is a register format, covered under [Counting rules and the R12000 extras](#counting-rules-and-the-r12000-extras) |
| error behaviour | The counters report secondary-cache errors through event 8 and, on the R12000A, the syndrome field; see [Interrupt, reset and errors](#interrupt-reset-and-errors). Shipped R14000 code uses only selectors 0 to 7, so what the part does for other encodings is unknown and no software depends on it |
| timing and ordering | [Access encodings and timing](#access-encodings-and-timing) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations: IRIX on the IP35 board](#software-expectations-irix-on-the-ip35-board) and [Counter width and overflow](#counter-width-and-overflow) |
| pixel formats and arithmetic | Not applicable: event counters only; the one arithmetic rule is the miss-address bit split under [Counting rules and the R12000 extras](#counting-rules-and-the-r12000-extras) |
| algorithms | [Counting rules and the R12000 extras](#counting-rules-and-the-r12000-extras) (conditional and triggered counting) |
| errata and driver workarounds | [Revision differences](#revision-differences) (R10000 counter errata) and [Software expectations: IRIX on the IP35 board](#software-expectations-irix-on-the-ip35-board); no R12000, R14000 or R16000 errata sheet is held |
| board wiring | No pin of their own: IRIX expects the overflow on IP[7], the Count and Compare interrupt, on the IP35 board; see [Interrupts](#interrupts) |

Checklist: complete

## Unknown, and what would settle it

- **Which control bits the R14000 stores, including S, and the exception-level precedence.** Settled by an R14000 processor manual, or a read-back after writing all ones and a count with each enable alone at each exception level.
- **Event availability on each of the four pairs.** Settled by an R14000 manual's event table, or a counting test on a part.
- **Counter wrap past `0xffffffff`.** Software never lets a counter get there. Settled by the manual or a test on a part.
- **What exactly drops the interrupt level.** Settled by the manual's signal description, or a test with IE and bit 31 cleared separately.
- **Conditional count, triggers, L1/L2 select, miss-address recording and the syndrome field on the R14000 and R16000.** No shipped software but the syndrome read depends on them. Settled by an R14000 or R16000 manual, or a test on a part.
- **Reset and power-on values.** Settled by the manual, or a read straight after reset, before firmware. No shipped software depends on them.
- **Other encodings and access widths.** DMFC0 and DMTC0, and MTC0 with opcode bits 10:3 set, are not established for the R14000. Settled by the manual or an access test.

## Cold read

Last read at f1959712 on 2026-12-28, against this page and QEMU `sgi-origami` 0530deaf1b40 (`target/mips/system/r10k_perf.c`, `target/mips/tcg/r10k_translate.c`, the R14000 definition and the R10000 manual page): no software-side question is left open. Hardware-only gaps: stored control bits and exception precedence, event availability per pair, counter wrap, the exact interrupt level rule, the R12000 extras and syndrome field, reset values, other encodings and access widths.

Where the model differs from this page:

- Interrupts: it delivers none on the R14000 or R16000, although IRIX on IP35 expects a counter overflow on IP[7] and its cache-error monitor depends on it.
- Events: only event 0 advances; other events hold the written value.
- Reset: it zeroes all controls and counters, which no software needs.
- S bit: stored and counted, unmeasured on silicon.
- Conditional count, triggers and L1/L2 select: dropped on write, read as zero.
- Syndrome field: a read-only capture, unmeasured on silicon.
- DMFC0 and DMTC0 on the four-pair parts are mostly treated as unimplemented.
