# Altix 4700 and 450: what the manuals and Linux do not settle

Question. How are the IRU's blades wired to its routers, which bridge sits on each expansion blade, and what does the PROM
report for each?

Status: **unknown** for everything below. What is established is on [the IRU page](../platforms/sn2/altix-4700-iru.md),
[the discovery page](../platforms/sn2/altix-4700-discovery.md) and [the graphics page](../platforms/sn2/graphics-attachment.md).

- **Cabling between IRUs.** The backplane map is [established](../software/firmware/snprom/multi-node.md#the-iru-backplane-wiring-established);
  which of the front connectors are joined in a multi-IRU rack, or to a Dense router, is not in the text of 007-4823-003
  Route: a `linkstat` capture from a multi-IRU system, or an SGI cabling drawing.
- **A system with no IA blade.** What the SHub 2 PROM does ([what is printed](../platforms/sn2/altix-4700-iru.md#the-ia-blade-how-many-and-where)).
- **Which bridge on which expansion blade.** PIC, TIOCP and TIOCE all have providers in SGI's Linux code; no document says the
  two-slot PCIe blade carries a TIOCE or the three-slot PCI-X blade a TIOCP or PIC. Route: a boot capture's bus list with ASIC types,
  or the PROM's bus-record builder.
- **Base I/O chips.** The IA2 blade's SAS, Ethernet and IDE parts are [named](../software/firmware/snprom/io-discovery.md#what-the-base-io-blade-ia2-carries);
  their bus positions, their subsystem ids and the USB controller are not. Route: `lspci -nnvv` or the EFI `pci` command on
  a 4700 or 450.
- **Slab numbering.** Which slab number a SHub, a TIO and a router carry within a blade or router board (the location string
  has a slab field).
- **Compute board codes.** Which of `IP69`, `IP63` and the printed `IP73_667` is which blade, and whether any is SHub 2.
- **Altix 450.** Whether the blades are identical to the 4700's, the board codes `0x0a00` and `0x0e00` and the letters its
  blades report; see [altix-450.md](../platforms/sn2/altix-450.md#open). The SHub generation is settled: SHub 2.
- **Dense router.** Which 16 of the 32 router channels (four boards of eight, 007-4823-001 p.61) reach the 16 front connectors, and whether the router commands of the controller apply to
  the IRU routers.
- **Graphics blade.** The 4700 graphics board's chip, the bridge on its PCIe slot, and whether the PROM publishes a console
  entry for it. Route: a PROM string search in the held SHub 2 image, or any 4700 boot capture.
- **Three stops inside discovery and routing on a model with 9000-series processors.** A stack slot and a stacked register
  hold wrong values, and an unaligned access is not yet located ([what is read](../devices/shub/shub2-to-shell.md#4c-three-stops-after-found-n-objects-on-a-model)).
  Route: the POD save area, a write watchpoint on the slot, and `cr.lid` and `SCRATCH6` on both processors.
