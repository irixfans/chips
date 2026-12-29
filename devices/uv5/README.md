# UV5 (UV 500 generation) hub registers

Also known as / searched as: UV5, UV 500, UV500, hub part 0xa171, software hub revision 9, the kernel's `UVY` hub class, RH10 address map, `uv_mmrs.h` UV5 section.

Per-generation hub MMR map: part number 0xa171. Uses the RH10 address-map registers (0x470000 group) with wider base fields (bits 51:25 for the MMR and GRU overlays, 51:26 for MMIOH); no BAU or GRU queue, descriptor or TLB register groups appear in the kernel header (the only GRU register is `gr0_gam_gr_config`), and the node id register loses the nodes-per-bit field and narrows its node id to 7 bits (38:32). The RTC comparator pending bit is bit 3 of event register 2 (0x70100, field `rtc_1`). The generated map holds only the 25 registers the header defines for it. They are read from the `references/code/linux` checkout at pin `c339f4010dea` (a mainline tree of October 2026 whose `uv_mmrs.h` is the v6.6 one; the linux-5.3 header has no UV5 section).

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers; established, mainline `uv_hub.h`). The header also defines one-byte accessors (`uv_read_local_mmr8` and its peers, over `readb` and `writeb`); a Library search of the mainline tree on 2026-12-24 found no caller. The only byte-wide area the header names is 64 system-controller interface slots at the top of the local bus window, local MMR offsets 0x1ffffc0 to 0x1ffffff (`SCIR_WINDOW_COUNT`, `SCIR_LOCAL_MMR_BASE`; established). The linux-5.3 header has the same 64-bit helpers, byte accessors and window, and that kernel (UV1 to UV4 only) writes a byte per CPU at slot `apicid & 0x3f`: bit 0 is a heartbeat toggled once a second, bit 1 is set while the CPU is busy, 0x03 is written when the CPU comes online and 0xff when it goes offline (established, linux-5.3 `uv_hub.h` and `x2apic_uv_x.c`). Whether a UV5 hub still decodes these slots is **unknown**; a UV5 system or hub reference would settle it. The helpers add no read-back or barrier. The kernel maps the local and global MMR windows uncached (`map_low_mmrs`, `map_mmr_high`), so the processor issues accesses in program order (**inferred** from x86 uncached memory). Whether register stores are posted, and in what order they reach the hub, is **unknown**: no held source says. Routes: a UV hub reference, or a trace of a UV system. The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

## Identification and boot

