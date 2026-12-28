# TIOCE

Also known as / searched as: TIOCE, TIO CE, TIO PCI Express bridge, CE bridge, `tioce.h`, `tioce_provider.c`, part 0xce00, "CE Host Bridge" 0x10a9:0x4001, "CE Virtual PPB" 0x10a9:0x4002, Altix PCIe, `tioce_attach`, PCIe expansion blade (`P2Eblade`, `P4XEblade`), I2E, I4E.

Mode: **no-spec**. The TIOCE is a dual-port **PCI Express bridge** of the TIO generation: widget part number `0xce00`, source id 1, revision A = 1.
No specification is held. What the register header calls the CE ("CE Programmer's Reference Overview" is its source document) and the provider code
show the following. The facts come from SGI's Linux Altix platform code (linux-5.3 pin 4d856f72c10e) and from the SHub 2 PROM (`shub2snprom.bin`, snprom 10.54,
SAL 1.54; the addresses below are in that image). **Established** means what that software does, never a measurement. Registers: [registers.md](registers.md) (324 register entries, 314 of them with field layouts, and 32 named constants).

## What the code says it is

- **A PCIe root: two ports, each with a virtual PCI-to-PCI bridge (established).** The header defines a "CE Host Bridge" (vendor `0x10a9`, device `0x4001`) and a "CE Virtual
  PPB" (`0x10a9`, `0x4002`) and an array of two for every per-port resource (`TIOCE_NUM_PORTS`). The provider finds which port a device is on by reading
  the secondary bus number of the port-2 logical bridge at device 2 and comparing bus numbers. Each port has its own "LSI" link block (link
  layer, PHY receive and transmit, LTSSM, gearbox), its own downstream and upstream credit logic ("DTL" and "UTL"), and four INTx pins (A to D).
- **Blocks (established, register names).** `adm` administration (credits, interrupt status, mask, destination and force, error summary, timeouts, debug
  select), `lsi` link blocks at two bases, `crm` and `cxm` coretalk request and transmit modules, `dtl` and `utl`, `ure` the upstream request engine (credit,
  page map, direct maps, address translation entries, response and buffer flush registers), `dre` the downstream request engine, and several large
  diagnostic buffer windows (maintenance views of the upstream and downstream data and header buffers, `0xc000` and up).
- **It sits on a TIO widget (established).** The FPGA-port driver reads widget 3's identification word and treats part `0xce00` as a TIOCE to be left alone
  ([TIOCX](../tiocx/README.md)). The provider shares the PCI bridge error interrupt, vector `0x33`, with the PIC and TIOCP.

## DMA modes (established, provider)

Five flavours; the first two need no translation entry. Bus addresses are PCI Express addresses.

| mode | bus address window | mechanism |
|---|---|---|
| D64 | bit 63 set | bits 53:0 the coretalk address, bit 62 barrier, bit 61 message-signalled interrupt |
| D32 | `0x80000000` to `0xffffffff` | per-port direct map register holds the upper bits of the coretalk address with the low 30 bits cleared; low 30 bits from the bus address; bus bit 30 is the barrier bit, so the 2 GiB window shows one 1 GiB coretalk range per port twice, without and with barrier (established, provider `tioce_dma_d32` and `tioce_dma_barrier`; Library copy, linux-mips c9bace5); a second user needs the same upper part |
| M32 | `0x0` to `0x7fffffff` | 32/40-bit translation entries 64 up (the first 64 are reserved for super pages), 256 KiB pages; interrupt-capable |
| M40 | `0x4000000000` to `0x7fffffffff` | 4096 entries of 64 MiB; not interrupt-capable |
| M40S | `0x8000000000` to `0xffffffffff` | 32 entries per port of 16 GiB (super pages); not interrupt-capable |

