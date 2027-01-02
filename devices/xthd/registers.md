<!-- generated from devices/xthd/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 d3b8e3987e3782df3b809fe1f085fea2cdc2ec3558db8b8384958d10475cab8c -->

# SGI HD I/O board (XT-HDIO) XIO video board: widget window, XG block, FPGA load, GIF register file and FPGA registers

Register contract of the HD I/O board's 16 MiB widget window, as the shipped kernel driver (the XT-HD 1.2 build for the Origin 3000 family), the user-space video library module and the board's diagnostic use it. Every offset is a byte offset from the window base and every register is a 32-bit word. Grades follow the contract pages: established means the access was read in full from a shipped binary, inferred means the item is reasoned from names or shape, unknown means nothing shipped settles it. Where a position or formula is established and only the role is inferred, the item is graded established and its doc says what is inferred. The GIF register file (window base plus 0x800000) is a file of 64-bit slots at an 8-byte stride. Software only ever reaches the low 32-bit word of a slot, at slot base plus 4. No reset value of any register is known.

Unit `xthd`, macro prefix `XTHD`.
Default source: shipped kernel driver and video library readings.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `widget_status` | 0xc | r | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x93c |
| `widget_control` | 0x24 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3a84 |
| `xg_req_timeout` | 0x2c | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3a00 |
| `int_dest_hi` | 0x34 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3a84 |
| `int_dest_lo` | 0x3c | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3a84 |
| `xg_int_vectors` | 0x5c | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3a84 |
| `xg_config` | 0x64 | r | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x93c |
| `xg_error_cause` | 0x6c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |
| `xg_water_mark` | 0x74 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3a84; HT |
| `xg_mapram_err_addr` | 0x94 | r | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x1945c |
| `xg_nic` | 0x9c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x93c |
| `map_ram` | 0x100000 | w | 32 | 32768 |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x14eb0 and 0x15458 |
| `fpga_prog` | 0x120000 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |
| `gif_reset` | 0x800004 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3dec; L 0x53f172c |
| `gif_prog_control` | 0x80000c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f1720 |
| `pipe_dma_control` | 0x800014 | rw | 32 | 2 |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0xa03c; HT |
| `pipe_start_addr` | 0x80001c | rw | 32 | 2 |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x4834 |
| `pipe_raster` | 0x800024 | rw | 32 | 2 |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x4834 |
| `pipe1_ring_ptr_reset` | 0x800044 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3dec |
| `pipe1_reset_word` | 0x80004c | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0xa03c |
| `pipe0_ring_ptr_reset` | 0x800054 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3dec |
| `pipe0_reset_word` | 0x80005c | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0xa03c |
| `gif_ident` | 0x800064 | r | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x3dec |
| `ust_msc_counter` | 0x80006c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0x56e0 |
| `pack_r0800` | 0x800804 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `pack_r0808` | 0x80080c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e7f80 |
| `pack_r0810` | 0x800814 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `pack_misc_sel` | 0x800824 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `pack_r0840` | 0x800844 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `pack_r0848` | 0x80084c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `pack_r0850` | 0x800854 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `unpack_r1000` | 0x801004 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `unpack_r1008` | 0x80100c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `unpack_misc_sel` | 0x80101c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `unpack_r1040` | 0x801044 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `unpack_r1048` | 0x80104c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53e4ce0 |
| `vif_control` | 0x801804 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |
| `vif_enable` | 0x80180c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0xa03c |
| `vif_dmux` | 0x80182c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |
| `hdoc_status` | 0x802004 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |
| `hdoc_enable` | 0x80200c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; K35X .text 0xa03c |
| `hdoc_format` | 0x802014 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `hdoc_xcc_rden` | 0x80201c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `hdoc_trs_hblank` | 0x802024 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `hdoc_line_regs` | 0x80202c | rw | 32 | 5 |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450; HT |
| `hdoc_xcc_rden2` | 0x802054 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `hdoc_resync` | 0x802064 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f0110 |
| `hdoc_resync_wndw` | 0x80206c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f0110 |
| `hdoc_data_rden` | 0x802074 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `hdoc_fifoa_wen` | 0x80207c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `hdoc_fifob_wen` | 0x802084 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53eb450 |
| `ixcc_control0` | 0x802804 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ea100; HT |
| `ixcc_control1` | 0x80280c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ea100; HT |
| `ixcc_lut_control` | 0x802814 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53edaf0; HT |
| `ixcc_lut_data` | 0x80281c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53edaf0 |
| `oxcc_control0` | 0x803004 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ea100; HT |
| `oxcc_control1` | 0x80300c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ea100; HT |
| `oxcc_lut_control` | 0x803014 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53edaf0; HT |
| `oxcc_lut_data` | 0x80301c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53edaf0 |
| `hint_data` | 0x803804 | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ef840 and 0x53ef8e0 |
| `hint_addr` | 0x80380c | rw | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53ef840, 0x53ef8e0, 0x53ee800 and 0x53ef030 |
| `pack_byte_port` | 0x880804 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f1bcc, table 0x540fa38 |
| `unpack_byte_port` | 0x881004 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f1bcc, table 0x540fa38 |
| `vif_byte_port` | 0x881804 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f1bcc, table 0x540fa38 |
| `hdoc_byte_port` | 0x882004 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f1bcc, table 0x540fa38 |
| `bridge_byte_port` | 0x883804 | w | 32 |  |  | unknown | established | shipped kernel driver and video library readings; L 0x53f1bcc, table 0x540fa38 |

