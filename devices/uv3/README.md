# UV3 (UV 300 generation) hub registers

Also known as / searched as: UV3, UV 300, UV300, hub part 0x9578 or 0x4321, `uv_mmrs.h` UV3 section, HARP (the chassis ASIC that holds the hubs), UV 30EX.

Per-generation hub MMR map: part numbers 0x9578 and 0x4321. Adds the router select bit in the node id register, the MMIOH overlay pair (0 and 1) and a GRU GAM configuration register (`gr0_gam_gr_config`). The BAU misc control register gains the prefetch hint bit (bit 37; the v5.3 `uv_mmrs.h` defines it for UV3 and not UV2, established). The kernel uses the m_skt field of `gr0_gam_gr_config` as the left shift that places the node number in a global physical address (linux-5.3 `x2apic_uv_x.c`, established). The RTC comparator pending bit is bit 1 of event register 2 (0x70100), as on UV2 (v5.3 `uv_time.c`, `UVXH_EVENT_OCCURRED2_RTC_1_MASK`, established). The v5.3 `uv_mmrs.h` gives the second MMIOH overlay register (`rh_gam_mmioh_overlay_config1`) the first one's address, 0x1603000, which looks like a copy error (inferred): the v6.6 `uv_mmrs.h` gives 0x1604000 (established), which this map uses (it sits 0x1000 above the first, as the two MMIOH redirect tables do and as UV4 does). A hub reference would settle whether the 5.3 value was ever correct.

The map is generated mechanically from SGI's Linux platform header by [tools/uv-import](../../tools/uv-import/parse.py):
offsets and field positions come from the header's address macros and field masks and are **established** as
definitions; the access letter (read-only or read-write) is the header's comment on each field, where it gives one.
Role text on a register is a paraphrase of how the kernel uses it and is **inferred**; most registers carry none. Reset
values are **unknown** (the header states none). Registers appear only where the kernel header defines them for this
generation; the rest of the hub is unknown. Register offsets by generation are side by side in
[the MMR address map](../../platforms/uv/mmr-address-map.md); window bases, node numbering and interrupt delivery are
on the [platform page](../../platforms/uv/README.md). The BAU and GRU contracts are in [uv_bau](../uv_bau/README.md)
and [uv_gru](../uv_gru/README.md).

Reference: [registers.toml](registers.toml), [registers.md](registers.md).

## Access width, byte order and ordering

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Linux maps the local MMR window and both global MMR windows (32-bit and 64-bit) uncached (linux-5.3 `x2apic_uv_x.c`, `map_low_mmrs` and `map_mmr_high`; established), so the processor issues the accesses in program order without combining them (inferred from x86 uncached memory). The BAU driver sets the software-acknowledge timeout with three successive stores to the misc control register and no read between them, expecting each to take effect in turn (linux-5.3 `tlb_uv.c`, `enable_timeouts`; inferred).

Unknown: whether the hub completes a store before accepting the next access, and the order in which stores to different hubs or units take effect. A UV hub reference (none held) or a trace of a UV system (hardware-only) would settle it. The UV guides 007-5629-005, 007-5636-006, 007-6351-001 and 007-6361-003 give no register facts.

## Identification and registers outside the generated header

Linux first recognises UV3 from the ACPI OEM id, which starts `SGI3`. It then matches part number 0x9578 or 0x4321 in `node_id` and sets the software revision to 5 plus the chip's revision field, and takes the pnode as `node_id >> 1` masked to n_skt bits (linux-5.3 `x2apic_uv_x.c` `uv_acpi_madt_oem_check`, `early_get_pnodeid`; established).

