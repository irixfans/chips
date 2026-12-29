# TIOCP

Also known as / searched as: TIOCP, TIO-CP, TIO PCI-X bridge, `tiocp.h`, `struct tiocp`, `TIO_CP_` register names, `cp_` registers, `tiocp_attach`, `sgi-tiocp`, part 0xe000 and 0xe010, TIO corelet 0 and 1 PCI bridge, Altix 4700 PCI-X bridge, Altix 4700 IA (IA2) base I/O blade bridge, SGI PCI-X host bridge behind a TIO.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md)).

PCI-X bridge of a later system family (the Altix-class SN2 generation, whose crossbar chip is the TIO). The Altix SN2 PROMs carry TIOCP routines (the attach, the error handler and the widget-to-bus routine, read on [the PROM attach page](prom-attach.md)), so it is an SN2 chip; the Altix 4700's IA base I/O blade has one (inferred, [below](#which-product-carries-a-tiocp)). Nothing in the IRIX 6.5.30 builds read here drives it.

**Register contract for a SAS or IOC disk behind a TIOCP (PCI-X bridge, `0xe000`/`0xe010`, Altix 4700 IA blade, Prism deskside if its buses are TIOCP):** the ordered checklist the SHub 2 PROM and Linux need is [section 3 of the storage contract](storage-contract.md#3-minimal-ordered-checklist-for-a-tiocp-model-that-a-prom-and-linux-boot-of-a-sas-disk-needs): identity word, register storage list, translation RAMs, four type-0 configuration windows at `0x21000 + 0x1000 * s`, PCI mode (`+0x8` bit 33 clear), memory space through a TIO big window, DMA decode, interrupts, flush reads of 0. What the PROM does at attach, with the bus record it builds, is [prom-attach.md](prom-attach.md); the SHub 1 (Prism) PROM's attach order is in [TIOCA against TIOCP](../tioca/storage-attach-order.md).

Status: [registers.md](registers.md) holds the 43 census registers and [registers-extra.md](registers-extra.md) the 35 registers and 12 constants the Linux header adds. The census of the shared Bridge-family accessors lists the offsets those accessors reach
when the chip type is 3 or the part number is `0xe000` or `0xe010`: the `tiocp` rows of
[../pic/census/census.tsv](../pic/census/census.tsv) (43 offsets, 163 access sites). The tool config
[`tools/configs/tiocp.json`](../../tools/configs/tiocp.json) is the older stub and runs no census of its own; the header
[`generated/c/tiocp.h`](../../generated/c/tiocp.h) is generated from those same rows.
In the title of registers.md, "Origin 3000 family Bridge driver" names the binary the offsets were read from (the IP35 `pcibr.o`,
[coverage](coverage.md)), not a machine that holds a TIOCP. The register at `+0xd8` is `pci_bus_addr_addr` there; the `pci_err_upper`
note in registers-extra.md calls it `pci_bus_addr`.

The QEMU model is `sgi-tiocp` (`hw/pci-host/sgi-tiocp.c`); its contract is `docs/system/ia64/tiocp.rst` on the `sgi-origami` branch, and the `altix4700` machine builds two, on corelets 0 and 1 of the base I/O blade's TIO.

## What the binaries say about the TIO and TIOCP (established)

- **No TIO code.** The names `tio_init_xswitch_widgets` and `Tio_brick_map_widget` occur in `kernel.o` of the IP35 boot
  set, but only in its debug name tables. The object has no text symbol with either name, no call to either and no
  relocation against either: the routines were compiled out of this build or belong to a kernel for another platform. A
  search of every IP27 and IP35 object, member and firmware image for the strings `tio_`, `Tio_`, `TIO_` and `tiocp`
  finds `tiocp.h` as a header name in the debug line tables of `kernel.o`, `pcibr.o`, `pciio_ppb.o` and `xbridge.o` in
  both builds, and of `pic.o` and the USB driver in the IP35 build (the IP27 set has `usrpci.o` in the same position). The header is named as an included file; its contents are not in the binaries.
- **The software enumeration names it.** The debug type information of `space.o` (a member of `os.a` in both the IP27 and
  IP35 boot sets) defines an enumeration `pciio_asic_type_e` with the values UNKNOWN 0, MACE 1, BRIDGE 2, XBRIDGE 3, PIC 4
  and TIOCP 5. This is the PCI I/O layer's own numbering, not the halfword at record +114 that the accessors test (0 to 3),
  so the two must not be conflated. The IP27 build carries the same enumeration, so the name is evidence that a driver could
  be written for the chip, not that the machine has one.
- **TIOCP in the shared accessors.** The `pcireg_*` routines of `pcibr.o` branch on the halfword at record +114 (3 selects the
  fourth chip) and, for a raw pointer, on part `0xe000` or `0xe010` with manufacturer id 36. Every such branch uses the
  same 64-bit layout as PIC. The census differs from the PIC rows in one register: `+0x48`
  (`pcireg_llp_cfg_get`) is reached only on the PIC path; `pcireg_llp_cfg_set` was not read. In `pcireg_llp_cfg_get`
  (`pcibr.o` `0x10bb4`, read in full) a record with chip type 3 branches to a `panic` call (at `0x10d18`), and so does a
  raw pointer whose part number is `0xe000` or `0xe010` with manufacturer 36. The IP35 object's message for that panic reads
  "pcireg_llp_cfg_get(): undefined register" (string in `.rodata`, reached through the object's small-data pointer; the other
  panic in the routine says "unknown bridgetype"), so `+0x48` is undefined for the chip, as the Linux header's padding says.

## Against the public Linux ia64 header (reported after the reading above)

The Linux ia64 SN code of the 2.6.33 era carries a `struct tiocp` (`arch/ia64/include/asm/sn/tiocp.h`). All 41 census
offsets that fall below `+0x10000` and the `+0x10000` translation RAM sit at the same offsets there, with the same
register meanings the accessor names give (agree; two software readings meeting, so inferred, not a measurement). Two
differences, both read in full in the IRIX accessors and independent of the header: `+0x48` does not exist (the shared
accessor panics with "undefined register", the header leaves padding), and the `+0x80000` external translation RAM does
not exist (`pcireg_ext_ate_get` panics with "not a BRIDGE ASIC" for chip type 3 and for parts `0xe000` and `0xe010`; the
census row at `+0x80000` credits the Bridge-only read path to the TIOCP variant and is a scanner artifact). The grading,
the Linux-only facts (54-bit interrupt address, command type in DMA address bits 61:60, the PV907516 flush erratum) and
the tests that would settle the rest are in [devices/tiocp/coverage.md](coverage.md).

## Against SGI's Altix Linux code (linux-5.3 pin 4d856f72c10e)

The PIC page records the provider and its checks ([../pic/README.md](../pic/README.md)); this section is the TIOCP half. Under the evidence rule
for the Altix generation, SGI's own header and provider define names and layouts, so each name below is **established** as a software definition (the
IRIX accessor names the census carries stay inferred; the two readings agree on every offset, which the coverage page tabulates). Files read in full:
`tiocp.h`, `pcibr_provider.h`, `pcibus_provider_defs.h`, `pcibr_reg.c`, `pcibr_dma.c`, `pcibr_ate.c`, `pcibr_provider.c`.