What the mainline kernel does with a UV5 hub, from `arch/x86/kernel/apic/x2apic_uv_x.c` and `uv_hub.h` at the linux pin `c339f4010dea` (**established** as the kernel's behaviour unless marked).

The firmware must supply, before the hub is touched:

- An architecture string starting `SGI5`, from the arch-type entry of the [UV system table](../../platforms/uv/README.md#firmware-interface-uv-bios) (read only when the table revision is 0x500 or more) or else from the ACPI OEM id.
- A system table of revision 0x403 or later, or the kernel drops UV support.
- The table's address-map parameters and address range entries. The parameters give the global MMR base and pnode shift. Without them the kernel falls back to a UV2 to UV4 overlay register that has no UV5 address (**inferred** to yield nonsense).

The kernel then reads `node_id` (offset 0). It needs part number 0xa171 in bits 27:12, takes the software revision as 9 plus bits 31:28 (it tests no particular UV5 revision) and reads the node id as 15 bits at 46:32, expecting bits 46:39 to be zero. It reads `rh10_gam_addr_map_config` for n_skt. On UV5 the node id is not shifted before masking: the pnode is `node_id & ((1 << n_skt) - 1)`. A processor's socket id is its apic id shifted by the CPUID package shift; the range entries map sockets to pnodes. The `apicid` register that UV2 and UV3 read is not touched, and neither is the TSC sync state in `scratch5`: the kernel takes UV5 TSCs as synchronised.

Three reads of offset 0 follow from the header: the low-memory alias overlay registers have no UV5 address, so the kernel reads offset 0 in their place and sees bit 63, the enable bit, clear (**inferred** from the zero addresses and the reserved bit 63 of `node_id`).

It reads these registers to map the windows:

| Register | Use |
|---|---|
| `rh10_gam_gru_overlay_config` | if bit 63 is set, maps (highest pnode + 1) slots of 32 MiB, write-back, from the base field shifted left 25; `n_gru` is unused |
| `rh10_gam_mmr_overlay_config` | if bit 63 is set, maps the same number of 32 MiB slots uncached from the base field shifted left 25 |
| `rh10_gam_mmioh_overlay_config0` and `1` | if bit 63 is set, reads the matching 128-entry redirect table and logs the runs of entries whose 7-bit NASID lies between the lowest and highest pnode; entry *i* stands for `1 << m_io` bytes at `(base << 26) + (i << m_io)`; it maps nothing from them |

The node-present registers are not read on UV5: the blade count comes from the range entries.

Global MMR accesses use the firmware's base and pnode shift, while the mapping above steps by 32 MiB, so a shift of 25 is what makes them agree (**inferred**). The shift and base a UV5 BIOS actually reports are **unknown**; a UV5 boot log printing `UV: mmr_base/shift` or a BIOS image would show them.

## Interrupts, NMI and timer

- An IPI is one 64-bit store to `ipi_int` of the target's hub, through the global window: send bit 63, apic id at 47:16, delivery mode at 10:8, vector at 7:0. A secondary processor is started with two such stores, delivery mode 5 (INIT) then 6 (STARTUP), with the start address shifted right 12 as the vector.
- NMI: the flag is `extio_int0`, bit 1 of `event_occurred1`; the BMC sets it (the kernel's comment). The kernel clears it by writing that bit to `event_occurred1_alias`. It reads no `extio_int0_broadcast` and writes no request bit to `scratch5`, unlike UV2 to UV4 (`uv_nmi.c`). That the alias clears the bits written as one is **inferred**.
- Clock: a processor reads `rtc` at 0xe0000 plus 64 times its number on the blade, within the 4 KiB page, so every such line must return the counter. The frequency comes from a UV BIOS call; if that fails or gives under 100 kHz the kernel assumes 33.3 MHz.
- Timer: comparator interrupts are used only with the `uvrtcevt` boot parameter. The sequence is the [UV3 one](../uv3/README.md#timer-nmi-and-the-alias-registers) with the pending bit at bit 3 of `event_occurred2` (`uv_time.c`).

## Values at OS handoff

The kernel expects firmware to have set the overlay registers and n_skt before it runs, so their values then are not reset values. Which hub events set the error bits of `event_occurred0` (`*_hcerr`, `*_aoerr0`, `*_aoerr1`) is not stated, and the platform code reads none of them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV BIOS image or hub reference (none held; the UV guides 007-5629-005 and 007-5636-006 contain no register facts, searched 2026-12-13) or a read of an unwritten register on a UV system (needs the owner's approval) |
| bring-up sequence | [Identification and boot](#identification-and-boot) |
| interrupts | [Interrupts, NMI and timer](#interrupts-nmi-and-timer) |
| DMA and descriptor formats | Unknown: the UV5 map defines no BAU message or queue registers and no GRU queue, descriptor or TLB registers; it holds the GRU address overlay (`rh10_gam_gru_overlay_config`), one GRU config register (`gr0_gam_gr_config`, subspace bit 10) and two event bits named for the BAU (`bau_data` in event register 1, `bau_dashboard_int` in event register 2), so no descriptor layout is known for this generation (UV1 to UV4 layouts are on [uv_bau](../uv_bau/README.md) and [uv_gru](../uv_gru/README.md)); would be settled by a UV5 hub reference (none held) or a UV5 kernel carrying the unit. |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header, and the UV5 map has no BAU or GRU queue, descriptor or TLB registers there; would be settled by a hub reference (none held) or a UV trace |
| timing and ordering | Unknown: whether register stores are posted and in what order they reach the hub; would be settled by a UV hub reference (none held) or a UV trace, see [ordering](#access-width-byte-order-and-ordering). Clock and timer: [interrupts, NMI and timer](#interrupts-nmi-and-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Identification and boot](#identification-and-boot) and the [platform page](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | Unknown: the kernel names no hub workaround for this generation (the only named ones are in the BAU driver for UV1 and UV2); would be settled by a hub errata sheet (none held) |
| board wiring | Unknown: blade-level wiring (hub to sockets, NUMAlink ports, base I/O) is not in any held source beyond blade names (007-5629-005 p. 8); would be settled by a UV blade schematic or hardware guide. NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at dd75a48bfca1 on 2026-12-28: 5 gaps fixed, 4 hardware-only, 0 model approximations listed below. There is no QEMU model of the UV hub, so the read was of this page against what an implementer would need.

Hardware-only:

- The reset value of each register.
- What the hub does on a bad MMR access, a NUMAlink error or a nonexistent node, and what sets each error event bit.
- Whether the hub completes register stores in order.
- Whether it still decodes the one-byte system-controller slots.

Also open, and settled by a UV5 boot log or BIOS image rather than hardware: the global MMR base and shift, and the chip revision, that real firmware and hubs report. A model may choose them as long as they agree with each other.
