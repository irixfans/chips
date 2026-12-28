<!-- generated from devices/router_nl3/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 58946c9450c0405f8c9b9ea188b2152e33643aa1ac7c6ef1bad439c6e529a0c3 -->

# NUMAlink 3 router: chip-wide and per-port registers, as the SHub 1 PROM's table names them

Register numbers, names and bit ranges come from the register description table for the NUMAlink 3 router in the SHub 1 PROM image (names with the prefix RR_, here without it). The table gives each register's number in the router's own register space, its name and its fields with bit positions and a small access code. The Origin 3000 PROM 6.210 carries the same registers, offsets, fields and access modes, and adds a reset value per field; resets are read from it. Neither table states what a register does, so roles are inferred from the names. Access codes are the PROMs' own legend (R read-only, RC clears on read, WS special action on write, RW, RWC write one to clear, RWS special action on read or write, 1 hardwired one). Width 64 is inferred: every number is a multiple of 8 and the SHub's own vector accesses are doublewords. Registers in the port space are offsets from a port block base, ((L+1) & 0xe) << 15 | ((L+1) & 1) << 11 for link L = 1 to 8; the table lists all eight copies with identical fields. 'established' means the name, number and bit range are read from that PROM table, not measured and not from a router document. The prose is in devices/router_nl3/README.md.