**Names.** The census registers map to the same SGI names as the PIC's, with a `cp_` prefix in place of `p_wid_` or `p_`: `+0x0` `cp_id`,
`+0x18` `cp_err_lower`, `+0x20` `cp_control` (the census name `ssram_size` came from the accessor that sets the SSRAM size field of it), `+0x28`
`cp_req_timeout`, `+0x38` `cp_intr_lower`, `+0x40` `cp_err_cmdword`, `+0x50` `cp_tflush`, `+0x58` `cp_aux_err`, `+0x60` `cp_resp_upper`, `+0x68`
`cp_resp_lower`, `+0x78` `cp_addr_lkerr`, `+0x80` `cp_dir_map`, `+0x90` `cp_map_fault`, `+0xa0` `cp_arb`, `+0xb0` `cp_ate_parity_err`, `+0xc0`
`cp_bus_timeout`, `+0xc8` `cp_pci_cfg`, `+0xd8` `cp_pci_err_lower`, the interrupt block `+0x100` to `+0x1f8`
(`cp_int_status`, `_enable`, `_rst_stat`, `_mode`, `_device`, `_host_err`, `cp_int_addr[8]`, `cp_err_int_view`, `cp_mult_int`, `cp_force_always[8]`, `cp_force_pin[8]`),
`cp_device[4]`, `cp_wr_req_buf[4]` (`+0x240`), `cp_rrb_map[2]`, `cp_resp_status`, `cp_resp_clear`, the PCI-X block `+0x600` to `+0x630`, and `cp_int_ate_ram[1024]` at `+0x10000`.
The PIC's `+0x48` link-layer register has no TIOCP counterpart (the header leaves padding). The full table of the shared names is on the [PIC page](../pic/README.md).