### Register `widget_status`

Widget status. Attach reads it once and tests bit 5 only: when set it prints that the XIO slot is the slower 400 MB/s kind. What the bit encodes is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `link_slow` | established |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |

### Register `widget_control`

Widget control. XG initialisation stores the board's widget number, the interrupt target widget and the constant 0x3200; graphics initialisation then ORs bit 17, the XG error interrupt enable. The error handler re-runs XG initialisation and sets bit 17 again; detach clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:22 | `int_target` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 17 | `xg_error_int_enable` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 15:12 | `link_credit` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 | the boot PROM writes 3 here and the driver constant holds the same 3; the name is that of the field in other widgets' control words |
| 9 | `const_bit9` | unknown |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 3:0 | `widget_number` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |

### Register `xg_req_timeout`

Request timeout slot of the common widget block. GIF initialisation stores 0 just before it enables the XG error interrupt, and nothing reads it. Attach and the error handler do not write it. The role is inferred from the slot.

### Register `int_dest_hi`

Interrupt destination, upper: address bits 47:32 with the target widget above them. One destination serves all three interrupts.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:16 | `target_id` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 15:0 | `addr_hi` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |

### Register `int_dest_lo`

Interrupt destination, lower: low 32 bits of the interrupt address.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `addr_lo` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |

### Register `xg_int_vectors`

Interrupt vectors of the three sources, with the constant 0x20100 ORed in. The two constant bits are inferred to be per-source enables.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:18 | `error_vector` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 17 | `const_bit17` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 16:9 | `gv1_vector` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 8 | `const_bit8` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |
| 7:0 | `gv0_vector` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84 |  |

### Register `xg_config`

Configuration word. Attach requires subsystem 1 and prints the map-RAM size as 32k times the size code.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `mapram_type` | established |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |
| 5:3 | `mapram_size_code` | established |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |
| 2:0 | `subsystem` | established |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |

### Register `xg_error_cause`

