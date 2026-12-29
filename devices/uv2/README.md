# UV2 (UV 2000 and 3000 generation) hub registers

Also known as / searched as: UV2, UV 2000, UV 3000 (UV2 generation), UV2000, HARP (the ASIC that holds two hubs), UV HUB, NUMAlink 6 hub, IP109 blade, hub part 0x8eb8 or 0x1111, `uv_mmrs.h` UV2 section.

Per-generation hub MMR map: part numbers 0x8eb8 and 0x1111. The second generation; the header at the linux-5.3 pin the platform page cites (`4d856f72c10e`) carries UV1 as well, see [uv1](../uv1/README.md). The RTC register is replicated across the cache lines of its page: the kernel comment says from hub revision 2.0, and the kernel reads UV1 at offset 0 and later hubs at a per-processor cache-line offset (linux-5.3 `uv_time.c`, established; the replication itself is not in the register header). The RTC comparator pending bit is bit 1 of event register 2 (0x70100); on UV1 the same comparator is bit 52 of event register 0 (0x70000). The kernel's timer code reads and clears the one bit on each generation (linux-5.3 `uv_time.c`, established; the bit positions are established from the header). The global 32-bit MMR window is 32 MiB at 0xfc000000, half the UV1 size (the local window is 32 MiB at 0xfa000000; [platform page](../../platforms/uv/README.md#address-spaces-the-cpu-sees)).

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Linux maps the local MMR window and both global MMR windows uncached (linux-5.3 `x2apic_uv_x.c`, `map_low_mmrs` and `map_mmr_high`; established), so the processor issues the accesses in program order without combining them (inferred from x86 uncached memory). The BAU driver sets the software-acknowledge timeout with three successive stores to `lb_bau_misc_control` and no read between them, expecting each to take effect in turn (linux-5.3 `tlb_uv.c` `enable_timeouts`; inferred).

Unknown: whether the hub completes a store before accepting the next access, and the order in which stores to different hubs or units take effect. A UV hub reference (none held) or a trace of a UV system (hardware-only) would settle it. The UV guides 007-5629-005, 007-5636-006 and 007-5832-004 give no register facts.

## Identification and registers outside the MMR header

Linux first recognises UV2 from the ACPI OEM id, which starts `SGI2`. It matches part number 0x8eb8 or 0x1111 in `node_id`, sets the software revision to the chip's revision field plus 2, and takes the pnode as `node_id >> 1` masked to n_skt bits (linux-5.3 `x2apic_uv_x.c` `uv_acpi_madt_oem_check`, `early_get_pnodeid`; established).

