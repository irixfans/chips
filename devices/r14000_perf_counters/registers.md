<!-- generated from devices/r14000_perf_counters/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 dec8b092f1557d4e917a87039dd50f5374da171ea0cdc823aa8f0475e7b6b1dd -->

# R14000 CP0 performance counters: selectors, control fields and event numbers

Constants for the performance counters that the MIPS R12000, R14000 and R16000 expose through CP0 register 25: the four control and counter pairs and their selectors, the control field positions, the counter width and overflow bit, and the event numbers SGI's profiling guide names. R14000 claims rest on the IRIX kernel, the public Linux MIPS performance driver and SGI's guide. R12000 claims come from the NEC VR10000 Series manual and say so in their text. This unit holds constants only. The reading, the unknowns and what would settle them are in devices/r14000_perf_counters/README.md, generated to devices/r14000_perf_counters/registers.md. Grades: established means a shipped binary or a published manual states it, which for the R14000 is what software does, not a silicon measurement; inferred means a public driver or a reasoned reading shows it; unknown means the field's R14000 behaviour is not established.

Unit `r14000_perf_counters`, macro prefix `R14KPC`.
Default source: IRIX kernel, Linux MIPS performance-event driver (pinned tree), SGI SpeedShop User's Guide 007-3311-011, NEC VR10000 Series user's manual U10278EJ4V0UM00.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CNT_BITS` | 0x20 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | Counter width as IRIX and Linux treat it, 32 bits. Wrap behaviour on the R14000 is not established. NEC gives 32 bits for the R12000 (printed p. 247). |
| `CNT_OVERFLOW_BIT` | 0x1f | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r12k_perf_overflow_intr (0xc000000000063484) | Counter bit that IRIX tests for overflow, together with the interrupt enable. NEC puts the R12000 overflow interrupt on the same bit (printed p. 247). |
| `CP0_REG` | 0x19 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register that holds the counter pairs, as the IRIX kernel reads and writes them on the R14000. The NEC manual places the R12000's pairs in the same register (printed p. 247). |
| `CTL_EVENT_MASK` | 0x3e0 | established | IRIX kernel; NEC VR10000 Series user's manual; IRIX 6.5.30 IP35 kernel, r1nk_perf_start_counters (0xc00000000007ab2c) | Mask for the five-bit event select, bits 9:5. |
| `CTL_EVENT_SHIFT` | 0x5 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, l2_sbe_start_perfcnt and r1nk_perf_start_counters | Lowest bit of the event select, bits 9:5 of each control register, as IRIX writes it on the R14000. The NEC manual gives the same for the R12000 (printed p. 247). |
| `CTL_EXL` | 0x1 | established | IRIX kernel; NEC VR10000 Series user's manual, Table 11-28; IRIX 6.5.30 IP35 kernel, r1nk_perf_init_counters (0xc00000000007ad38) | Control bit 0: count while the processor is at exception level. IRIX passes a user's setting through to the register. Silicon behaviour on the R14000 is not measured. |
| `CTL_IE` | 0x10 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r12k_perf_overflow_intr (0xc000000000063484) | Control bit 4: enable the counter's overflow interrupt. IRIX tests it with counter bit 31. |
| `CTL_K` | 0x2 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, l2_sbe_start_perfcnt (0xc00000000007b618) | Control bit 1: count in kernel mode. IRIX sets it on the R14000. |
| `CTL_S` | 0x4 | inferred | Linux MIPS performance-event driver and generic MIPS register header (pinned tree); NEC VR10000 Series user's manual, Table 11-28 (printed p. 250) | Control bit 2: count in supervisor mode. Defined for the R12000 by NEC. The Linux driver sets it on the R14000; IRIX removes it from every user specifier. Whether the bit sticks on the R14000 is not established. |
| `CTL_U` | 0x8 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, l2_sbe_start_perfcnt (0xc00000000007b618) | Control bit 3: count in user mode. IRIX sets it on the R14000. |
| `EV_CYCLES` | 0x0 | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Processor clock cycles. SGI's table gives this numbering for the R12000, R14000 and R16000. Availability on each of the four pairs is not established. |
| `EV_DECODED_INSTR` | 0x1 | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Decoded instructions, from SGI's table. |
| `EV_FAILED_SC` | 0x5 | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Failed conditional stores, from SGI's table. |
| `EV_MISPREDICT` | 0x18 | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Mispredicted branches, from SGI's table. |
| `EV_PREFETCH_EXEC` | 0x10 | established | NEC VR10000 Series user's manual, Table 11-24; SGI SpeedShop User's Guide Table 4-3 | Executed prefetch instructions. This is the lowest event number that needs bit 9 of the event select. |
| `EV_RETIRED_FP` | 0x15 | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Graduated floating-point instructions, from SGI's table. |
| `EV_RETIRED_INSTR` | 0xf | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Graduated instructions, from SGI's table. SGI calls these graduated instructions. |
| `EV_SCACHE_ECC_CORRECTABLE` | 0x8 | established | NEC VR10000 Series user's manual, Table 11-24; SGI SpeedShop User's Guide Table 4-3 | Correctable ECC errors on secondary-cache data. The NEC manual and SGI's table both give this numbering. |
| `EV_TLB_MISS` | 0x17 | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | TLB misses, from SGI's table. |
| `EV_UNIMPLEMENTED` | 0xe | established | SGI SpeedShop User's Guide 007-3311-011, Table 4-3 | Entry 14 of SGI's table is marked unimplemented. It is not a usable event. |
| `PAIR0_CNT_SEL` | 0x1 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 0's counter. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR0_CTL_SEL` | 0x0 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 0's control register. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR1_CNT_SEL` | 0x3 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 1's counter. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR1_CTL_SEL` | 0x2 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 1's control register. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR2_CNT_SEL` | 0x5 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 2's counter. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR2_CTL_SEL` | 0x4 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 2's control register. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR3_CNT_SEL` | 0x7 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 3's counter. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIR3_CTL_SEL` | 0x6 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, r1nkperf register access routines (0xc000000000063514 to 0xc0000000000636ac) | CP0 register 25 selector of pair 3's control register. The R12000 selector map in the NEC manual agrees (printed p. 249). |
| `PAIRS` | 0x4 | established | IRIX kernel; IRIX 6.5.30 IP35 kernel, mlreset (0xc00000000004d950) and r12k_perf_overflow_intr (0xc000000000063484) | Number of control and counter pairs IRIX uses on implementation 0x0e and 0x0f. The Linux driver selects four for the R12000, R14000 and R16000 and two for the R10000. NEC defines four for the R12000 (printed p. 250). |
| `R12K_CTL0_TRIGGER_MASK` | 0x18000 | unknown | NEC VR10000 Series user's manual, printed p. 247 | R12000 only: the trigger field, bits 16:15 of control 0. Whether the R14000 has this field is not established. |
| `R12K_CTL3_LEVEL_BIT` | 0x8000 | unknown | NEC VR10000 Series user's manual, printed p. 247 | R12000 only: the L1 or L2 selector, bit 15 of control 3. Whether the R14000 has this bit is not established. |
| `R12K_CTL_COND_MASK` | 0x7c00 | unknown | NEC VR10000 Series user's manual, printed p. 247 | R12000 only: the conditional-count field, bits 14:10 of each control register. Whether the R14000 has this field is not established. |