Unit `router_nl3`, macro prefix `ROUTER_NL3`.
Default source: SHub 1 PROM image 10.54: NUMAlink 3 router register description table.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| port | byte | Offsets from the base of one port's register block. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `status_rev_id` | 0x0 | rw | 64 |  |  | 0x13017049 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 0, file offset 0x163ee8; SHub 1 PROM 10.54 table |
| `port_reset` | 0x8 | w | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 1, file offset 0x163f00; SHub 1 PROM 10.54 table |
| `protection_config` | 0x10 | rw | 64 |  |  | 0xff (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 2, file offset 0x163f18; SHub 1 PROM 10.54 table |
| `global_port_def` | 0x18 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 3, file offset 0x163f30; SHub 1 PROM 10.54 table |
| `global_parms0` | 0x20 | rw | 64 |  |  | 0x1d7fffff01ff7e1 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 4, file offset 0x163f48; SHub 1 PROM 10.54 table |
| `global_parms1` | 0x28 | rw | 64 |  |  | 0xffffe000 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 5, file offset 0x163f60; SHub 1 PROM 10.54 table |
| `diag_parms` | 0x30 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 6, file offset 0x163f78; SHub 1 PROM 10.54 table |
| `debug_addr` | 0x38 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 7, file offset 0x163f90; SHub 1 PROM 10.54 table |
| `lb_to_l2` | 0x40 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 8, file offset 0x163fa8; SHub 1 PROM 10.54 table |
| `l2_to_lb` | 0x48 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 9, file offset 0x163fc0; SHub 1 PROM 10.54 table |
| `jbus_control` | 0x50 | rw | 64 |  |  | 0x32020 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 10, file offset 0x163fd8; SHub 1 PROM 10.54 table |
| `scratch_reg0` | 0x100 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 11, file offset 0x163ff0; SHub 1 PROM 10.54 table |
| `scratch_reg1` | 0x108 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 12, file offset 0x164008; SHub 1 PROM 10.54 table |
| `scratch_reg2` | 0x110 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 13, file offset 0x164020; SHub 1 PROM 10.54 table |
| `scratch_reg3` | 0x118 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 14, file offset 0x164038; SHub 1 PROM 10.54 table |
| `scratch_reg4` | 0x120 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 15, file offset 0x164050; SHub 1 PROM 10.54 table |
| `jbus0_0` | 0x200 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 16, file offset 0x164068; SHub 1 PROM 10.54 table |
| `jbus0_1` | 0x208 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 17, file offset 0x164080; SHub 1 PROM 10.54 table |
| `jbus0_2` | 0x210 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 18, file offset 0x164098; SHub 1 PROM 10.54 table |
| `jbus0_3` | 0x218 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 19, file offset 0x1640b0; SHub 1 PROM 10.54 table |
| `jbus0_4` | 0x220 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 20, file offset 0x1640c8; SHub 1 PROM 10.54 table |
| `jbus0_5` | 0x228 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 21, file offset 0x1640e0; SHub 1 PROM 10.54 table |
| `jbus0_6` | 0x230 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 22, file offset 0x1640f8; SHub 1 PROM 10.54 table |
| `jbus0_7` | 0x238 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 23, file offset 0x164110; SHub 1 PROM 10.54 table |
| `jbus1_0` | 0x240 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 24, file offset 0x164128; SHub 1 PROM 10.54 table |
| `jbus1_1` | 0x248 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 25, file offset 0x164140; SHub 1 PROM 10.54 table |
| `jbus1_2` | 0x250 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 26, file offset 0x164158; SHub 1 PROM 10.54 table |
| `jbus1_3` | 0x258 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 27, file offset 0x164170; SHub 1 PROM 10.54 table |
| `jbus1_4` | 0x260 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 28, file offset 0x164188; SHub 1 PROM 10.54 table |
| `jbus1_5` | 0x268 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 29, file offset 0x1641a0; SHub 1 PROM 10.54 table |
| `jbus1_6` | 0x270 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 30, file offset 0x1641b8; SHub 1 PROM 10.54 table |
| `jbus1_7` | 0x278 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 31, file offset 0x1641d0; SHub 1 PROM 10.54 table |
| `scratch_reg0_wz` | 0x500 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 32, file offset 0x1641e8; SHub 1 PROM 10.54 table |
| `scratch_reg1_wz` | 0x508 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 33, file offset 0x164200; SHub 1 PROM 10.54 table |
| `scratch_reg2_wz` | 0x510 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 34, file offset 0x164218; SHub 1 PROM 10.54 table |
| `scratch_reg3_sz` | 0x518 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 35, file offset 0x164230; SHub 1 PROM 10.54 table |
| `scratch_reg4_sz` | 0x520 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 36, file offset 0x164248; SHub 1 PROM 10.54 table |
| `vector_hw_bar` | 0x8000 | rw | 64 |  |  | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 37, file offset 0x164260; SHub 1 PROM 10.54 table |
| `port_parms` | 0x0 | rw | 64 |  | port | 0xf001bf0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 38, file offset 0x164278; SHub 1 PROM 10.54 table |
| `status_error` | 0x8 | rw | 64 |  | port | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 46, file offset 0x164338; SHub 1 PROM 10.54 table |
| `channel_test` | 0x10 | rw | 64 |  | port | 0xa5fffff (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 54, file offset 0x1643f8; SHub 1 PROM 10.54 table |
| `reset_mask` | 0x18 | rw | 64 |  | port | 0xff (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 62, file offset 0x1644b8; SHub 1 PROM 10.54 table |
| `histogram0` | 0x20 | rw | 64 |  | port | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 70, file offset 0x164578; SHub 1 PROM 10.54 table |
| `histogram1` | 0x28 | rw | 64 |  | port | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 78, file offset 0x164638; SHub 1 PROM 10.54 table |
| `histogram0_rc` | 0x30 | rw | 64 |  | port | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 86, file offset 0x1646f8; SHub 1 PROM 10.54 table |
| `histogram1_rc` | 0x38 | rw | 64 |  | port | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 94, file offset 0x1647b8; SHub 1 PROM 10.54 table |
| `error_clear` | 0x88 | rw | 64 |  | port | 0x0 (established; Origin 3000 PROM 6.210 router register description table) | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 102, file offset 0x164878; SHub 1 PROM 10.54 table |
| `global_table` | 0x100 | rw | 64 | 16 | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 110, file offset 0x164938; SHub 1 PROM 10.54 table |
| `local_table` | 0x200 | rw | 64 | 128 | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table; Origin 3000 PROM 6.210 record 118, file offset 0x1649f8; SHub 1 PROM 10.54 table |

### Register `status_rev_id`

PROM register RR_STATUS_REV_ID. Name, offset, fields and access read from the table; role inferred from the names. The reset value leaves bits 55:52 as zero: the description states no reset for them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:52 | `in_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 51 | `p8_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 50 | `p8_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 49 | `p7_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 48 | `p7_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 47 | `p6_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 46 | `p6_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 45 | `p5_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 44 | `p5_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 43 | `p4_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 42 | `p4_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 41 | `p3_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 40 | `p3_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 39 | `p2_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 38 | `p2_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 37 | `p1_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 36 | `p1_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 35 | `local_sideband_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 34 | `local_stuck_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 33 | `local_bad_direction` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 32 | `local_tail_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 31:28 | `chip_rev` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 27:12 | `chip_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 11:1 | `mfg_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 0 | `force1` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | 1: hardwired one. |

### Register `port_reset`

PROM register RR_PORT_RESET. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `port_warm_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 8 | `p8_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 7 | `p7_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 6 | `p6_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 5 | `p5_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 4 | `p4_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 3 | `p3_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 2 | `p2_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 1 | `p1_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |
| 0 | `local_block_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | WS: special action on write. |

### Register `protection_config`

PROM register RR_PROTECTION_CONFIG. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `dir_cmp_dis` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 12 | `force_local_lut` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 11:8 | `glob_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 7 | `p8_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 6 | `p7_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 5 | `p6_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 4 | `p5_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 3 | `p4_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 2 | `p3_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 1 | `p2_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 0 | `p1_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `global_port_def`

PROM register RR_GLOBAL_PORT_DEF. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `mglbl_nhbr_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 11 | `mglbl_nhbr_vld` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 10:8 | `mglbl_nhbr_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 7:4 | `pglbl_nhbr_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 3 | `pglbl_nhbr_vld` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 2:0 | `pglbl_hhbr_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `global_parms0`

PROM register RR_GLOBAL_PARMS0. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 56:54 | `arb_value` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 53 | `rotate_arb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 52 | `fairness_en` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 51:40 | `local_grant_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 39 | `reserved` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 38 | `dateline` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 37:28 | `max_retry` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 27:20 | `urgent_wrap` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 19:16 | `deadlock_to_val` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 15:12 | `age_urgent_val` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 11 | `vch_sel_en` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 10:9 | `local_urgent_to` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 8:5 | `tail_to_val` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 4:1 | `global_clock_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 0 | `bypass_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `global_parms1`

PROM register RR_GLOBAL_PARMS1. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:12 | `tail_to_wrap` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 11:8 | `age_rate` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 7:0 | `jtag_swstat` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `diag_parms`

PROM register RR_DIAG_PARMS. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:19 | `priority_counter_data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 18 | `force_priority_counter` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 17 | `absolute_hist_mode` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 16 | `port_reset_on_deadlock` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 15:8 | `port_disable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 7:0 | `send_data_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `debug_addr`

PROM register RR_DEBUG_ADDR. Name, offset, fields and access read from the table; role inferred from the names. The reset value leaves bits 25:10 as zero: the description states no reset for them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:10 | `debug_data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 9:0 | `debug_address` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `lb_to_l2`

PROM register RR_LB_TO_L2. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `lb_data_valid` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 31:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `l2_to_lb`

PROM register RR_L2_TO_LB. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33 | `l2_data_valid` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |
| 32 | `sw_parity` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |
| 31:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `jbus_control`

PROM register RR_JBUS_CONTROL. Name, offset, fields and access read from the table; role inferred from the names. The reset value leaves bits 23:20 as zero: the description states no reset for them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `pos_bits` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 19:16 | `rd_data_strobe` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 15:8 | `we_oe_hold` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 7:0 | `addr_setup_hold` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `scratch_reg0`

PROM register RR_SCRATCH_REG0. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `scratch_reg1`

PROM register RR_SCRATCH_REG1. Name, offset, fields and access read from the table; role inferred from the names. The description states no reset for it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `scratch_reg2`

PROM register RR_SCRATCH_REG2. Name, offset, fields and access read from the table; role inferred from the names. The description states no reset for it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `scratch_reg3`

PROM register RR_SCRATCH_REG3. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `scratch_reg4`

PROM register RR_SCRATCH_REG4. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_0`

PROM register RR_JBUS0_0. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_1`

PROM register RR_JBUS0_1. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_2`

PROM register RR_JBUS0_2. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_3`

PROM register RR_JBUS0_3. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_4`

PROM register RR_JBUS0_4. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_5`

PROM register RR_JBUS0_5. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_6`

PROM register RR_JBUS0_6. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus0_7`

PROM register RR_JBUS0_7. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_0`

PROM register RR_JBUS1_0. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_1`

PROM register RR_JBUS1_1. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_2`

PROM register RR_JBUS1_2. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_3`

PROM register RR_JBUS1_3. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_4`

PROM register RR_JBUS1_4. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_5`

PROM register RR_JBUS1_5. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_6`

PROM register RR_JBUS1_6. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `jbus1_7`

PROM register RR_JBUS1_7. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `scratch_reg0_wz`

PROM register RR_SCRATCH_REG0_WZ. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `scratch_reg1_wz`

PROM register RR_SCRATCH_REG1_WZ. Name, offset, fields and access read from the table; role inferred from the names. The description states no reset for it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `scratch_reg2_wz`

PROM register RR_SCRATCH_REG2_WZ. Name, offset, fields and access read from the table; role inferred from the names. The description states no reset for it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `scratch_reg3_sz`

PROM register RR_SCRATCH_REG3_SZ. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `scratch_reg4_sz`

PROM register RR_SCRATCH_REG4_SZ. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `vector_hw_bar`

PROM register RR_VECTOR_HW_BAR. Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `transmit` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 26 | `valid_config` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 25:24 | `sequence` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 23:18 | `leaf_state` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 17:14 | `parent` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 13:6 | `child_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 5:0 | `leaf_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `port_parms`

PROM register RR_PORT_PARMS (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `mip_reset_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 28 | `user_bar_req_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 27:24 | `out_port_deadlock_to` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 23:21 | `port_mate` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 20 | `hist_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 19:18 | `hist_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 17:16 | `damq_hist_vc_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 15:10 | `null_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 9:0 | `max_burst` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `status_error`

PROM register RR_STATUS_ERROR (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `power_not_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 37 | `port_deadlock` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 36 | `rcv_warm_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 35 | `rcv_link_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 34 | `retry_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 33 | `fifo_overflow` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 32 | `illegal_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 31:28 | `deadlock_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 27:24 | `receiver_tail_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 23:16 | `retry_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 15:8 | `cb_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 7:0 | `sn_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |

### Register `channel_test`

PROM register RR_CHANNEL_TEST (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names. The reset value leaves bits 49:49, 48:48, 47:28 as zero: the description states no reset for them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54 | `test_err_capture` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 53 | `test_clear` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |
| 52:50 | `test_flit` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 49 | `test_cb_err` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 48 | `test_valid` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 47:28 | `test_data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | R: read-only. |
| 27:20 | `test_mask` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 19:0 | `test_seed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `reset_mask`

PROM register RR_RESET_MASK (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `p8_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 6 | `p7_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 5 | `p6_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 4 | `p5_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 3 | `p4_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 2 | `p3_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 1 | `p2_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 0 | `p1_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `histogram0`

PROM register RR_HISTOGRAM0 (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket3` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 31:0 | `bucket2` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |

### Register `histogram1`

PROM register RR_HISTOGRAM1 (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket1` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 31:0 | `bucket0` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |

### Register `histogram0_rc`

PROM register RR_HISTOGRAM0_RC (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket3` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |
| 31:0 | `bucket2` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `histogram1_rc`

PROM register RR_HISTOGRAM1_RC (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket3` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |
| 31:0 | `bucket2` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWS: special action on read or write. |

### Register `error_clear`

PROM register RR_ERROR_CLEAR (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `power_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RWC: write one to clear. |
| 37 | `port_deadlock` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 36 | `rcv_warm_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 35 | `rcv_link_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 34 | `retry_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 33 | `fifo_overflow` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 32 | `illegal_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 31:28 | `deadlock_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 27:24 | `receiver_tail_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 23:16 | `retry_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 15:8 | `cb_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |
| 7:0 | `sn_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RC: clears on read. |

### Register `global_table`

PROM register RR_GLOBAL_TABLE (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names. The description states no reset for it.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `global_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 2:0 | `global_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

### Register `local_table`

PROM register RR_LOCAL_TABLE (one entry per port in the table). Name, offset, fields and access read from the table; role inferred from the names. The description states no reset for it.

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `minus_global_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 10:8 | `minus_global_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 7 | `plus_global_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 6:4 | `plus_global_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 3 | `local_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |
| 2:0 | `local_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | RW: read and write. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `GLOBAL_ENTRIES` | 0x10 | established | Linux v2.4 ia64 SN router header and the PROM's table writer | Entries in one port's global routing table. The register table names only entry 0. |
| `LOCAL_ENTRIES` | 0x80 | established | Linux v2.4 ia64 SN router header and the PROM's table writer | Entries in one port's local routing table. The register table names only entry 0. |
| `MAX_PORTS` | 0x8 | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | The table lists every per-port register for links 1 to 8. |
| `PART_NUMBER` | 0x3017 | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Register 0 bits 27:12, the value the PROM names NL3router. |