The MMR header does not define `apicid` at 0x2d0e00 (`UVH_APICID`, `uv_hub.h`; established). The kernel reads it through the local window before any per-hub setup, and `pnode_shift` sets how far the pnode is shifted into the extra bits of each x2APIC id on systems whose ids are not otherwise unique (linux-5.3 `x2apic_uv_x.c` `early_get_apic_socketid_shift`, `set_x2apic_extra_bits`; established). Its fields are in [the register table](registers.md#register-apicid). The values firmware puts in them are unknown; a UV 2000 BIOS image would show them.

## Timer, NMI and the system-controller slots

To arm the timer the kernel writes, through the hub's global window: `rtc1_int_config` with only the mask bit (bit 16), `int_cmpb` all ones, the RTC1 bit to `event_occurred2_alias`, then `rtc1_int_config` with vector and apic id, then `int_cmpb` with the expiry (linux-5.3 `uv_time.c` `uv_setup_intr`; established). It then reads `rtc`; if the expiry has passed and the pending bit is clear it sends itself the interrupt through `ipi_int`. So it does not count on a comparator written in the past firing. Each processor reads `rtc` at its own offset, its number within the blade times 64 bytes, modulo the 4 KiB page, so the counter must answer at every 64-byte line of the page at 0x340000 (`uv_read_rtc`; established). The counter's frequency comes from the UV BIOS frequency call; if that fails or returns under 100000 Hz, the kernel assumes 33.33 MHz (`x2apic_uv_x.c` `uv_rtc_init`; established).

The BMC sets a hub register bit before it sends an NMI (a comment in linux-5.3 `uv_hub.h`; established). Which bit depends on firmware (`uv_nmi.c` `uv_nmi_setup_mmrs`; established):

- If `extio_int0_broadcast` reads nonzero, the kernel writes bit 62 to `scratch5_alias_2` to ask for this form. The NMI flag is then `extio_int0` (bit 54) of `event_occurred0`, cleared by writing that bit to `event_occurred0_alias`.
- Otherwise the flag is bit 63 of `scratch5`, cleared by writing bit 63 to `scratch5_alias`.

From those writes, a store to `scratch5_alias` or an event alias clears the bits written as one, and a store to `scratch5_alias_2` sets them (inferred). What the aliases return when read is unknown; a hub reference or a UV trace would show it. On a UV 2000 the chassis controller's `power nmi` command raises the NMI (007-5832-004 p. 21; established as manual text).

The TSC synchronisation state that firmware leaves for the kernel is `scratch5` bits 17:16: 3 is in sync, 2 is unstable, anything else is taken as in sync (linux-5.3 `x2apic_uv_x.c` `uv_tsc_check_sync`; established).

The system-controller interface is 64 one-byte slots at local-window offsets 0x1ffffc0 to 0x1ffffff. Each processor writes the slot picked by the low six bits of its apic id once a second: bit 0 toggles as a heartbeat, bit 1 is set while the processor is busy, and 0xff is written when it goes offline (linux-5.3 `uv_hub.h`, `x2apic_uv_x.c` `uv_heartbeat`; established). There are no LEDs behind it; the system controller only monitors it (comment in `uv_hub.h`; established).

## Broadcast assist unit completion

The sender writes `lb_bau_sb_activation_control` and then reads the activation status, taking idle as done (linux-5.3 `tlb_uv.c` `uv2_3_wait_completion`; established). A model should therefore show busy, or the final result, on the first read after the write (inferred). The 4-bit timeout period in `lb_bau_misc_control` is a time base in bit 3 (0 is 10 us, 1 is 80 us) times a multiplier in bits 2:0; the kernel writes 15, 560 us (`calculate_destination_timeout`; established). Initialisation, message formats and the UV2 workarounds are on the [BAU page](../uv_bau/README.md#sequence-established-tlb_uvc).

## Values at OS handoff and reset values

The kernel reads these before writing them, so a model without the UV BIOS has to supply them (linux-5.3 `x2apic_uv_x.c` unless named; established). They are not reset values.

| Register | What the kernel does with it |
|---|---|
| `node_id` | part number, revision and NASID, as above |
| `rh_gam_addr_map_config` | `m_skt` and `n_skt`; the global address shift is 40 when `m_skt` is 40, else 39 (`get_mn`) |
| `rh_gam_mmr_overlay_config` | base and enable of the 64-bit global MMR window, which starts at `base` shifted left by 26 with 64 MiB per pnode; with the enable bit clear none is mapped (`map_mmr_high`) |
| `rh_gam_gru_overlay_config` | base and enable; the region starts at `base` shifted left by 28, with one 256 MiB window per pnode, mapped write-back (`map_gru_high`) |
| `rh_gam_mmioh_overlay_config` | one overlay: the region starts at `base` shifted left by 27, with `1 << m_io` bytes per pnode and `n_io` bounding the pnode, mapped uncached; UV2 has no redirect table (`map_mmioh_high`) |
| `rh_gam_alias_0` to `_2` `_overlay_config`, `_redirect_config` | the first enabled alias with base 0 redirects low memory: size `1 << m_alias`, target `dest_base` shifted left by 24 (`get_lowmem_redirect`) |
| `node_present_table` | one set bit per blade present; the population count becomes the number of possible blades (`boot_init_possible_blades`) |
| `scratch5`, `extio_int0_broadcast` | TSC state and NMI form, as above |

Unknown: the value of each register out of reset. No UV firmware or hub reference is held. A hub reference would settle it; a UV 2000 BIOS image would show only what firmware writes, and a read before firmware writes is hardware-only.

## Errors

`event_occurred0` has per-unit error bits: `*_hcerr` in bits 8:0, `*_aoerr0` in bits 19:9 and `*_aoerr1` in bits 30:20, for the units named in [the field table](registers.md#register-event_occurred0) (linux-5.3 `uv_mmrs.h`; established as definitions). The header does not say what the suffixes stand for or what sets each bit, and the platform code reads none of them.

The NUMAlink network is protected by CRC, and the QPI links by CRC with retry (007-5832-004 p. 47; established as manual text). The chassis controller keeps hardware error logs, read with `hel` (007-5636-006 p. 43; established as manual text).

Unknown: what the hub returns or raises on a bad MMR access, a NUMAlink error or a nonexistent node. A hub reference or UV BMC firmware (neither held), or a trace of a UV system (hardware-only), would settle it. Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set).

## Board wiring

A UV 2000 compute blade has two node boards, each with one Intel Sandy Bridge-EX socket, and a HARP board (SGI UV 2000 System User Guide 007-5832-004, pp. 41, 44 and 51, text and Figure 3-4; established as manual text). The HARP is a "dual-Hub" ASIC. Since Linux treats a UV2 hub as having one socket (`uv_apicid_to_socket`), each of its two hubs serving one processor is inferred. UV 3000 uses the same ASIC with Xeon E5-4600 v3 processors (007-6402-001 p. 41; established as manual text).

| HARP connection | Goes to |
|---|---|
| QPI | one link to each processor socket |
| 12 NUMAlink 6 channels | the chassis backplane |
| 4 NUMAlink 6 channels | the blade's external QSFP ports |
| "Local Bus 0 & 1" and "BNI Bus 0 & 1" | a Spartan 6 FPGA, which the BMC on the bottom node board drives over a parallel data and address bus and RSPI |

One bus of each pair per hub, and the local bus being what the kernel's local-bus window reaches, are inferred. The BMC has two Ethernet links to the chassis management controller. PCIe and the base I/O card hang off the processor sockets, not the hub. The NUMAlink router blades use the same ASIC with 16 ports (p. 59). The held UV2 blade names are IP109 and IP109-BASEIO, from a system controller listing (007-5636-006 p. 16).

The chassis controller's `hwcfg` overrides set the hub and links: an example UV 2000 listing shows `HUB_CORE_SPEED=375`, `NL6_RATE=12.5`, `QPI_SPEED=8.0` and `NL6_ENABLE=0x808`, without units (007-5636-006 pp. 21-22; established as manual text).

Unknown: which hub serves which socket, which HARP port each QSFP connector is, and which BMC signal reaches which event bit. A UV 2000 blade schematic (none held) would settle them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: no held source states one; would be settled by a UV hub reference or a hardware read, see [values at OS handoff](#values-at-os-handoff-and-reset-values) |
| bring-up sequence | [Identification](#identification-and-registers-outside-the-mmr-header), [identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [the UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Timer, NMI and the system-controller slots](#timer-nmi-and-the-system-controller-slots) and [interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: the hub's reaction to a bad access or link fault; would be settled by a hub reference or a UV trace, see [errors](#errors) |
| timing and ordering | Unknown: completion and cross-hub order of register stores; would be settled by a hub reference or a UV trace, see [ordering](#access-width-byte-order-and-ordering). The first status read of a broadcast is covered in [completion](#broadcast-assist-unit-completion) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Values at OS handoff](#values-at-os-handoff-and-reset-values) and the [platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [BAU hardware bugs on UV2](../uv_bau/README.md#hardware-bugs-the-driver-works-around) and the UV2 revision 1 special case in [node numbering](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at b1f0fdf0d90a on 2026-12-28: 7 gaps fixed, 4 hardware-only, 0 model approximations listed below. There is no QEMU model of the UV hub, so the read was of this page and what it links, against what an implementer would need. Hardware-only: the reset value of each register; what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node; whether the hub completes register stores in order, and what a read of an alias register returns; which hub serves which socket, which HARP port each QSFP connector is and which BMC signal reaches which event bit. The `apicid` values firmware programs need a UV 2000 BIOS image, which is not held.
