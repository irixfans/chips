# UV4 (UV 400 generation, including UV4A) hub registers

Also known as / searched as: UV4, UV 400, UV400, UV4A, hub part 0x99a1, `uv_mmrs.h` UV4 section.

Per-generation hub MMR map: part number 0x99a1. Moves the BAU and RTC groups, gives the MMR32 window 16 MiB in the v5.4 header and none in v6.6, drops the UV1 to UV3 payload queue (replaced by the proc interrupt queue), fills all 64 bits of event register 0 and adds event register 1. The RTC comparator pending bit moves to bit 19 of event register 2 (0x70100; bit 1 on UV2 and UV3). See the UV4A notes in the address map page.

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local and global window helpers) and uses one-byte stores for the system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Linux maps the local and both global MMR windows uncached (linux-5.3 `x2apic_uv_x.c`, `map_low_mmrs` and `map_mmr_high`; established), so the processor issues the accesses in program order without combining them (inferred from x86 uncached memory). The 5.3 kernel maps the 16 MiB global MMR32 window but no code in it calls the MMR32 read and write helpers (established), so a model that serves the local and global 64-bit windows covers that kernel's accesses (inferred).

Each CPU writes one byte to its system-controller interface slot, number `apicid & 0x3f`, at the top of the [local bus window](../../platforms/uv/README.md#address-spaces-the-cpu-sees): bit 0 is a heartbeat toggled once a second, bit 1 is set while the CPU is busy, 0x03 is written when the CPU comes online and 0xff when it goes offline (linux-5.3 `x2apic_uv_x.c`, `uv_heartbeat`; established).

Unknown: whether the hub completes a store before accepting the next access, and the order in which stores to different hubs or units take effect. A UV hub reference (none held) or a trace of a UV system (hardware-only) would settle it.

## Identification and bring-up

Linux first recognises UV4 from the ACPI OEM id, which starts `SGI4`. It reads part number 0x99a1 from `node_id` and sets the software revision to the chip's revision field plus 6, so chip revision 1 is UV4 (7) and revision 2 is UV4A (8) (linux-5.3 `x2apic_uv_x.c` `early_get_pnodeid`; mainline commit `8dcc0e19dfbd` states that the chip's revisions start at 1; established). The pnode is `node_id >> 1` masked to the n_skt bits of `rh_gam_addr_map_config`, with a minimum partition of four sockets. Unlike UV2 and UV3, UV4 does not read the APIC id register at 0x2d0e00 (`early_get_apic_socketid_shift`; established).

The kernel then does this, in order (linux-5.3 `x2apic_uv_x.c` `uv_system_init_hub`; established):