The kernel also reads one register that the MMR header does not define: `apicid` at 0x2d0e00 (`UVH_APICID`, `uv_hub.h`; established). On UV2 and UV3 it is read through the local window before any per-hub setup, and `pnode_shift` sets how far the pnode is shifted into the extra bits of each x2APIC id (linux-5.3 `x2apic_uv_x.c` `early_get_apic_socketid_shift`, `set_x2apic_extra_bits`; established). Its fields are in [the register table](registers.md#register-apicid). The values firmware puts in them are unknown; a UV 300 BIOS image would show them.

## Timer, NMI and the alias registers

To arm the timer the kernel writes, through the hub's global window: `rtc1_int_config` with only the mask bit, `int_cmpb` all ones, the RTC bit to `event_occurred2_alias`, then `rtc1_int_config` with vector and apic id, then `int_cmpb` with the expiry (linux-5.3 `uv_time.c` `uv_setup_intr`; established). It then reads `rtc`; if the expiry has passed and the pending bit is clear it sends itself the interrupt by IPI. So it does not count on a comparator written in the past firing.

The BMC sets a hub register bit before it sends an NMI (the statement of a comment in linux-5.3 `uv_hub.h`; established). Which bit depends on firmware (`uv_nmi.c` `uv_nmi_setup_mmrs`; established):

- If `extio_int0_broadcast` reads nonzero, the kernel writes bit 62 to `scratch5_alias_2` to ask for this form. The NMI flag is then `extio_int0` (bit 54) of `event_occurred0`, cleared by writing that bit to `event_occurred0_alias`.
- Otherwise the flag is bit 63 of `scratch5`, cleared by writing bit 63 to `scratch5_alias`.

From those writes, a store to `scratch5_alias` or an event alias clears the bits written as one, and a store to `scratch5_alias_2` sets them (inferred). What the aliases return when read is unknown.

The TSC synchronisation state that firmware leaves for the kernel is `scratch5` bits 11:10 on UV3: 3 is in sync, 2 is unstable, anything else is taken as in sync (linux-5.3 `x2apic_uv_x.c` `uv_tsc_check_sync`; established). UV2 uses bits 17:16 instead.

## Windows the hub maps

- **GRU.** `rh_gam_gru_overlay_config` bit 62 selects a distributed mode that only UV3 has. In that mode the kernel keeps base bits 42:28, clears those above m_skt, and finds each node's GRU at `(pnode << m_skt) | base`; otherwise the windows are consecutive from the base field (linux-5.3 `x2apic_uv_x.c` `map_gru_distributed`, `map_gru_high`; established).
- **MMIOH.** Each of the two overlays has a 128-entry redirect table. The region starts at the overlay's base field shifted left by 26, and entry *i* covers `1 << m_io` bytes from `i << m_io` into it, routed to the NASID in the entry. Unused entries hold NASIDs outside the system's range, which the kernel ignores (the linux pin `c339f4010dea`, `x2apic_uv_x.c` `calc_mmioh_map`; established as the driver's arithmetic). The 5.3 copy of this code shifts the base differently and is not used here.

## Broadcast assist unit completion

The sender writes `lb_bau_sb_activation_control` and at once reads the status register, taking idle as done (linux-5.3 `tlb_uv.c` `uv2_3_wait_completion`). A model should therefore show busy, or the final result, on the first read after the write (inferred). On UV2 and UV3 the 4-bit timeout period in `lb_bau_misc_control` is a time base in bit 3 (0 is 10 us, 1 is 80 us) times a multiplier in bits 2:0; the kernel writes 15, 560 us (`tlb_uv.c` `calculate_destination_timeout`; established).

## Values at OS handoff and reset values

The kernel expects firmware to have set these before it runs. They are not reset values.

- The MMR overlay register has its base and enable bit set; with the bit clear the kernel maps no 64-bit MMR window. The GRU overlay may be left disabled (linux-5.3 `x2apic_uv_x.c`, `map_mmr_high` and `map_gru_high`; established).
- The register at 0x1600000 (`rh_gam_addr_map_config`, `UVH_RH_GAM_CONFIG_MMR` in the kernel) holds m_skt and n_skt, and `gr0_gam_gr_config` holds the global address shift (linux-5.3 `x2apic_uv_x.c`, `get_mn`; established).
- `node_present_table` (16 words) has a bit set per present blade; the kernel counts the bits (linux-5.3 `x2apic_uv_x.c`, `boot_init_possible_blades`; inferred).

Unknown: the value of each register out of reset. No UV firmware or hub reference is held. A hub reference would settle it; a UV 300 BIOS image (`bios.fd` on the rack controller, 007-6361-003 p. 23) would show only what firmware writes, and a read on a UV system before firmware writes is hardware-only.

## Errors

The first event word, `event_occurred0`, has per-unit error bits: `*_hcerr` in bits 8:0, `*_aoerr0` in bits 19:9 and `*_aoerr1` in bits 30:20, for the units named in [the field table](registers.md#register-event_occurred0) (linux-5.3 `uv_mmrs.h`; established as definitions). What the two suffixes stand for, and what sets each bit, the header does not say, and the platform code reads none of them.

The NUMAlink network is protected by CRC (SGI UV 300 System User Guide 007-6351-001, p. 39; established as manual text). The rack controller keeps a hardware event log of correctable and uncorrectable memory errors and machine checks, read with `uv3dmp` (RMC Software User Guide 007-6361-003, p. 24; established as manual text).

Unknown: what the hub returns or raises on a bad MMR access, a NUMAlink error or a nonexistent node. A hub reference or UV BMC firmware (neither held), or a trace of a UV system (hardware-only), would settle it.

## Board wiring

The UV 300 chassis motherboard (007-6351-001, pp. 34-35, text and Figure 3-3; established as manual text) holds four processors and two HARP ASICs. Each HARP holds two hubs, and each processor connects to one hub by a single 8.0 GT/s QPI channel. That the kernel's UV3 hub (product string "UV300") is one of these is inferred.

| Link | Wiring |
|---|---|
| HARP 0 | QPI to processors 0 and 1; 14 external NUMAlink 7 ports |
| HARP 1 | QPI to processors 2 and 3; 14 external NUMAlink 7 ports |
| HARP 0 to HARP 1 | two NUMAlink 7 links on the board |
| Processor to processor | QPI ring 0-1-2-3-0 |
| Base I/O (Intel Patsburg) | DMI to processor 0 |
| PCIe | each processor drives one x16 and two x8 slots |

Each motherboard has a BMC, which reaches the rack management controller over a dedicated gigabit Ethernet network and can reset the motherboard with an NMI (007-6351-001, pp. 26-27; established as manual text). How the NMI reaches the hub in register terms is under [timer, NMI and the alias registers](#timer-nmi-and-the-alias-registers). The 28 external NUMAlink connectors are on the lower front of the chassis (p. 42), and the rack controller's `NL_ENABLE` override takes a bitmask of NUMAlink ports per motherboard (007-6361-003, pp. 22-23; established as manual text). The current kernel learns which hub and port each port connects to from a UV BIOS port enumeration (linux pin `c339f4010dea`, `uv_sysfs.c`; established); that a UV 300 BIOS answers it is inferred.

A system image needs at least one base I/O board for every 32 processors, as of the manual's publication (p. 32). The single-chassis UV 30EX has its NUMAlink channels disabled (p. 34).

Unknown: the electrical path by which the BMC reaches the HARP, and which HARP port and `NL_ENABLE` bit each external connector is. A UV 300 board schematic or service document (none held) would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: no held source states one; would be settled by a UV hub reference or a hardware read, see [values at OS handoff](#values-at-os-handoff-and-reset-values) |
| bring-up sequence | [Identification](#identification-and-registers-outside-the-generated-header), [identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [the UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Timer, NMI and the alias registers](#timer-nmi-and-the-alias-registers) and [interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) (the BAU driver also runs on UV3; the GRU driver does not, see [what the GRU driver supports](../uv_gru/README.md#what-the-driver-supports)) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: the hub's reaction to a bad access or link fault; would be settled by a hub reference or a UV trace, see [errors](#errors). Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | Unknown: completion and cross-hub order of register stores; would be settled by a hub reference or a UV trace, see [ordering](#access-width-byte-order-and-ordering). The first status read of a broadcast is covered in [completion](#broadcast-assist-unit-completion). The real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Windows the hub maps](#windows-the-hub-maps) and the [platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [BAU misc-control bits the driver sets or clears on UV3](../uv_bau/README.md#hardware-bugs-the-driver-works-around) (no bug is named for UV3) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 6082b08535d7 on 2026-12-28: 6 gaps fixed, 4 hardware-only, 0 model approximations listed below. There is no QEMU model of the UV hub, so the read was of this page against what an implementer would need. Hardware-only: the reset value of each register; what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node; whether the hub completes register stores in order; the electrical path from the BMC to the HARP and which HARP port each external NUMAlink connector is.