**Registers the header adds** (extra unit `tiocp_extra`, all unreached by IRIX): the upper halves of the widget error, interrupt and PCI error addresses, widget status,
test pin control, the buffer address match pairs, the performance monitor blocks, `cp_pcix_timeout`, the **debug control registers at `+0x700` to `+0x730`** (TIOCP only), the PCI-X
read and write buffers, the manual-parity translation copy at `+0x14000`, the **write request RAM** (`+0x18000`, three banks) and the **read response RAM** (`+0x1c000`, three banks).
The PIC has the write request RAM too, at the same offsets, and no read response RAM or debug registers.
The "no code read reaches it" that [registers-extra.md](registers-extra.md) gives for the three write-request banks holds for the IRIX and Linux code only: the SHub 2 PROM writes zero to all of
them at attach ([attach page](prom-attach.md#tiocp_attach-0xff569f40-established), step 5).

**What the provider adds** (S = SGI Linux v5.3; the PIC differences are in the PIC section):

- **Window layout differs from the PIC.** Seven type-0 configuration windows from `+0x21000` (`+0x20000` would be the bridge itself; window `+0x21000 + 0x1000*s` is PCI device `s + 1`, and `s` is the index the device registers, device windows and DMA code use),
  device I/O windows from `+0x200000` and the same again with flush from `+0xa00000`. The Linux header gives six 1 MiB spaces from `+0x200000` and puts device n on space 2n for n below 2 and n + 2 otherwise (`cp_devio(n)` in `tiocp.h`), so devices 0 and 1 start at `+0x200000` and `+0x400000` with 2 MiB each and devices 2 and 3 at `+0x600000` and `+0x700000` with 1 MiB each. The SHub 2 PROM uses the same four windows ([the windows](prom-attach.md#the-windows-established-pcibr_addr_pci_to_xio-0xff555600-and-the-register-helpers)), but puts device 3 on the shared memory window, and its record maps window 3 (`+0x700000`) to PCI `0..0xfffff`. Both are software expectations (**established**); the decode in silicon is unmeasured.
  The PIC has eight configuration windows from `+0x20000` and no device I/O windows.
- **DMA addresses.** A 64-bit direct address carries a command type in bits 61:60 (1 memory, 3 message-signalled interrupt) where the PIC carries a
  target widget in bits 63:60. The DMA view of memory is `PHYS_TO_TIODMA`, not the PIC's.
- **Translation entries.** Bit 1 is programmed-I/O (the PIC's coherent bit). For a message-signalled mapping the kernel sets both bit 2 and bit 1. No target widget field.
- **Interrupt address field is 54 bits** (mask `0x003fffffffffffff`) against the PIC's 48.
- **Read ordering (erratum PV907516).** Instead of forcing an interrupt and waiting, S reads the per-device write-request flush register `cp_wr_req_buf[slot - 1]`, which "ensures the data has entered the
  coherence domain, unlike the PIC's". On a TIO whose identification revision is 1 the kernel does not read it and returns without ordering at all (the kernel's choice; what the hardware does on revision 1 is unknown).
- **No part number.** The v5.3 headers define part numbers for the TIOCA (`0xe020`) and TIOCE (`0xce00`) but none for the TIOCP, so `0xe000` and `0xe010` as TIOCP rest on the IRIX accessors and the SAL 5.04 bridge classifier (see [Which product carries a TIOCP](#which-product-carries-a-tiocp)); the silicon's part field is not measured.

## Field layouts, reads and reset (SGI Linux v5.3 provider; PROM names)

Bit layouts are in the extra unit's words ([registers-extra.md](registers-extra.md), 35 registers and 12 constants besides the census registers in [registers.md](registers.md)): the translation entry flags, the 64-bit direct DMA address
attributes (command type in 61:60), the swap bit of a 32-bit mapped address, the control register's page-size bit (21), the device register's
swap-direction bit (19), the widget identification split, the per-pin interrupt bits and the 54-bit interrupt destination field. All
**established** as software definitions, and only for the bits the provider touches. The header gives no other layout; SGI's [IST register table](#sgis-ist-register-table)
names the rest of the fields (established), so what stays **unknown** is what many of them do.

- **Reads with an expected value (established, driver expectations).** The target flush register (`+0x50`) must read zero; the provider panics on
  any other value after every translation-entry update, as its way of waiting for the stores to complete. The per-device write request flush
  register (`+0x240` and up) is documented as reading zero; its value is discarded, the read itself is the effect.
- **Errors (established for the software side; unknown for the bridge).** Linux requests the shared bridge-error vector `0x33`; its handler makes one firmware call (`SN_SAL_IOIF_ERROR_INTERRUPT`) with the persistent segment and bus numbers and panics on a negative result. The SHub 2 firmware's own handler reads `cp_int_status` (`+0x100`) and reports bits 8 to 63 by name ([PROM error path](prom-attach.md#the-error-path-in-1054-established)). The [status bits](registers-extra.md#word-int_status) are pin levels in 7:0 and error causes in 47:9; the [reset register](registers-extra.md#word-reset_interrupt) has a clear bit at each cause's own position (`logv_*`), group clears in bits 0, 1 and 3 to 5 and `multi_clr` in bit 6. So the `0x40` the PROM writes after a guarded config read clears the multiple-interrupt latch, and the three enable bits it masks around that read (44, 34, 11) are split-completion error message, PCI-X master timeout and PCI master timeout (established). What the bridge does to the failing transaction (the data a failed read returns, whether a write is dropped, which of `cp_err_lower`, `cp_err_cmdword`, `cp_pci_err_lower` and `cp_aux_err` it fills) is **unknown**; a TIOCP specification or the 5.04 firmware's error decoder, which formats those registers, would settle which registers it reads.
- **Names.** The ATE `pio` name is the v5.3 header's (its comment marks `PCI32_ATE_PIO` TIOCP ASIC ONLY); the PIC page calls the same bit coherent. The code does not expand `bar`.
- **Reset values: unknown for every register.** No source read states one. The provider writes the interrupt address, enable and force
  registers and the control page-size bit at attach, which shows nothing about reset state.
- **The PROM's writes, by field name (established).** `cp_control` at attach clears `ns`, `ro`, `bus_num`, `fun_num` and `page_size`, sets the address-translation and request parity enables, and sets the response parity enable (bit 30) according to the TIO revision; early initialisation clears `sys_end` (bit 9). Each `cp_device[n]` gets `en_page_chk` cleared, `en_virtual` and `prefetch` set, the window base (PCI address bits 31:20) in `dev_off`, and for devices 0 to 2 `dev_io_mem` set (memory space) with `dev_swap` cleared ([field layouts](registers-extra.md#word-device_bits), [attach page](prom-attach.md#tiocp_attach-0xff569f40-established)). `cp_int_device` (`+0x120`) holds a two-bit device number per interrupt line at bits `3n+1:3n`; the PROM starts every line at device 3.
- **PIO byte order (established).** `cp_control` bit 22 (`mem_swap`) is one setting for the whole shared memory window. The PROM's address routine (`0xff555600`) sets it for a byte-stream mapping (flag `0x1000`) and clears it for a word-value one, on the first mapping only; a later mapping that wants the other setting gets a device window instead. What the swap does to the lanes is **unknown**: a specification or a capture would settle it.
- **I/O space (inferred).** The same routine has no fixed window for I/O space: a mapping that no device window already covers fails. The PROM leaves `dev_io_mem` clear in device 3's register, so window 3 (`+0x700000`, PCI `0..0xfffff`) is where I/O BARs allocated from `0x1000` answer.
- **Force registers (inferred from the PIC).** Linux drives `cp_force_pin` as it drives the PIC's. The PIC header says both force registers ignore the data; force-always sends as if the pin had risen, and once more if the pin is active; force-with-pin sends only while the pin is active ([PIC page](../pic/README.md)).
- **32-bit DMA decode (inferred from the PROM's writes).** A PCI address from `0x80000000` to `0xffffffff` is a direct mapping to `(dir_off_up << 48) + (dir_off << 31) + (dir_add512 ? 0x20000000 : 0) + (address - 0x80000000)`, with the fields of [`cp_dir_map`](registers-extra.md#word-pci_direct_mapping); `0x40000000` to `0x7fffffff` goes through the translation RAM, entry index from bit 12 (or 14 with 16 KiB pages).

## Revision 1 and the flush read

Read in full from `sn_dma_flush` in `pcibr_dma.c` (v5.3; the same test is in v2.6.14, v2.6.18 and v2.6.33; the 2.6.33-era files were not available to a second reading, so that match rests on one reading).

- The routine runs after a programmed-I/O read to a device behind a bridge. For a TIO node (odd NASID) it reads the **TIO's own** node
  identification register (`node_id`, node offset `0x90060e80` in the TIO's local block, reached through the TIO MMR accessor; [TIO registers](../tio/registers.md)), not the bridge's `+0x0`. The load is 64 bits wide and the kernel keeps the low 32, so revision is bits 31:28 of that word, and **returns at once when the revision is 1**. On any other
  revision it reads the per-device write request flush register for the device's slot (`slot - 1`). On a SHub node (PIC) it uses the forced-interrupt
  loop instead.
- So on revision 1 the kernel gives the programmed-I/O read no ordering against earlier DMA at all. The kernel's comment calls it a bring-up
  workaround and the header comment says not to write the register; the code skips a read. **Established** as the kernel's behaviour.
- What the hardware does on revision 1 when the register is read (hang, wrong data, no ordering) is **unknown**; no source says. Settling it
  needs the erratum text or a revision-1 board; neither is held.

## Which product carries a TIOCP

- **Part numbers (established).** The 5.04 PROM's bridge classifier (Ghidra, `0xffab3f40`, read in full) reads the
  32-bit identification word, requires manufacturer 36 in bits 11:1, and returns bridge type 2 for parts `0xd102` and `0xd112` and **type 3 for parts
  `0xe000` and `0xe010`**. Linux numbers the PIC 2 and the TIOCP 3 and says its values "must agree with what prom thinks they are". With the IRIX
  accessors that makes `0xe000` and `0xe010` the TIOCP in every shipped reader. That the silicon part field holds those numbers is still no measurement.
  (`0xd112` is the second PIC head, not the TIOCP.)
- **Altix 4700 IA base I/O blade (inferred).** The IA blade is inferred to report board type `0x0300`, which the PROM's TIOCP gate accepts ([I/O chain page](../../platforms/sn2/altix-4700-io-chain.md#which-one-an-ia-blade-reports-inferred-0x0300)); SGI's scan lists put a TIO on that blade (`bio2043_001`) with a BCM5704C, a disk controller, a PCI-X bridge and two PCI slots ([4700 page](../../platforms/sn2/altix-4700.md#reported-from-a-real-machine-and-the-scan-lists)); and a real 4700's `lspci` lists a SAS1068, a BCM5704 and a PCI-X bridge (same page, inferred).
- **Other boards: unknown.** The PROM routine `tiocp_widget_to_bus` (Ghidra, `0xffb47210`, read in full) maps a TIO widget to a bus number from the I/O board value of the widget's record: values 123, 102 and 108 take the base number and **every other value** adds twice the slab. In the PROM's brick-name table 102 is the Opus TIO brick and 108 is on-board I/O. The routine accepts all board values, so it does not show that a TIOCP sits only on those boards. No guide read names the chip. `tiocp_attach` (`0xff569f40` in the SHub 2 PROM) is read on [the PROM attach page](prom-attach.md#tiocp_attach-0xff569f40-established); its slot table is keyed by board type and names no product.

## Posted writes and DMA completion

The SGI driver guides' rules (PIO writes are posted, a PIO read does not flush posted DMA, only an interrupt does) are written for the SHub plus PCI-X bridge subsystem as a whole ([SHub page](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides)); they name no bridge. For a TIOCP the kernel uses the same write barrier, but replaces the PIC's forced-interrupt flush with a read of the per-device write-request flush register ([Revision 1](#revision-1-and-the-flush-read)). That the TIOCP posts writes and DMA the way the guides describe is inferred from that use; the PIC's own forced-interrupt rules do not carry over, and the TIOCP's ordering on revision 1 is unknown.

## Open

- Whether any system besides the Altix 4700 carries a TIOCP (Altix 450, Prism). IRIX has none. SGI's Linux 5.3 platform tree names no product for it (every `tiocp` hit under `arch/ia64/sn` is code; searched 2026-12-17). A published hardware
  overview of the generation or a boot log would name them ([question](../../questions/altix-io-sn2-cross-check.md#pic-versus-tio-by-product)).
- The `+0x14000` manual-parity translation RAM and the `+0x1c000` read-response RAM exist only in the public header.
  No IRIX accessor reaches them, and the attach page records no PROM access to them. The `+0x18000` write-request
  banks are not an IRIX accessor either, but the SHub 2 PROM zeroes them at attach ([attach page](prom-attach.md), step 5).
  All are named registers of the extra unit.

- What a pin does when `cp_int_addr` holds no Crosstalk address (for example the unwritten value) is unknown: the PROM writes the address before it sets the pin's enable ([stores](../tio/bridge-interrupts-prom.md#what-a-tiocp-stores-established-pcibr_intr_alloc-0xff5911d0)), so no software read here depends on it. A TIOCP specification or a bus capture would settle it.
- Which revision a real TIOCP reports in identification bits 31:28 is unknown. SGI's register table states 0 as the reset value of every field, part number included, so its 0 says nothing; the PROM and Linux compare the bridge's revision with nothing. A read of `+0x0` on an Altix 4700 or a captured PROM `bridge_discover` line would settle it.

## Interrupt pins

INTA and INTC of device *d* reach bridge pin *d* - 1, INTB and INTD pin *d* + 3 (inferred). This is the PROM's rule for
the PIC; the QEMU `sgi-origami` commit edf2a896d406 reports that the wiring of the two chips of the base I/O blade in
SGI's scan netlist agrees. The netlist reading was not repeated here.

## SGI's IST register table

SGI's IST 3.24 disc carries a register table for the TIO, design revision 01, pinned by path in the root as
`ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/tio_01_mmrs.pm`. It gives names, addresses, fields and a reset column, but no
access direction and no width (widths are the widest aligned access that holds the fields). It is SGI's own design data, so what it
adds is rated established; where the shipped part's Linux header differs, the header is kept and the register's notes say so.
Its reset column is zero in all 13087 fields, including the part numbers of the identification registers that are
hard-wired to a nonzero value, so no reset value was taken from it.

The table shows the bridge as part of the TIO: the same 178-register block twice, at node offsets 0 and `0x1000_0000`
(`CORELET_STRIDE`), with identical fields. Both copies compare complete against this page's two units: 178 registers each, no
address, field or reset difference. The census unit is generated from binaries and takes no table data, so the field layouts
of its registers are words in the extra unit, and the compare tool lists 76 registers as having no fields: those, and the
registers that are a single full-width value. The table has no register at `+0x48` or `+0x80000`, which agrees with the reading
above that neither exists on this bridge.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers outside the census](registers-extra.md#registers), the shared Bridge-family offsets in the [PIC census](../pic/census/census.tsv) and [field layouts](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) |
| reset values | Unknown: no source states a reset value for any register; would be settled by a TIOCP specification (none held, Library search 2026-12-13 finds only the Linux headers) or a read of an unwritten register on real hardware (needs the owner's approval) |
| bring-up sequence | [PROM attach](prom-attach.md#tiocp_attach-0xff569f40-established) and [the ordered checklist for a disk controller behind it](storage-contract.md#3-minimal-ordered-checklist-for-a-tiocp-model-that-a-prom-and-linux-boot-of-a-sas-disk-needs) |
| interrupts | [Interrupt word layouts](registers-extra.md#word-int_pin_bits), [TIO interrupt allocation](../tio/README.md#interrupts-established-unless-marked) and [the PROM error path](prom-attach.md#the-error-path-in-1054-established) |
| DMA and descriptor formats | [Translation entry layout](registers-extra.md#word-ate), [64-bit direct DMA address](registers-extra.md#word-pci64_dma_addr) and [32-bit mapped address](registers-extra.md#word-pci32_mapped_addr) |
| byte order | [Field layouts](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names): swap bit of the mapped address, device swap-direction bit, `mem_swap` for PIO; which swaps the PROM sets is in [PROM attach](prom-attach.md#tiocp_attach-0xff569f40-established) |
| error behaviour | [Errors](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) (status and reset bits, what Linux and the firmware do; what the bridge does to a failing transaction is unknown), [PROM error path](prom-attach.md#the-error-path-in-1054-established) and [reads with an expected value](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) (target flush must read zero) |
| timing and ordering | [Revision 1 and the flush read](README.md#revision-1-and-the-flush-read) and [posted writes and DMA completion for a TIOCP](README.md#posted-writes-and-dma-completion) |
| revision differences | [Where the shared code says the TIOCP differs from the PIC](coverage.md#two-places-where-the-shared-code-says-the-tiocp-differs-from-pic-both-software-expectation) and [revision 1](README.md#revision-1-and-the-flush-read) |
| software expectations | [Storage contract: SHub 2 PROM and Linux](storage-contract.md#2-linux) and [what a model must return to the PROM](prom-attach.md#what-a-model-must-return) |
| pixel formats and arithmetic | Not applicable: the bridge moves PCI-X cycles as bytes and has no pixel interpretation |
| algorithms | [Window and address conversion the PROM uses](prom-attach.md#the-windows-established-pcibr_addr_pci_to_xio-0xff555600-and-the-register-helpers) |
| errata and driver workarounds | [Revision 1 and the flush read](README.md#revision-1-and-the-flush-read) (erratum PV907516) |
| board wiring | Altix 4700 IA blade, corelet 0 (inferred, as the QEMU `altix4700` page reads SGI's scan lists): disk controller at PCI device 1 (IDSEL on AD17), BCM5704 at device 2 (AD18, INTA port 0, INTB port 1), PCI-X bridge to USB and IDE at device 3 (AD19). By the [interrupt pin rule](README.md#interrupt-pins) the disk controller is on pin 0, the BCM5704 on pins 1 and 5, and the bridge's INTA on pin 2. Unknown: what sits on corelet 1 and the two PCI-X slots, and the wiring of any other board; would be settled by an `lspci -t` of a 4700 with cards fitted, or by naming the TIO boundary-scan cells in the scan reference file `bio2043_001_pci_0.ref` of IST 3.24 (no description of the TIO's cells is on the disc) |

Checklist: complete

## Cold read

Last read at 845b6214d6d9 on 2026-12-28: 11 gaps fixed, 8 hardware-only, 10 model approximations listed below.

Read against `hw/pci-host/sgi-tiocp.c`, its qtest and `docs/system/ia64/tiocp.rst` at QEMU `sgi-origami` `5fb15d52a5cb`.

Model approximations:

- Corelet 0 answers part `0xe000` and corelet 1 `0xe010`, revision 0; the PROM takes either part for either.
- The status register reads 0 (conventional PCI), though the blade's buses are reported to run PCI-X.
- Every register and internal RAM resets to 0.
- No error is raised or latched, the error vector is never sent, and the reset register's group clears and `multi_clr` do nothing.
- An empty configuration slot reads all ones.
- A force-always write sends one interrupt even while the pin is active, where the PIC's header has two.
- `mem_swap` does nothing and the byte-swapping DMA forms are refused.
- DMA attribute bits, the read buffers, `cp_int_device` and `cp_int_mode` have no effect.
- The PCI memory window is 1 GiB at `+0x40000000` (inferred, as on the PIC).
- The interrupt store carries the vector in bits 63:56, where the host address register holds it; the TIO's trigger register takes it in bits 7:0. Software sees neither the lane nor the store.

Left for hardware or a specification:

- Reset values of every register.
- What a failing transaction returns or drops, and which capture registers it fills.
- Whether an empty slot answers all ones or an error.
- Which corelet reports which part number, and the silicon revision.
- What the bridge puts on the wire for an interrupt, and whether it re-sends while a pin stays active.
- What the flush register read does on a revision-1 TIO.
- What `mem_swap` does to the byte lanes.
- The window sizes and decode in silicon; the values here are what the PROM and Linux use.
