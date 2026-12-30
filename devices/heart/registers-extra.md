<!-- generated from devices/heart/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 b088b84eb6c08ced5866997aaf51898f426246d12f48feebab8869c0e472cc03 -->

# HEART registers outside the census

Unit `heart_extra`, macro prefix `HEART`.
Default source: shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `sdram_mode` | 0x8 | w | 64 |  |  | unknown | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers; IP30 PROM 4.17 image, stores at 0xbfc0099c and 0xbfc30754; platforms/ip30/memory-setup.md |
| `mem_ref` | 0x10 | w | 64 |  |  | unknown | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers; IP30 PROM 4.17 image, stores at 0xbfc009d8 and 0xbfc30790; platforms/ip30/memory-setup.md |
| `mlan_ctl` | 0xb8 | rw | 64 |  |  | unknown | inferred | OpenBSD SGI Crossbow HEART driver at 7011342f6a72: one 64-bit uncached access per pulse, no other user |

### Register `sdram_mode`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18:16 | `phys_bank` | established |  | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | physical bank the mode word is sent to |
| 6:4 | `cas_latency` | inferred |  | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | SDRAM mode register latency field; the PROM writes 2 |
| 3 | `wrap_type` | inferred |  | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | 0, sequential |
| 2:0 | `burst_length` | inferred |  | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | the PROM writes code 1, a burst of 2 |

### Register `mem_ref`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:16 | `lines` | established |  | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | lines refreshed per burst; the PROM writes 8 |
| 15:0 | `period` | established |  | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | refresh period in memory clocks; the PROM writes 0x4000 |

### Register `mlan_ctl`

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `BANK_CFG` | 32 | established | IRIX source; IP30 PROM 4.17 memory sizing; IP30 PROM 4.17 image, table at 0xbfc1bf78, sizing from 0xbfc01350; platforms/ip30/memory-setup.md |

### Word `BANK_CFG`

One bank configuration word, 32 bits, one for each bank.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `valid` | established |  | IRIX source; IP30 PROM 4.17 memory sizing |  |
| 24:22 | `density` | established |  | IRIX source; IP30 PROM 4.17 memory sizing | bit 22 64 Mbit parts, bit 24 second chip select; the other codes are inferred |
| 21:16 | `size` | established |  | IRIX source; IP30 PROM 4.17 memory sizing | bank size in 32 MiB units, minus one |
| 8:0 | `base` | established |  | IRIX source; IP30 PROM 4.17 memory sizing | bank base in 32 MiB units above the RAM base |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `MEMCFG_ADDR_MASK` | 0x1ff | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | bits 8:0 of a bank configuration word, the base field; OpenBSD HEART_MEMORY_ADDR_MASK |
| `MEMCFG_SIZE_MASK` | 0x3f0000 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | bits 21:16 of a bank configuration word, the size field; OpenBSD HEART_MEMORY_SIZE_MASK |
| `MEMCFG_SIZE_SHIFT` | 0x10 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | shift of the size field; OpenBSD HEART_MEMORY_SIZE_SHIFT |
| `MEMCFG_UNIT_SHIFT` | 0x19 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | a field step is 2^25 bytes, 32 MiB; OpenBSD HEART_MEMORY_UNIT_SHIFT |
| `MEMCFG_VALID` | 0x80000000 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | bit 31 of a bank configuration word; OpenBSD HEART_MEMORY_VALID |
| `MLAN_DATA_SHIFT` | 0x2 | inferred | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | data count of a MicroLAN command, shifted to bit 2; OpenBSD SGI HEART one-wire pulse routine |
| `MLAN_DONE` | 0x2 | inferred | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | completion bit the driver polls after a command; OpenBSD SGI HEART one-wire pulse routine |
| `MLAN_PULSE_SHIFT` | 0xa | inferred | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | pulse count of a MicroLAN command, shifted to bit 10; OpenBSD SGI HEART one-wire pulse routine |
| `MLAN_SAMPLE` | 0x1 | inferred | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | sampled wire level the driver returns after completion; OpenBSD SGI HEART one-wire pulse routine |
| `WIDGET_ERR_LOWER` | 0x78 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | failed PIO latch, lower: address 31:0 |
| `WIDGET_ERR_TYPE` | 0x60 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | widget error type; bit names [E] from the monitor table; kernel writes back the value it read, clear rule [I]; bits 0 and 10, 11 meaning [U] |
| `WIDGET_ERR_UPPER` | 0x70 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | failed PIO latch, upper: bits 7:0 address 39:32, 23:22 processor, 15 read/write flag (sense [I]); cleared with the error type [I] |
| `WIDGET_RD_TIMEOUT_LATCH` | 0x90 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | PIO read-timeout latch: bits 19:18 processor, 15:12 widget port, 11:0 address bits 23:12 |
| `WIDGET_REQ_TIMEOUT` | 0x28 | established | shipped Octane PROM memory set-up; HEART widget face from the monitor decode table and the public Linux and OpenBSD headers | value 0x28 (40) read from one Octane2 by its owner, the 32-bit value in the low half of the slot; kernel stores of 40000 and 128 reach it through a pointer and the destination is [I]; tick unit [U]: settle by a timed uncached read of an unclaimed widget address at two programmed values (hardware) |