Error cause. GIF initialisation reads it (a non-zero value is reported) and writes it back. The error handler reads it after a widget reset, writes the value back and expects 0. Write-one-to-clear is inferred. The user library also stores 0 here repeatedly as a bus delay between FPGA programming steps.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `bit31_untested` | unknown |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 30 | `xtalk_write_full_fifo` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 29 | `guava_write_too_few` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 28 | `idma_resp_invalid_tag` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 27 | `idma_resp_size` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 26 | `odma_fifo_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 25 | `cmd_fifo_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 24 | `gfx_dword_credit_underflow` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 | never tested by the handler; the assignment comes from the order of the messages |
| 23 | `gfx_dword_credit_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 22 | `gfx_cacheline_credit_underflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 | the handler also prints the double-word underflow message when this bit is set |
| 21 | `gfx_cacheline_credit_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 20 | `xtalk_resp_credit_underflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 19 | `xtalk_resp_credit_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 18 | `xtalk_req_credit_underflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 17 | `xtalk_req_credit_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 16 | `guava_bus_parity` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 15 | `guava_bus_data_parity` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 14 | `guava_bus_cmd_parity` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 13 | `mapram_invalid` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 12 | `mapram_parity` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 11 | `gfx_fifo_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 10 | `xtalk_request` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 9 | `xtalk_response` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 8 | `xtalk_read_req_timeout` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 7 | `xtalk_bad_command` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 6 | `xtalk_address` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 5 | `guava_bad_interrupt` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 4 | `guava_bad_command` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 3 | `guava_valid_when_idle` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 2 | `guava_pio_cmd_resp_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 1 | `guava_pio_data_resp_overflow` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |
| 0 | `guava_overlap` | established |  | shipped kernel driver and video library readings; K35X .text 0x1945c; L 0x53f0a18 |  |

### Register `xg_water_mark`

Water marks (the diagnostic's name). XG initialisation keeps bits 27:16 of the current value, forces bits 15:0 to 0x3f40 and bits 31:28 to 0. The diagnostic treats bits 27:0 as storage.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `forced_zero` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84; HT |  |
| 27:22 | `mark_b` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84; HT |  |
| 21:16 | `mark_a` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x3a84; HT |  |
| 15:0 | `fixed_low` | established |  | shipped kernel driver and video library readings; K35X .text 0x3a84; HT |  |

### Register `xg_mapram_err_addr`

Map-RAM entry address printed by the error handler for error bits 12 and 13.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `entry_addr` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x1945c | the handler passes the whole word to a five-hex-digit format, without a mask |

### Register `xg_nic`

One-wire port of the board's identity memory. The driver passes this address to the kernel's one-wire routine, so the bit layout is that routine's, which this unit did not disassemble. It is inferred from the DM3 reading of the Octane2 kernel's copy: a pulse value stored from bit 10 up, a sample value from bit 2 up, done in bit 1, data in bit 0. Bits 2 and 10 are the low bits of the two values; their widths are unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `pulse` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |
| 2 | `sample` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |
| 1 | `done` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |
| 0 | `data` | inferred |  | shipped kernel driver and video library readings; K35X .text 0x93c |  |

### Register `map_ram`

One entry per 16 KiB page of board DMA address, indexed by the address shifted right 14. Valid: bit 29 set and the page number in bits 27:2. Invalid: bit 28 set, with a down count in the low bits.

Array of 32768 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `valid` | established |  | shipped kernel driver and video library readings; K35X .text 0x14eb0 and 0x15458 |  |
| 28 | `invalid` | established |  | shipped kernel driver and video library readings; K35X .text 0x14eb0 and 0x15458 |  |
| 27:2 | `page` | established |  | shipped kernel driver and video library readings; K35X .text 0x14eb0 and 0x15458 |  |

### Register `fpga_prog`

FPGA programming and status word. Bit 0 set means the GIF FPGA is configured; the kernel reads it before touching any GIF register and clocks GIF bytes in for the library, with the byte in bits 7:0, the clock in bit 8 and bit 9 high. The library starts a GIF load by storing 0x300, 0x100, 0x300, so bit 9 pulsed low is inferred to be the programming pin. Every other FPGA has a DONE and an INIT bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `hint_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 14 | `hint_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 13 | `hdoc_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 12 | `hdoc_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 11 | `vif_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 10 | `vif_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 9 | `oxcc_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 8 | `oxcc_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 7 | `ixcc_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 6 | `ixcc_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 5 | `unpacker_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 4 | `unpacker_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 3 | `packer_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 2 | `packer_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 1 | `gif_init` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |
| 0 | `gif_done` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 |  |

### Register `gif_reset`

GIF reset and enable word. Graphics initialisation stores 0 when asked to reinitialise; the library streams FPGA bytes to it plus a port offset.

### Register `gif_prog_control`

Selects one FPGA behind the GIF and strobes its programming pin.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `prog_strobe` | established |  | shipped kernel driver and video library readings; L 0x53f1720 |  |
| 6:0 | `fpga_select` | established |  | shipped kernel driver and video library readings; L 0x53f1720 |  |

### Register `pipe_dma_control`

DMA control of pipe 0; pipe 1 follows 0x18 higher. Driver shadow plus slot valid, abort and field-event bits. Initial shadows are 0xea040 (pipe 0) and 0xa040 (pipe 1). Bits 10, 9 and 12 follow the raster configuration.

Array of 2 registers, stride 24.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `field_events` | inferred |  | shipped kernel driver and video library readings; K35X .text 0xa03c; HT | set on every arming store, and the driver posts field events only when it is set; what the board does with it is unknown |
| 12 | `cfg_bit12` | inferred |  | shipped kernel driver and video library readings; K35X .text 0xa03c; HT | taken from the raster block's flip flag |
| 10 | `cfg_bit10` | established |  | shipped kernel driver and video library readings; K35X .text 0xa03c; HT | set for the repeat-one-field mode |
| 9 | `cfg_bit9` | established |  | shipped kernel driver and video library readings; K35X .text 0xa03c; HT | set when the raster block's interleaved-frames halfword is non-zero |
| 4 | `abort` | established |  | shipped kernel driver and video library readings; K35X .text 0xa03c; HT |  |
| 3:0 | `slot_valid` | established |  | shipped kernel driver and video library readings; K35X .text 0xa03c; HT |  |

### Register `pipe_start_addr`

Byte offset of the first line inside the active slot's 16 MiB window: 0, or the last line for a vertical flip. The driver rejects values of 16 MiB or more.

Array of 2 registers, stride 24.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `start_addr` | established |  | shipped kernel driver and video library readings; K35X .text 0x4834 |  |

### Register `pipe_raster`

Raster shape of the transfer.

Array of 2 registers, stride 24.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26 | `flag26` | established |  | shipped kernel driver and video library readings; K35X .text 0x4834 | set when another raster-block word is non-zero |
| 25 | `progressive` | established |  | shipped kernel driver and video library readings; K35X .text 0x4834 |  |
| 24 | `flag24` | established |  | shipped kernel driver and video library readings; K35X .text 0x4834 | set when a raster-block halfword is zero |
| 23:12 | `field_lines` | established |  | shipped kernel driver and video library readings; K35X .text 0x4834 |  |
| 11:0 | `line_words` | established |  | shipped kernel driver and video library readings; K35X .text 0x4834 | line length in 32-bit words; even |

### Register `pipe1_ring_ptr_reset`

Stored 0 when pipe 1's status ring is set up; inferred to reset the board's write index.

### Register `pipe1_reset_word`

Stored 0 at the start of a pipe 1 transfer.

### Register `pipe0_ring_ptr_reset`

Stored 0 when pipe 0's status ring is set up; inferred to reset the board's write index.

### Register `pipe0_reset_word`

Stored 0 at the start of a pipe 0 transfer.

### Register `gif_ident`

Identity of the loaded GIF image: the upper 24 bits spell GIF, the low byte is a version.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `magic` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dec |  |
| 7:0 | `version` | established |  | shipped kernel driver and video library readings; K35X .text 0x3dec |  |

### Register `ust_msc_counter`

Stored 0 when the board's time counter is synchronised with the host's.

### Register `pack_r0800`

Packer word; the library stores 0x1f001f.

### Register `pack_r0808`

Input transfer size: the library stores (count - 1) | 0x1f0000 before each input transfer.

### Register `pack_r0810`

Packer word; the library stores 0x1f0008.

### Register `pack_misc_sel`

Packer miscellaneous select; the library stores 1.

### Register `pack_r0840`

Packer word; 0xd00 for a main board suffix below 2, or suffix 2 with a revision below D, otherwise 0x1000.

### Register `pack_r0848`

Packer word; the same value as 0x800844.

### Register `pack_r0850`

Packer word; the library stores 0xd00.

### Register `unpack_r1000`

Unpacker word; the library stores 0x1600008.

### Register `unpack_r1008`

Unpacker word; the library stores 0x32001f.

### Register `unpack_misc_sel`

Unpacker miscellaneous select; the library stores 0x0fffe0f9.

### Register `unpack_r1040`

Unpacker word; 0xd00 for a main board suffix below 2, or suffix 2 with a revision below D, otherwise 0x1000.

### Register `unpack_r1048`

Unpacker word; the library stores 0xd00.

### Register `vif_control`

Video input control. Initialised to 0x380 and then bit 7 cleared.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `timing_flag` | inferred |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 9:8 | `const_8_9` | unknown |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 7 | `bit7` | established |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 5:4 | `sync_source` | inferred |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 1 | `bit1` | inferred |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 | with bit 5, masked for loopback |
| 0 | `bit0` | unknown |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |

### Register `vif_enable`

Bit 0 enables video input; the kernel shadows it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | shipped kernel driver and video library readings; K35X .text 0xa03c |  |

### Register `vif_dmux`

Input demultiplexer; initialised to 0x28.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | unknown |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 5 | `bit5` | unknown |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 4:3 | `mode` | established |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |
| 2:0 | `selector` | inferred |  | shipped kernel driver and video library readings; L 0x53ea430 and 0x53ea6d0 |  |

### Register `hdoc_status`

Output control. The library initialises it to 0xd800b without a genlock daughtercard and 0xc0000 with one, and holds bit 24 set while it reprograms.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `hold_off` | established |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 23 | `e_to_e` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 22 | `bit22` | unknown |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 17 | `sync_sel_17` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 16:15 | `clock_sel_16_15` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 12 | `timing_flag` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 11 | `flag11` | unknown |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 10 | `flag10` | unknown |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 9:7 | `format_sel` | established |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 6:5 | `sel_6_5` | established |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 4 | `sync_sel_4` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 3 | `sync_sel_3` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |
| 1:0 | `clock_sel_1_0` | inferred |  | shipped kernel driver and video library readings; L 0x53ec7d0 and 0x53ece50 |  |

### Register `hdoc_enable`

Bit 0 enables video output; the kernel shadows it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | shipped kernel driver and video library readings; K35X .text 0xa03c |  |

### Register `hdoc_format`

Output raster size.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:12 | `lines_minus_1` | established |  | shipped kernel driver and video library readings; L 0x53eb450 |  |
| 11:0 | `samples_minus_1` | established |  | shipped kernel driver and video library readings; L 0x53eb450 |  |

### Register `hdoc_xcc_rden`

(width + 59) in the low field, ORed with 0x3b000.

### Register `hdoc_trs_hblank`

(width + 8) << 12 | 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:12 | `hblank_end` | established |  | shipped kernel driver and video library readings; L 0x53eb450 |  |
| 11:0 | `mode` | established |  | shipped kernel driver and video library readings; L 0x53eb450 |  |

### Register `hdoc_line_regs`

Five words of two 11-bit line numbers: active video and vertical blanking of each field, and the field bit.

Array of 5 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:11 | `line1` | established |  | shipped kernel driver and video library readings; L 0x53eb450; HT |  |
| 10:0 | `line0` | established |  | shipped kernel driver and video library readings; L 0x53eb450; HT |  |

### Register `hdoc_xcc_rden2`

The same value as 0x80201c.

### Register `hdoc_resync`

Line and sample at which output resynchronises.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:12 | `line` | established |  | shipped kernel driver and video library readings; L 0x53f0110 |  |
| 11:0 | `sample` | established |  | shipped kernel driver and video library readings; L 0x53f0110 |  |

### Register `hdoc_resync_wndw`

Resynchronisation window end, 7 samples after the resync point.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:12 | `line` | established |  | shipped kernel driver and video library readings; L 0x53f0110 |  |
| 11:0 | `sample` | established |  | shipped kernel driver and video library readings; L 0x53f0110 |  |

### Register `hdoc_data_rden`

(width + 2) | 0x2000.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:12 | `mode` | established |  | shipped kernel driver and video library readings; L 0x53eb450 |  |
| 11:0 | `end` | established |  | shipped kernel driver and video library readings; L 0x53eb450 |  |

### Register `hdoc_fifoa_wen`

FIFO A write enable timing; the library stores 0x44.

### Register `hdoc_fifob_wen`

FIFO B write enable timing; the library stores 0x2046.

### Register `ixcc_control0`

Input converter control 0; written by the library after loading the image.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:0 | `storage` | established |  | shipped kernel driver and video library readings; L 0x53ea100; HT |  |

### Register `ixcc_control1`

Input converter control 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `storage` | established |  | shipped kernel driver and video library readings; L 0x53ea100; HT |  |

### Register `ixcc_lut_control`

Lookup-table load control: 0, 8, component code ORed with 0x10, 8192 data words, then 8 and 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `storage` | established |  | shipped kernel driver and video library readings; L 0x53edaf0; HT |  |

### Register `ixcc_lut_data`

Lookup-table data port.

### Register `oxcc_control0`

Output converter control 0; written by the library after loading the image.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:0 | `storage` | established |  | shipped kernel driver and video library readings; L 0x53ea100; HT |  |

### Register `oxcc_control1`

Output converter control 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:0 | `storage` | established |  | shipped kernel driver and video library readings; L 0x53ea100; HT |  |

### Register `oxcc_lut_control`

Lookup-table load control: 0, 8, component code ORed with 0x10, 8192 data words, then 8 and 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `storage` | established |  | shipped kernel driver and video library readings; L 0x53edaf0; HT |  |

### Register `oxcc_lut_data`

Lookup-table data port.

### Register `hint_data`

Data of the indirect register file on the genlock daughtercard; 8 bits are used, wider values take two indexes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `value` | established |  | shipped kernel driver and video library readings; L 0x53ef840 and 0x53ef8e0 |  |

### Register `hint_addr`

Index of the indirect register file when written, stored before each data access. A read is a status word: bit 0 set when a byte from the I2C controller registers (indexes 128 and 129) is ready, bit 1 set when a phase reading (index 13) is ready.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `phase_ready` | established |  | shipped kernel driver and video library readings; L 0x53ef840, 0x53ef8e0, 0x53ee800 and 0x53ef030 |  |
| 0 | `i2c_ready` | established |  | shipped kernel driver and video library readings; L 0x53ef840, 0x53ef8e0, 0x53ee800 and 0x53ef030 |  |

### Register `pack_byte_port`

Packer configuration byte port, 0x880004 plus the base of the FPGA's register block, 0x800. Bytes are stored after bit 7 of 0x800804 reads 1, which the library polls up to 10 times. The offset is the library's FPGA table entry.

### Register `unpack_byte_port`

Unpacker configuration byte port, 0x880004 plus the base of the FPGA's register block, 0x1000. Bytes are stored after bit 7 of 0x801004 reads 1, which the library polls up to 10 times. The offset is the library's FPGA table entry.

### Register `vif_byte_port`

Video input formatter configuration byte port, 0x880004 plus the base of the FPGA's register block, 0x1800. Bytes are stored after bit 7 of 0x801804 reads 1, which the library polls up to 10 times. The offset is the library's FPGA table entry.

### Register `hdoc_byte_port`

Output controller configuration byte port, 0x880004 plus the base of the FPGA's register block, 0x2000. Bytes are stored after bit 7 of 0x802004 reads 1, which the library polls up to 10 times. The offset is the library's FPGA table entry.

### Register `bridge_byte_port`

Daughtercard bridge FPGA configuration byte port, 0x880004 plus the base of the FPGA's register block, 0x3800. Bytes are stored after bit 7 of 0x803804 reads 1, which the library polls up to 10 times. The offset is the library's FPGA table entry.

## Enums

### Enum `fpga_select`

One-hot select the library writes to the programming control register, bits 6:0.

| Label | Value | Grade | Source |
|---|---|---|---|
| `packer` | 1 | established | shipped kernel driver and video library readings |
| `unpacker` | 2 | established | shipped kernel driver and video library readings |
| `vif` | 4 | established | shipped kernel driver and video library readings |
| `hdoc` | 8 | established | shipped kernel driver and video library readings |
| `ixcc` | 16 | established | shipped kernel driver and video library readings |
| `oxcc` | 32 | established | shipped kernel driver and video library readings |
| `hint` | 64 | established | shipped kernel driver and video library readings |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `widget_control` | 0x3200 | vector | const_bit9=1, link_credit=3, xg_error_int_enable=0 |