1. Reads the TSC state firmware left in `scratch5` bits 11:10: 3 is in sync, 2 unstable; 5.3 takes anything else as in sync, and Linux 7.2-rc7 (`db2ddb871435`) leaves 0 as unknown and treats other values as unstable.
2. Maps the local and MMR32 windows, then finds the UV BIOS table. It needs table version 0x403 or later and otherwise gives up on UV support. From it come the MMR and GRU bases and shifts and the physical address range table.
3. Reads n_skt, then for alias 0 to 2 the overlay and redirect pairs. An enabled alias whose base field is 0 makes physical addresses below `1 << m_alias` take `dest_base << 24` ORed in when turned into global addresses.
4. Asks the UV BIOS for the partition information and the real-time clock frequency. If the call fails or returns under 100000 Hz it assumes 1e12 / 30000, about 33.3 MHz.
5. Reads the GRU overlay (it may be disabled), the MMR overlay (mapped if enabled) and the two MMIOH overlays. Each enabled MMIOH overlay has 128 redirect entries; an entry is in use when its NASID lies between twice the lowest and twice the highest pnode, and unused entries hold other values. Entry *i* covers `1 << m_io` bytes at `(base << 26) + (i << m_io)` (Linux 7.2-rc7 `calc_mmioh_map`; the driver's arithmetic).
6. Sets up the NMI method (below) and starts the heartbeat. The kernel does not read `node_present_table` on UV4, because the range table gives the blades.

Unknown: what the UV BIOS programs into the hub before the kernel runs, and in what order. A UV4 BIOS image (none held) would settle it.

## Interrupts: secondary CPUs, timer and NMI

A secondary CPU is started by two writes to `ipi_int` in the target hub's global window, each with the send bit (63) and the APIC id in bits 47:16: delivery mode 5 (INIT), then 6 (start-up), both with the start address shifted right by 12 as the vector (linux-5.3 `x2apic_uv_x.c` `uv_wakeup_secondary`; established). Ordinary IPIs use mode 0, and an NMI uses mode 4 (`uv_hub.h` `uv_hub_send_ipi`).

To arm the timer the kernel writes, through the hub's global window: `rtc1_int_config` with only the mask bit, `int_cmpb` all ones, the RTC comparator bit (19) to `event_occurred2_alias`, then `rtc1_int_config` with vector and APIC id, then `int_cmpb` with the expiry (linux-5.3 `uv_time.c` `uv_setup_intr`; established). It then reads `rtc`; if the expiry has passed and the pending bit is clear it sends the interrupt itself by IPI, so it does not rely on a comparator written in the past firing. Each CPU reads `rtc` at 64 bytes times its number on the blade, modulo the page size (`uv_read_rtc`; established).

The BMC sets a hub register bit before it sends an NMI (a comment in linux-5.3 `uv_hub.h`; established). Which bit depends on firmware (`uv_nmi.c` `uv_nmi_setup_mmrs`; established):

- If `extio_int0_broadcast` reads nonzero, the kernel writes bit 62 to `scratch5_alias_2` to ask for this form. The flag is then `extio_int0`, bit 60 of `event_occurred0`, cleared by writing that bit to `event_occurred0_alias`.
- Otherwise the flag is bit 63 of `scratch5`, cleared by writing bit 63 to `scratch5_alias`.

From these writes, a store to `scratch5_alias` or an event alias clears the bits written as one, and a store to `scratch5_alias_2` sets them (inferred). What the aliases return when read is unknown.

## Broadcast assist unit completion

The sender writes `lb_bau_sb_activation_control` and at once reads the status registers, taking idle as done (linux-5.3 `tlb_uv.c` `uv4_wait_completion`; established). A model should therefore show busy, or the final result, on the first read after the write (inferred). UV4 runs no software timeouts, and its destination queue tail is kept by the hub; see [the BAU sequence](../uv_bau/README.md#sequence-established-tlb_uvc).

## Values at OS handoff and reset values

The kernel expects firmware to have set these before it runs. They are not reset values.

- `node_id` holds the part number, a chip revision of 1 or 2 and the node id (compute nodes have an even NASID).
- n_skt in `rh_gam_addr_map_config`, the MMR overlay base and enable bit, and the MMIOH overlays and redirect tables. The GRU overlay may be left disabled, and the alias overlays may be off.
- The `scratch5` TSC state and `extio_int0_broadcast`.

Unknown: the value of each register out of reset. No UV firmware or hub reference is held. A hub reference would settle it; a BIOS image would show only what firmware writes, and a read on a UV system before firmware writes is hardware-only.

## Errors

The first event word, `event_occurred0`, has per-unit error bits, named for the units as the header abbreviates them: `*_hcerr` in bits 8:0, `*_aoerr0` in bits 22:9 and `*_aoerr1` in bits 36:23 ([field table](registers.md#register-event_occurred0); established as definitions). What the suffixes stand for and what sets each bit the header does not say, and the 5.3 platform, GRU and XP code reads none of them.

Unknown: what the hub returns or raises on a bad MMR access, a NUMAlink error or a nonexistent node. A hub reference (none held) or a trace of a UV system (hardware-only) would settle it.

## Revisions and errata

UV4A is chip revision 2 of the same part. SGI made it because the Intel Cascade Lake and Ice Lake processors needed changes in the hub (mainline commit `62807106c321`; established as the commit's statement), among them a global address range widened from 46 to 52 bits (`ecce47e0bde6`). The register differences are in [the UV4A notes](../../platforms/uv/mmr-address-map.md#uv4a). The kernel names no hub bug to work around on either revision; its BAU code skips software timeouts (unsupported on UV4) and the queue tail write (the hub keeps the tail), neither described as a bug, and the [workarounds it lists](../uv_bau/README.md#hardware-bugs-the-driver-works-around) are for UV1 and UV2.

## Board wiring

The kernel counts one hub per socket on UV4: it takes the number of blades as the range of socket ids in the firmware range table (Linux 7.2-rc7 `uv_system_init_hub`; inferred). It reads which port of which hub each NUMAlink port connects to from a UV BIOS port enumeration (7.2-rc7 `Documentation/ABI/testing/sysfs-firmware-sgi_uv`; established). NMI and system-controller signals reach the hub as event bits, described under [interrupts](#interrupts-secondary-cpus-timer-and-nmi).

Unknown: the blade-level wiring (sockets to hub links, NUMAlink ports, base I/O, the BMC's path to the hub). No UV4 hardware guide or schematic is held; either would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: no held source states one; would be settled by a UV hub reference or a hardware read, see [values at OS handoff](#values-at-os-handoff-and-reset-values) |
| bring-up sequence | [Identification and bring-up](#identification-and-bring-up), [hub generations](../../platforms/uv/README.md#hub-generations) and [the UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Secondary CPUs, timer and NMI](#interrupts-secondary-cpus-timer-and-nmi) and [the platform table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and the proc interrupt queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) (the GRU driver does not run on UV4, see [what it supports](../uv_gru/README.md#what-the-driver-supports)) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: the hub's reaction to a bad access or link fault; would be settled by a hub reference or a UV trace, see [errors](#errors). Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | Unknown: completion and cross-hub order of register stores; would be settled by a hub reference or a UV trace, see [ordering](#access-width-byte-order-and-ordering). The first broadcast status read is covered in [completion](#broadcast-assist-unit-completion) |
| revision differences | [Revisions and errata](#revisions-and-errata), [this generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Identification and bring-up](#identification-and-bring-up) and the [platform page: address spaces and node numbering](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [Revisions and errata](#revisions-and-errata) |
| board wiring | Unknown: blade-level wiring; would be settled by a UV4 hardware guide or schematic, see [board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d1d4732afc6c on 2026-12-28: 9 gaps fixed, 4 hardware-only, 0 model approximations listed below. There is no QEMU model of the UV hub, so the read was of this page against what an implementer would need. Hardware-only: the reset value of each register; what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node; whether the hub completes register stores in order; the blade-level wiring.