The M32 pool is smaller than its window by the register layout, not by a provider choice: the header declares the shared 32/40-bit translation table (`ure_ate3240`) as 2048 entries, the provider reserves the first 64 for super pages, and 256 KiB is the largest page size the page-map field offers, so the entries translate at most 1984 pages (entries 64 to 2047), bus addresses `0x1000000` to `0x1fffffff`. The rest of the 2 GiB M32 window (8192 pages of 256 KiB would cover it) has no entry; apart from the barrier form of an entry's address (bit 30 set, used for consistent mappings) the provider never hands out those addresses, and what the bridge does with a DMA to any other of them is **unknown** (a CE specification or a DMA to such an address on a real TIOCE would settle it). Established from the provider's shared allocator (Library copy of `tioce_provider.c`, linux-mips c9bace5, not the pinned 4d856f72c10e): M32 starts at entry 64, and an entry maps `TIOCE_M32_MIN` plus its index times the 256 KiB page size.

Entry format (both entry tables): bit 63 valid, bit 62 message-signalled interrupt, address in the high bits, page-aligned. The entries have parity bits, but the
software writes them as zero and the PROM leaves manual parity (`ure_page_map` bit 2) alone, so the bridge is expected to generate parity itself (inferred). The page size of the 32/40-bit pool is a field of the
upstream page map register; the provider sets 256 KiB, the largest it uses. The provider gives M40S bus address `0x8000000000` plus the global entry number times 16 GiB, and port 2 owns entries 32 to 63. Entry 32 therefore maps to `0x100_0000_0000`, past the window's top (`0xff_ffff_ffff`) (established, arithmetic over the provider's constants). For maps without the barrier attribute, the provider tries the M40 and M40S modes for a device whose DMA mask is at least 40 bits (a full 64-bit mask takes D64 first) and does not compare a newly allocated address with the mask (`tioce_do_dma_map`), so for a device with exactly 40 bits a port-2 super page needs a 41st bit that the device cannot drive (inferred: it would emit a low address instead). The SHub 2 PROM offers no second reading: its TIOCE attach writes zeroes to both entry tables (`shub2snprom.bin` 10.54, around `0xff5896e0` and `0xff589750`), and no super-page mapping by the PROM was found. Either the hardware accepts bus addresses above the window, or port 2's entries map differently, or the allocation is wrong for port 2. Unknown: which of these holds; a CE register specification, or a PCIe device with a DMA mask over 40 bits behind port 2 doing a super-page DMA, would settle it ([question](../../questions/altix-io-sn2-cross-check.md#tioce-m40s-window)).

## Register access workaround (established, provider; revision A only)

Erratum PV944642: on revision A, the kernel brackets every access to a register below `0x45000` with dummy reads. Before the access it reads one register chosen by the offset
(offset `0x0` or `0x80`: register `0xc0`; `0x148` or `0x200`: `0x28`; anything else: `0x158`). After it, when the offset is `0x100` it reads `0x38`, and for every offset
below the limit it reads `0xb050`. The header says "reads instead of writes" is acceptable per the hardware group. Software that follows the workaround must find those registers readable.

## Link setting erratum PV941854 (established, PROM; revision A only)

When the PROM creates the virtual bridges (`0xff587aa0`), and only if the identification word's revision is 1, it checks each port's link status register
(`lsi_lk_stat`, `0x2028` for port 1, `0x3028` for port 2). If the negotiated width field (bits 9:4, a lane count) is not 16, it rewrites the port's first gearbox register
(`0x2800` or `0x3800`) in two writes: first with `rxl0s_adj` (bits 14:12) cleared, then, after reading it back, with bit 12 set, so the field holds 1.
The message it prints names the workaround PV 941854. What goes wrong without it is not stated (the field name suggests L0s receiver adjustment, inferred).

## Bring-up by the SHub 2 PROM (established)

The PROM's attach (`0xff588620`, reached by the widget scan on the [TIO page](../tio/prom-access.md#tioce-discovery-established)) does this, in order. It uses the
revision A dummy reads throughout.

1. Reads the identification word and keeps the revision, and asks the system controller for the I/O board type.
2. Writes zero to all 512 words of each of the nine maintenance buffers: upstream data 1 and 2 (`0xc000` to `0xe000`, `0x12000` to `0x14000`, data and parity) and
   downstream data (`0x18000` to `0x1a000`).
3. Sets up the slots by board type ([slots and boards](#slots-and-boards)): physical slot numbers in `ure_pcie_control2` (`0xb1a8`), bit 0 (slot implemented) set in
   `ure_pcie_control1` (`0xb1a0`), and bit 6 (hot-plug capable) of `0xb1a8` cleared.
4. `dre_config1` (`0x40088`): ORs the SHub 2 address-mode value `V` (read from `0x2_2011_0000`) into bits 6:4 (`addr_mode`), clears bit 0 (relaxed ordering),
   sets bit 1 (dynamic relaxed ordering) and bit 3 (suppress I/O completion errors).
5. `ure_control` (`0xb030`): clears bit 0 (read merge), bits 4 and 5 (write merge) and bit 36 (translation-entry parity disable).
6. `ure_page_map` (`0xb070`): sets bits 0 and 1, enabling both translation tables. The page-size field is left for the kernel.
7. Writes zero to all 4096 M40 entries (`0x30000`) and all 2048 32/40-bit entries (`0x38000`).
8. In `0xb1a0` sets bit 12 (slot clock) and the two port numbers, 1 in bits 23:16 and 2 in bits 31:24. In `0xb1a8` clears bits 5:0 (buttons, indicators,
   power controller, hot-plug surprise) and sets the slot power limit, bits 14:7, to 75 with scale 0 (75 W by the PCI Express encoding).
9. Writes zero to the barrier flush register `0x80`.
10. Writes the pipe registers (`0xff5870c0`), in this order: both mask registers (`0xb090`, `0xb0a0`) `0x07fef77fef77fef7`, then both select registers
    (`0xb088`, `0xb098`) `0x0000080010800000`.
11. Maps the memory window at crosstalk `0x2_0000_0000`, creates the host bridge object, then the virtual bridges with the link erratum above.

The attach writes no link reset or link training register (`lsi_rst`, `lsi_ltssm_ctrl`), so the links are expected to train without software (inferred).

The PROM's error-interrupt set-up (around `0xff5ad996` to `0xff5addc0`) then writes `0x33 << 56` ORed with the target's crosstalk address to destination entries 0 to 5
and 14, clears mask bits 3:0 (bridge error, both link errors, PCIe error), writes zero to the error mask `0x110`, clears pending interrupt status, error summary and
error overflow by copying each into its alias (`0x58` to `0x60`, `0x100` to `0x108`, `0x120` to `0x128`) and writes zero to the first-error register `0x118`.

## Configuration access (established, PROM)

The PROM reaches PCI Express configuration space through the enhanced window: crosstalk offset `0x1000_0000 | bus << 20 | device << 15 | function << 12`
on the bridge's widget, plus the register offset (`0xff5a08c0`). The host bridge `10a9:4001` is bus 0 device 0, and the virtual bridge of port `n` is bus 0
device `n` (inferred from the arguments of the object constructor at `0xff560ec0`). Loads are 1, 2 or 4 bytes at the register's own offset.

Around a read (`0xff5a0d70`) the PROM masks `mmr_addr_error` (bit 33 of `0x110`) if it was unmasked and sets `sup_config_comp_error` (bit 2 of `dre_config1`).
After the load it reads `dre_config_req_status` (`0x40098`). While bits 2:0, the last completion status, read 2 (Configuration Request Retry in PCI Express)
with the error bit 3 clear, it waits and loads again, a bounded number of times. If bit 3 is set or the retries run out the caller gets all ones. It restores
`sup_config_comp_error` and writes zero to `0x40098`. So the all-ones answer for a failed read is made by the firmware; what the load itself returns is unknown
(a configuration read of an empty slot on a real TIOCE would show it).

Two more things the PROM does in this path. After a configuration write it compares the max read request field (device control bits 14:12) with the value it
saved and writes the saved value back if it changed. For a virtual bridge, it can answer a read of bridge control (offset `0x3e`) from its own copy, under a
software flag.

## Byte order (inferred)

No byte swapping anywhere. Neither the header, the provider nor the SGI register table names a swap control in a `CE_` register, no DMA bus address form
has a swap bit, and the PROM loads configuration registers at their natural offsets with no byte reversal. Itanium Linux and PCI Express are both
little-endian, so a model passes bytes through unchanged.

## Slots and boards

The PROM's attach accepts three I/O board types and prints "Unknown ioboard" for any other (established):

| board type | PROM and Linux names | ports set up |
|---|---|---|
| `0x0400` | `P2Eblade`, `PCIE2SLOT` | 2 |
| `0x0600` | `P4XEblade`, `PCIXPCIE4SLOT` | 2 (the blade's PCI-X pair is behind a TIOCP) |
| `0x007b` | `OPbrick` | 1 |

Each port is one slot: it gets its own physical slot number from a running counter (port 1 in bits 31:19 of `0xb1a8`, port 2 in bits 44:32), and port `n` is
PCI Express port number `n` and virtual bridge device `n` (established). Matching `0x0400` and `0x0600` to the I2E and I4E blades of the Altix 4700 guides, which have
two PCIe slots each, is inferred from the names ([blade names](../../platforms/sn2/altix-450.md#io-blade-names-established-as-a-table-meaning-inferred)).
Which physical connector of a blade is port 1 is unknown; a blade's silk screen, or the slot number Linux reports for a card in a known connector, would settle it.

## Interrupts (established)

Fifteen destination registers `adm_int_dest` indexed by source bit. Sources: bit 0 CE error, 1 and 2 link IP errors, 3 PCIe error, 4 and 5 hot-plug per port, 6 to 9 port 1
INTA to INTD, 10 to 13 port 2 INTA to INTD, 14 to 17 message slots, 22 and 23 power-management events. To retarget a line interrupt the provider sets the mask bit, writes
the destination (vector in bits 63:56, destination coretalk address below), clears the mask bit, then forces the interrupt through `adm_force_int` (bits 0 to 7 are INTA to INTD of each port, 8 forces
always). Revision A hardware cannot do that (erratum PV945826): the provider reads the interrupt status and, if the source is set, writes the interrupt data (`1 << 8` plus the kernel vector)
straight to the destination address with an ordinary store.

## Field layouts (established unless noted)

Bit layouts the header defines are fields of their registers, each graded. Registers with fields: interrupt status and mask (one bit per source, listed above), error summary and mask (62 sources, bits 0 to 61), force interrupt, upstream engine control (write-merge enables and timer, parity and malform disables), page map (enables and a 3-bit page-size code, 0 = 4 KiB through 4 = 256 KiB), the two pipe select and mask registers (three 19-bit selectors at bits 0, 20 and 40, each a traffic class, bus, device and function match; the bit ranges are the header's, only the field roles are inferred), the two PCIe control registers (names follow the slot-capability abbreviations of the public PCIe specification, **inferred**), downstream engine configuration and request status, and the first gearbox configuration register. The status alias, error alias, second pipe registers' sub-selectors and the barrier-flush selectors (4-bit spacing only) are **inferred**. Interrupt destination: the vector at bit 56 and up is inferred. The address part is at most bits 55:0, and in every word the provider builds it holds a coretalk address of at most 54 bits (the NASID field ends at bit 53), so bits 55:54 are zero there (inferred; the hardware's width is unknown). A set error-mask bit most likely **masks** its source (inferred; `registers.md` grades the polarity unknown, so this is a reading only): the SHub 2 firmware's guarded configuration access sets bit 14 (`pcie_compl_timeout`) of the error mask (`0x110`) before a probing access and clears it afterwards unless it was already set, which only makes sense if a set bit suppresses the report (decompiler reading of `tioce_pio_safe` in snprom 10.54, function `0xff5b0420`; the interrupt mask uses the same set-to-block convention). The header gives bit layouts for no other register. The expansion of the `elal` and `elal1` names of the PCIe control registers (probably link exit latencies) is a guess from the names, and the unit of the 11-bit timer in `ure_control` bits 22:12 is unknown.

The remaining header defines are constants: identifiers, the address windows and the enhanced-configuration bus, device and function masks (bits 27:20, 19:15 and 14:12). The header gives the PIO memory window length (`CE_PIO_MEM_SPACE_LEN`) only as the symbol `TIO_HWIN_SIZE`, which the Linux pin does not define. The SHub 2 PROM's own bound is below. The length concerns processor accesses to the bridge, not DMA. Whether any revision other than A exists is unknown; an identification read on a later system or a CE specification would show it. Header helper macros (the `_SET(n)` and `PIPE_BUS` style selectors and page-size values written in terms of other macros) are not carried as constants.

## PIO windows as the SHub 2 PROM translates them (established as firmware arithmetic)

The PROM's TIOCE address translation (`tioce_space_to_xtalk` in its own log strings, `0xff5af950`, `shub2snprom.bin` 10.54; reached from `tioce_piotrans_addr`, `0xff5b0290`) turns a PCI address into a crosstalk address on the bridge's widget, then hands it to the hub's translation:

| space | crosstalk address | bound the PROM enforces |
|---|---|---|
| memory, including memory BARs | `0x2_0000_0000` + PCI address | PCI address plus length below `2^(38-V) - 0x2_0000_0000` |
| I/O, including I/O BARs | `0x800_0000` + PCI address (the header's I/O alias) | PCI address plus length below 128 MiB |

`V` is the SHub 2 address-mode value read from `0x2_2011_0000` ([SHub 2 address map](../shub/shub2.md#1-address-map)), so the memory window is 248 GiB at `V` = 0 and 8 GiB at `V` = 4. The PROM does not use the header's 4 GiB I/O window at `0x1_0000_0000` here. The header places the rest of the bridge in the same widget space (established, constants `PIO_*`): the register block at offset 0 (the identification word first), the configuration headers at `0x400_0000` and the enhanced configuration window at `0x1000_0000` for 256 MiB. That the bridge decodes the whole range the PROM allows is inferred; the `V` of a real system is unknown (a boot log with its node numbering, or a read of that register, would settle it).

## Attach order and error interrupt (established, provider)

What the Linux provider (linux-5.3 `tioce_provider.c`) does when it takes over a bus the firmware has already described: it copies the firmware's bus record and maps the register block; reads the secondary bus number of the port-2 virtual bridge (device 2) to tell the ports apart; sets the upstream page-map page size to 256 KiB; zeroes all 4096 M40 and 2048 M32/M40 translation entries; reads each virtual bridge's memory and prefetchable base and limit registers and reserves the M32 entries those ranges cover (they are PIO space, not DMA); then sets all ones in the interrupt-status and error-summary alias registers, ORs zero into the downstream completion error address register (a read and write back) and requests the shared bridge-error vector `0x33` as a level interrupt. The handler makes one firmware call with the persistent segment and bus number and panics on a nonzero result. The hub-level call for a TIO node is the SHub 2 firmware's ICE and XN decode on the [TIO page](../tio/README.md#what-the-shub-2-firmware-decodes-for-sn_sal_hub_error_interrupt-established); the bridge's own decode is below. This is what the kernel expects of the chip, not a measured reset sequence.

## Firmware error handler (established, PROM)

`tioce_error_intr_handler` (`0xff5aa000`; that the bridge-error firmware call reaches it is inferred, the dispatch was not traced) reads interrupt status (`0x58`)
and pending (`0x70`), and writes the status with bits 6 to 13 (the INTx pins) removed to the alias `0x60`, so the alias clears the bits written to it
(inferred). It then works by source: bits 0 and 3 to the bridge and PCIe error reports, 1 and 2 to the link report of port 1 or 2, 4 and 5 to the hot-plug
message, 22 and 23 to the power-management message; INTx and message-slot bits are reported as status, not errors. For an MMR address error in the error
summary (bit 33) it compares the failing address in `adm_mmr_err_detail` (`0x148`) with a set of ranges and, on a match, zeroes `0x148` and `0x118` and writes
the bit to the overflow and summary aliases (`0x128`, `0x108`).

## Guarded access and what is not covered

The header also lists a PCI compatible configuration window at `0x04000000` (constants `PIO_*`), the link-training states and many debug registers; it names them and states nothing about their behaviour. Linux reads configuration space through firmware calls, not through these windows. The SHub 2 firmware's guarded access for a TIOCE (`tioce_pio_safe`, `0xff5b0420`) takes sizes 1, 2 and 4 only (anything else prints "Invalid size or alignment" and fails), masks `pcie_compl_timeout` (bit 14 of `0x110`) around the access, restoring it only if it was clear before. A read goes through a probe routine (`0xff544cd0`); a zero probe result fills the caller's value with all ones and returns 1, a nonzero one returns 0. A write is a plain store and returns 0 (the probe routine itself is not read). Unknown: what the hardware returns for an empty slot or a link that is down, in each link-training state; a PCIe device or an empty slot on a real TIOCE, or the CE Programmer's Reference, would settle it.

## Reset values and access directions

Reset values are **unknown** except the identification word (part `0xce00`, source id 1, revision in bits 31:28), which the PROM matches before touching anything else. No shipped software depends on another one: the provider and the PROM either write a register whole or read it, change named bits and write it back, the SGI register table's reset column is zero throughout, and the header states none. The CE Programmer's Reference, or reads of an unwritten register on real hardware, would settle them. Access directions are shown only where software touches a register. The pin and the PROM test one revision value, `TIOCE_REV_A` = 1. Which Altix carries a TIOCE is answered in [slots and boards](#slots-and-boards).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [field layouts](#field-layouts-established-unless-noted) |
| reset values | Identification word established; all others unknown, and no shipped software depends on one ([reset values](#reset-values-and-access-directions)); the CE Programmer's Reference (not held, Library search 2026-12-28) or a read of an unwritten register would settle them |
| bring-up sequence | [Bring-up by the SHub 2 PROM](#bring-up-by-the-shub-2-prom-established), then [the kernel's attach](#attach-order-and-error-interrupt-established-provider) |
| interrupts | [Interrupts](#interrupts-established) and the forced-interrupt workaround in the same section |
| DMA and descriptor formats | [DMA modes](#dma-modes-established-provider) (D64, D32, M32, M40, M40S and the entry format) |
| byte order | [No byte swapping](#byte-order-inferred), inferred |
| error behaviour | [Firmware error handler](#firmware-error-handler-established-prom), [configuration access](#configuration-access-established-prom), [the kernel's attach](#attach-order-and-error-interrupt-established-provider) and the 62 error-summary bits in [field layouts](#field-layouts-established-unless-noted) |
| timing and ordering | [Register access workaround](#register-access-workaround-established-provider-revision-a-only), the retry loop in [configuration access](#configuration-access-established-prom) and [posted writes and DMA completion](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | Revision A only: [register access](#register-access-workaround-established-provider-revision-a-only), [interrupt force](#interrupts-established) and [link setting](#link-setting-erratum-pv941854-established-prom-revision-a-only) |
| software expectations | [PROM bring-up](#bring-up-by-the-shub-2-prom-established), [kernel attach](#attach-order-and-error-interrupt-established-provider), [configuration access](#configuration-access-established-prom) and [DMA modes](#dma-modes-established-provider) |
| pixel formats and arithmetic | Not applicable: a PCI Express bridge moves bytes and has no pixel interpretation |
| algorithms | [DMA mode selection and entry pools](#dma-modes-established-provider) |
| errata and driver workarounds | [PV944642](#register-access-workaround-established-provider-revision-a-only), [PV945826](#interrupts-established), [PV941854](#link-setting-erratum-pv941854-established-prom-revision-a-only) and the max read request restore in [configuration access](#configuration-access-established-prom) |
| board wiring | [Slots and boards](#slots-and-boards) and [INTA to INTD per port](#interrupts-established); which physical connector is port 1 is unknown and a blade silk screen or a slot report would settle it |

Checklist: complete

## Cold read

Last read at 9836d616eab9 on 2026-12-28: 3 gaps fixed, 5 hardware-only, 0 model approximations listed below.

No QEMU model of the TIOCE exists at sgi-origami 5fb15d52a5cb, so no model approximations are listed.

The hardware-only gaps, each stated above with what would settle it:

- reset values other than the identification word;
- what the hardware returns for an empty slot or a link that is down;
- what a DMA to an M32 address with no translation entry does;
- where port 2's M40S super pages decode;
- which physical connector of a blade is port 1.
