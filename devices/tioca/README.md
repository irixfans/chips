# TIOCA

Mode: **no-spec**. The TIOCA is the AGP bridge of the TIO generation: widget part number `0xe020`, manufacturer `0x24`, a
corelet of a [TIO](../tio/README.md). It is also called the TIO AGP bridge, the Prism AGP bridge, TIO:CA (`ca_` register prefix),
the bridge behind Linux's `sgi-agp` AGPGART driver and `tioca_provider.c`, and Crosstalk part `0xe020`; the header takes its names from
the TIO AEGIS reference. No specification is held. Every fact comes from SGI's own Linux Altix platform code
(linux-5.3 pin 4d856f72c10e: the register header, its provider header and the PCI/AGP provider), which defines names and
layouts and so grades **established** as software definitions, never as silicon measurements. Registers:
[registers.md](registers.md) (64 registers, 459 fields, and DMA and PIO map constants, which include the one header-named bit left out of the fields, bit 28 of `agp_dma_addr_extn`).

## Quick answers

Also asked for as `ca_int_dest` (the registers are `inta_dest_addr`, `intb_dest_addr` and `err_int_dest_addr`) and the XG2N pipe bridge.

- **How many TIOCAs a node registers:** the contributor's unpublished reads show a real Prism has one on each of its two TIOs (inferred; [readings](#read-on-a-real-prism)); see [the Prism page](../../platforms/sn2/prism.md#quick-answers-prism-xg2n-tio-tioca).
- **Registers touched, in order, and the SAL calls a TIOCA makes:** [PROM sequence](../tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read); the Linux sequence is [the GART page](gart-and-agp.md#2-register-sequence-in-order) and the [bring-up list](../../platforms/sn2/prism.md#bring-up-order-established-as-the-code-order). SAL calls: `0x02000056` (bus info), `0x02000051` (error interrupt) and the SAL revision check; the AGP path makes none ([SAL calls](../../platforms/sn2/prism.md#sal-calls-for-tioca-established-as-the-code)).
- **How the card's INTA reaches the chip:** the PROM allocator (`0xffb7cf30`) stores `irq << 56 | xtalk address` to `inta_dest_addr` (`+0x38`; line B `+0x40`) and unmasks `int_mask` bits 17 and 19 (B: 18 and 20). With no irq requested, the vector is the lowest unused irq from `0x3c` (irq 63 appeared on an emulated-machine boot, which is model behaviour, not hardware; [chain](../../platforms/sn2/prism-t2-kernel.md#33-what-the-prom-programs-when-it-allocates-the-cards-inta), [allocator](../shub/interrupts.md#the-firmwares-interrupt-allocator-sn_sal_ioif_interrupt)). The address is a slot trigger register of the card's own TIO. Pin and line choice: [interrupts](#interrupts-and-pins).
- **Storage behind a TIOCA, and the order storage is attached:** [attach order](storage-attach-order.md). **Byte lanes, sizes and write ordering on the PCI memory window:** unknown; [PIO windows, section 3](pio-windows.md#3-what-the-tioca-does-with-these-cycles).

## What the code says it is

- **An AGP and PCI host bridge on a TIO widget (established).** It has an AGP side (graphics write buffer, AGP DMA read and
  write buffers, fast-write support) and a 32/64-bit PCI side with PCI interrupts INTA and INTB, with a "CRM" coretalk
  request module, a GART address translator and per-direction byte-swap controls (`control1`: system big-endian, AGP DMA, PCI DMA, PIO I/O,
  PIO memory and graphics-write swap). Coretalk is the TIO-side bus. Names in the header are taken from the vendor's "TIO AEGIS Programmers'
  Reference", which is not held. The 2.6.18 and 2.6.26 headers match v5.3; v2.6.12 differs only in integer type names.
- **The kernel treats it as a PCI bus with an AGP aperture.** Firmware reports the bus (asic type 4, a revision, the NASID of
  the closest node); the provider maps the registers (`sizeof` of the common record, as for other bridges), builds a GART, registers the
  PCI DMA interface and the error interrupt (vector `0x35`, whose handler makes one firmware call), and exposes the aperture to the
  AGP driver. The provider header names four erratum workarounds as masks of affected revisions: PV907908 (freezer loses a PIO data credit on a read
  response with a coretalk error), PV908234 (ATI configuration-space trouble after BIOS execution), PV895469 (AGP DMA write data mismatch with
  a merged cache line) and PV910244 (TLB invalidate of written GART entries may not happen on revision A). Only PV910244 is tested against the
  firmware-reported revision in the code read; the other three masks are defined and never referenced. The provider's `control1` bit 42 write
  is marked PV895469 with a question mark, so tying the bit to it is a guess, and it disables GART prefetch citing a fifth erratum, PV930029,
  unconditionally.

## Bus address map (established, `tioca.h`)

| window | meaning |
|---|---|
| PCI `0xC0000000` and up | the 32-bit PCI window; split in the provider into direct (size 0, so unused) and GART-mapped. Direct is unusable because a 32-bit direct DMA copies all 32 bus address bits into the low 32 bits of the coretalk address, while only bus addresses `0xC0000000` to `0xFFFFFFFF` are free of PIO. A target in host memory therefore needs its own low 32 bits in that same 1 GiB range, so in the header's words there is no direct 32-bit DMA below 3 GB (established). The header's comment (2003-11-24) says coretalk bits 38:32 come from a register and names none; [the address extension registers](#direct-dma-and-the-address-extension-registers) say which |
| `0x80000000` to `0xBFFFFFFF` | graphics aperture (GART-mapped, owned by the AGP driver) |
| `0xC0000000` to `0xFFFFFFFF` | PCI GART-mapped window; with the graphics window, the whole aperture of 2 GiB |
| `0x40000000` and up, to 48 bits | AGP 48-bit direct window: node id, chiplet id and node offset taken straight from the bus address |
| 64-bit PCI | bits 63:60 packet type (1 coherent memory, 2 non-coherent PIO), bit 55 swap (the provider marks it currently unused), bits 53:0 coretalk address |

The path a processor access takes to this bridge, the windows the PROM sets up and what Linux touches are on [the PIO windows page](pio-windows.md).

PIO windows (offsets in the TIOCA's widget space, constants `PIO_*`): internal registers 64 KiB, graphics write buffer, AGP DMA write and read
buffers (diagnostics), PCI type 0 and type 1 configuration windows of 16 MiB, PCI I/O, and two PCI memory windows (one at a programmable
PCI offset held in control 1 bits 31:24, one fixed to PCI 0 to `0xbfffffff`).

## Direct DMA and the address extension registers

The PROM's POD-mode `tioca dma <soft_ptr> <bus_addr>` command (decoder at `0xffb24000`) is SGI's own reading of a bus address,
and it is the only firmware code that decodes the direct forms. What it computes is established; that the chip does the same is inferred.

| Bus address | The command prints | Coretalk address it computes |
|---|---|---|
| `0x4000_0000` to `0x7fff_ffff` | AGP direct | bus address ORed with `(agp_dma_addr_extn & 0xf_fff0_0000) << 18`: register bits 35:20 become coretalk bits 53:38 (chiplet and node) |
| `0x8000_0000` to `0xbfff_ffff` | AGP GART | table entry `(bus - 0x8000_0000) >> page shift` |
| `0xc000_0000` to `0xffff_ffff` | PCI GART | the same index, so the PCI window uses the table's second half |
| above `0xffff_ffff` | PCI64 direct | the bus address itself; node from bits 53:40, offset from bits 37:0 |
| below `0x4000_0000` | PCI32 direct | positions `5:0 -> 37:32` and `27:12 -> 55:40` |

The PCI32 arm applies those two shifts to the bus address, not to `pci_dma_addr_extn`, which the command never reads; the shifts
are the register's fields in Linux's header (upper node offset 5:0, node 27:12), so they give the intended layout (inferred):
`upper_node_offset` supplies coretalk bits 37:32. SGI's register list puts the node in 25:12 and the chiplet in 9:8, which would supply bits
53:40 and 39:38, so the header comment's bits 38:32 are the upper node offset plus the chiplet's low bit (inferred).

For 48-bit AGP direct the two readings of `agp_dma_addr_extn` disagree. Linux's `tioca_dma_d48` passes bus bits 47:0 through as
coretalk bits 47:0 and requires the register, shifted right 20, to equal coretalk bits 53:48 (established as code; a six-bit field at
25:20, matching SGI's list). The PROM command ORs a 16-bit field at 35:20 in at bit 38 and calls only `0x4000_0000` to
`0x7fff_ffff` AGP direct. Which the chip does is unknown; the TIO AEGIS reference would settle it. No shipped path needs it, since
radeon asks for a 32-bit mask.

## Configuration cycles

The PROM's configuration methods for a TIOCA bus are `0xffb7b620` (read, with its access at `0xffb7b850`) and `0xffb7ba10` (write),
and both build the address with `0xffb7b520` (established, listing). Every one passes bus 0 and device 0, so the address is
`window + 0x101_0000 + function << 8 + register`, the function being a byte of the device record. `0xffb7b520` also has an arm for a
nonzero bus, building `window + 0x200_0000 + bus << 16 + ...` (a Type 1 cycle), which no caller reaches. The read accepts 1, 2, 4
and 8 bytes and the write 1, 2 and 4 (an 8-byte write stores nothing); no caller of an 8-byte read was found. Which bits of the
device field the bridge decodes for a device other than 0 is unknown; the PROM only sets bit 16.

On a function with class code `0x030000` (VGA), `tioca_pci_init` sets a byte at bus record `+616` after sizing the BARs and saves
command bits 1:0 at `+618` (`0xffb7ae7c` to `0xffb7aeb0`, class test `0xffb3e6a0`). While it is set the write method forces bits 1:0 of
a store to offset 4 to 1 and remembers what the caller asked for, and the read method reports the remembered bits (established). So
an operating system going through SAL cannot turn the card's I/O and memory decoding off. That this is the PV908234 ATI workaround
is inferred.

The interrupt line byte (`0x3c`) reaches the card the same way: the generic set-up (`0xffb3ede0`) reads the pin at `0x3d`, gets a
record from the bus's interrupt method and writes its irq as one byte through the write method (established: the TIOCA's method table
at `0xffc2b0b8` holds the interrupt method at `+0x58`, the read at `+0x70`, the write at `+0x80` and the error handler at `+0x90`).

## Interrupts and pins

- **Pin to line (established for the PROM).** The allocator `0xffb7cf30` takes the function's interrupt pin byte and creates its
  record in `0xffb7cce0`: pin 1 (INTA) is line A, pin 2 (INTB) is line B, and pins 3 and 4 are refused with a message and no
  interrupt. There is no swizzle, which fits a bus with one device. That the board wires the card's INTA to line A and INTB to line B
  is inferred from this.
- **Destination.** `inta_dest_addr`, `intb_dest_addr` and `err_int_dest_addr` hold the vector in bits 63:56 and the address in 53:3
  (established, SGI's list). The PROM points them at a TIO interrupt slot's trigger.
- **What goes to the trigger.** SGI's list gives a TIO slot trigger (`TIO_INTn`) a vector in bits 7:0 and a send bit 8, and Linux's
  forced TIOCE interrupt stores `0x100 | vector` to one
  ([TIO interrupts](../tio/README.md#interrupts-established-unless-marked), inferred). So the message the bridge sends probably carries the vector in the
  low byte and not in the register's position (inferred). The exact data a TIOCA sends is unknown.
- **Error interrupt.** Unmasked bits of `int_status` raise vector `0x35`; the causes are the [register's fields](registers.md#register-int_status).
  Whether it behaves as a level or an edge, and whether a held pin sends again, are unknown.

## The PROM's error handler

`SN_SAL_IOIF_ERROR_INTERRUPT`, the one call Linux's handler makes, reaches `0xffb7bc00` for a TIOCA (method `+0x90`, `0xffb7cca0`);
the image calls it `tioca_error_intr_handler`. What follows is established from its listing.

1. It reads `int_status`, `first_error` and `mult_error` and drops bits 17 and 18, the two pin latches. With nothing else set it
   returns. It never clears those latches, which fits the real bridge that kept bit 17 across a restart (inferred).
2. A lone `pci_err` from an I/O read or write (command 2 or 3) at an address up to `0xffff`, with `pcierr_type` bits 49:40 showing only a
   master abort, is cleared without a message: `first_error` := 0, both aliases := 1.
3. Otherwise it prints a decode of each set bit and reads that cause's detail registers: `pcierr_type` and `pcierr_addr` (`pci_err`),
   the CRM packet words (`0x80`, `0x90`, `0x98`, `crm_pkterr`), `crm_tnumto` (`tnumto`: TNUM in 7:0, bit 9 set for a write) and
   `gart_err` (`gart_fetch_err`).
4. It then writes 0 to `first_error` and the bits it handled to `int_status_alias` and `mult_error_alias`.

`gart_err` holds the failed request's kind in bits 1:0 (0 AGP DMA read, 1 AGP DMA write, 2 PCI DMA read, 3 PCI DMA write) and its
address in bits 39:4. So the chip records which kind of request failed, AGP or PCI (inferred).

## GART (established, the provider)

- Aperture register: 10-bit field of size encoding (all ones for 4 MiB, one fewer low bit per doubling, zero for 4 GiB), a page size
  bit (set for 16 KiB), enable bits for AGP and PCI, and the bus base in place. The provider uses a 2 GiB aperture based at `0x80000000`.
- Table: a flat array of 8-byte entries in kernel memory (coherent, `GART_MEM_PARAM` set to 2, prefetch off), one per aperture page. The pointer register
  takes its coretalk address ORed with 1. An entry is the coretalk page address shifted right 12 with bit 63 valid.
- The bridge has eight translation buffer entries, `gart_tlb_addr[0..7]`, each with a valid bit 63 and a coretalk address in 55:0.
  Each caches 16 table entries (128 bytes): SGI's `tioca tlb` command (`0xffb26646`) shows each valid one as the 16 entries at that
  address and numbers them from the table base (established for the command; inferred for the chip). The eight
  `status1` `gart_tlb_val` bits (23:16) are presumably one per entry (inferred).
- The aperture's lower half (from `0x8000_0000`) is the AGP window and its upper half (from `0xc000_0000`) the PCI window. That
  `gart_ap_enb_agp` gates the first and `gart_ap_enb_pci` the second is inferred from the names; whether they gate by address or by
  request type ([`gart_err`](#the-proms-error-handler) shows the bridge tells them apart), and what an access does with its bit clear,
  are unknown.
- After changing entries the kernel flushes the GART TLB by setting a flush bit in control 2 and reading the register back, except that a
  coherent table needs no flush apart from the revision A erratum above.
- A GART fetch error is cleared through the alias registers of the status and multiple-error registers and enabled through the mask.

## What the SHub 1 PROM and the EFI do to it (Prism, read 2026-11-27)

The Prism's SHub 1 PROM touches the TIOCA in four places: a function probe during the TIO's late initialisation, the attach (error and status words cleared, `control1` and `control2`
trimmed, the internal arrays initialised), the error-interrupt set-up, and the PCI function probing with BAR sizing. The order and values are in
[the SHub 1 PROM page](../tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header) and
[section 15.3](../tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read). The EFI core has no TIOCA register code; it reaches the bus through SAL calls and
configuration cycles. The PROM writes `0x58` and `0x68` (all ones), `0x38` or `0x40` (the interrupt destination, by line), `0x48` (the error destination), `0x70` and `0x88` to `0xb8` (error words, set to zero or all ones), `0x78` (`int_mask`, to `0xffffffffffdfc01e`), and the internal arrays at `0x2_0000` to `0x2_3fff` and `0x3_0000` to `0x3_1fff`, which the kernel never touches. It makes read-modify-writes of `0x08` and `0x10`. It does not write `0x28`, `0x30`, `0xe0`, `0xe8` or `0x200`.
The PROM's initialisation code has been read. It reads `0x08` and `0x10` before writing them but only to keep the bits it does not change, and tests nothing in them, so it gives no reset value.

## Read on a real Prism

Both bridges of a Prism with a FireGL X3 on each were dumped with SGI's `errdmp` on 2026-11-01 (SAL 5.02), once after a
machine check and before the PROM had set them up (**warm-restart** values) and otherwise with Linux up. These are the contributor's unpublished reads, reported by the QEMU `sgi-origami` commit 6e48861c803c; the dumps are not held here. Field names are from SGI's register
list (Internal Support Tools 3.24, `sscope` 1.62.0, `tio_01_mmrs.pm`, sha256
`73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11`).

| Register | After the warm restart | With Linux up | Label |
|---|---|---|---|
| `control1` | `0x05f0_0000_0a7f` | `0x05f0_0000_0800` | inferred |
| `control2` | `0x611f_ff0c_0000_0000` | `0x6101_ff02_0000_0000` | inferred |
| `int_mask` | `0x3e_dff1` | `0x14_c000` | inferred |
| `status1` | `0x406e` with both pins idle, corelet 2 | `0xff_406e` after radeon ran | inferred |
| `status2` | `0x0388_c080_8080_8000` | the same | inferred |
| other named registers | 0 | | inferred |

- The idle status words decode as follows (inferred). `status1` `0x406e`: corelet 2, `inta_n` and `intb_n` high (the pins read
  inverted), credit available 6, space available `0x40`, no translation valid. `status2` `0x0388_c080_8080_8000`: PCI DMA read buffers 3,
  write buffers 8, queue 8; `pci_pio_op_stat` 1; AGP DMA read buffers `0x40`, write buffers `0x80`, queue `0x80`; graphics write buffers
  `0x80`, queue `0x80`, credit 0.
- `int_mask` has only the bits the interrupt status defines, 0, 4 to 12, 14, 15 and 17 to 21, together `0x3e_dff1`, and
  all of them read set after the restart: every interrupt starts masked. A cleared mask bit allows the interrupt
  (established, the list's note). That the PROM's `0xffff_ffff_ffdf_c01e` therefore keeps `0x1e_c010` is inferred.
- The bridge whose card had been drawing kept bit 17 (`INTA`) of `int_status` across the restart and read `0x2_0000`
  there in three dumps with the pin idle and interrupts still arriving (inferred). So the bit is a latch that does not
  hold back a later interrupt. The other bridge read 0, so a pin's rise may not be all the bit needs (unknown).
- The identification register's bit 0 is a fixed 1 (`READ_ONE`), and a store to `force_inta` or `force_intb` sends the
  pin's interrupt (established, list).
- `gart_ptr_table` holds the table address in bits 55:12 and `GART_PTR_VAL` in bit 0; `gart_aperature` bit 0 is
  `GART_AP_ENB_AGP` and bit 2 `GART_AP_ENB_PCI` (established, list).
- `agp_dma_addr_extn` has the node in bits 25:20 and the memory type in 28; `pci_dma_addr_extn` has the node in 25:12,
  the chiplet in 9:8, the upper node offset in 5:0 and the memory type in 28 (established, list). Linux's header gives the
  AGP register's node field two layouts; SGI's list supports 25:20 (inferred).
- The SHub 1 PROM, running the ROM of SGI's FireGL X3, reads I/O port `0x14`, which no card claims. Real machines boot
  with that card, so such a read is taken not to end in a bus error (inferred; reported by the QEMU `sgi-origami` commit
  647cca8ef96b).
- That setting bit 36 of `control2` empties the GART TLB's valid bits is inferred.
- Partial cache-line DMA writes are fatal in the TIO ([readings](../tio/README.md#read-on-a-real-prism)).

## Questions

- The AGP DMA address extension places a 16-bit node-id field at bit 20, which overlaps the one-bit "PIO memory type" the header puts at bit 28, and
  the header's own comment says bits 27:26 are unused. The PROM's decoder uses the 16-bit field and the provider a six-bit one ([above](#direct-dma-and-the-address-extension-registers)): [Altix I/O cross-check questions](../../questions/altix-io-sn2-cross-check.md#tioca-agp-dma-extension-overlap).
- Which Altix product carries a TIOCA (graphics, an AGP slot): [PIC versus TIO by product](../../questions/altix-io-sn2-cross-check.md#pic-versus-tio-by-product).
  The error interrupt name in the interrupt header is a TIOCA-specific vector, so the platform expected the chip in the field.
- Cold-reset values are **unknown** for every register (a real Prism gives [warm-restart values](#read-on-a-real-prism)). Neither the header, the provider nor the PROM states one, and the Prism kernel adds none. Route: the TIO AEGIS Programmers' Reference, which is not held (Library search 2026-12-13).

- Control 2 bit 36 (`gart_flush_tlb`): whether it clears itself after a flush. The Linux code sets it, reads `control2` back, and never waits for the bit to clear. Unknown; route: the TIO AEGIS reference. No shipped software waits on it.
- Control 1 bits 31:24 (`pio_addr_offset`): which PCI address a nonzero offset selects for the legacy memory window. The PROM refuses to map that window when the offset is nonzero. Unknown; route: the TIO AEGIS reference.
- Type 1 configuration cycles (window `0x200_0000`): no code read issues one ([configuration cycles](#configuration-cycles)). What the bridge does with one is unknown; route: the TIO AEGIS reference.
- Revision in the ID word: the header's constant gives revision A as 1, but the PROM takes the revision from the TIO, not from this word. What the chip reports in bits 31:28 of word 0 is unknown; route: the TIO AEGIS reference. No software tests it.
- Known error in the generated register file: `registers.md`'s `control1` note says the AGP path clears the calibration field and bit 6. The PROM sequence shows it writes bits 9:7 from the card's status and clears bit 6. The fix belongs in `registers.toml`, and a `defs-gen` run also rewrites the generated C header outside this directory, so it waits for that change.

## Access (registers.toml `access`)

The header gives no direction. What the code read supports:

| register | access | grade | basis |
|---|---|---|---|
| `control1`, `control2`, `int_mask` | rw | established | the provider sets and clears single bits by reading the register and writing it back; `control2` is also read back after a flush |
| `int_status_alias`, `mult_error_alias` | rw | established (write); inferred (clear-on-write) | the provider writes the one bit it wants cleared before unmasking GART fetch errors; readability unknown |
| `gart_aperature`, `gart_ptr_table` | rw | established (write); unknown (read) | written once each at GART setup |
| `agp_dma_addr_extn` | rw | established (read); unknown (write) | read by the 48-bit direct path |
| `id` | r | inferred | named as the identification word; Linux never reads it, the SHub 1 PROM reads it |
| `status1`, `status2` | r | inferred | named as status words; no code touches them |
| `int_status` | r | inferred | the SHub 1 PROM reads bit 0; the clear is the alias |
| `inta_dest_addr`, `intb_dest_addr`, `err_int_dest_addr`, `first_error`, `crm_pkterr_type_alias`, `crm_ct_error_detail_1`, `crm_ct_error_detail_2`, `crm_tnumto`, `gart_err`, `pcierr_addr` | rw | established (write); read unknown | only the SHub 1 PROM touches them, by writing; rw is the widest access |
| `pcierr_type` | rw | established | the SHub 1 PROM writes it and reads bits 49:40 after an error |
| every other register | unknown | unknown | no code read touches it |

The 12 registers nothing touches have access `unknown` in `registers.toml` and the generated headers. The direction of the registers recorded `rw` that Linux does not touch is not established. The grade `established` on every register row covers its name and offset only, not its direction or any field's behaviour.

### Access widths (established)

- **Registers:** every register is a 64-bit member of the header's struct. Linux reaches them only with 8-byte loads and stores (`readq`, `writeq` and the 64-bit set, clear and read helpers). The PROM stores them as 8 bytes and loads them as 8 bytes, except that it reads the identification word at offset 0 as 4 bytes in the corelet scan and as 8 bytes in its register dump; both must give the same low 32 bits ([PROM page](../tio/prom-access-shub1.md#3-corelet-probing-and-the-0xe020-test-established)). No access of another width to a register was found. What the hardware does with a 1, 2 or 4-byte register access is unknown.
- **The internal arrays** (`+0x2_0000` and `+0x3_0000`): 8-byte stores by the PROM; Linux never touches them.
- **Configuration space:** Linux reaches it through the standard SAL configuration calls with lengths of 1, 2 or 4 bytes, and the PROM's probe reads through the window are 2 bytes (the `ca_discover` probe, [PROM sequence, section 15.3](../tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read)); its function probing reads the vendor and device word at 4 bytes ([section 15.3](../tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read)) and the header type and capability list at 1 byte ([PROM sequence, section 4](../tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header)). The PROM's read method has an 8-byte arm with no caller found ([configuration cycles](#configuration-cycles)). Whether the bridge splits or widens an access is unknown (same page).
The Prism's kernel was read with Ghidra: its provider makes the same register stores and reads as the v5.3 source. That kernel is a community build, so this shows the mainline provider compiles to these stores, not what SGI shipped. The `sgi-agp` module was not read; it is the AGP half only and reaches the registers through the provider.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) (64 registers, 459 fields) |
| reset values | Cold reset unknown for every register; would be settled by the TIO AEGIS Programmers' Reference (not held, Library search 2026-12-13). Both bridges of a Prism held the [warm-restart values](#read-on-a-real-prism) before the PROM ran (inferred), and the PROM reads `control1` and `control2` only to keep their other bits |
| bring-up sequence | [PROM sequence](../tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header), [Linux register sequence](gart-and-agp.md#2-register-sequence-in-order) and [storage attach order](storage-attach-order.md#answer-in-short) |
| interrupts | [Destinations, pin to line, trigger data and the error interrupt](#interrupts-and-pins). Unknown: the data the bridge sends, whether a held pin sends again, and whether the error interrupt is a level or an edge; would be settled by the TIO AEGIS reference (not held; degraded Library search 2026-12-24) |
| DMA and descriptor formats | [Bus address map](#bus-address-map-established-tiocah), [direct DMA](#direct-dma-and-the-address-extension-registers) and [GART](#gart-established-the-provider) |
| byte order | Unknown: what each `control1` swap bit does to the byte lanes. The swap bits are system big-endian, AGP DMA, PCI DMA, PIO I/O, PIO memory and graphics write (bits 0 to 5); the header gives names only; would be settled by a register specification. No shipped software depends on it: the PROM clears `control1` bits 6:0 and Linux never sets a swap bit, so every path runs unswapped (established; the PROM clear is in the [PROM sequence](../tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header)) |
| error behaviour | Unknown: the data a processor load sees after a PCI master abort, whether a bus error is raised, and what a GART fetch error returns to the card; would be settled by the TIO specification (no copy found by the degraded Library search of 2026-12-24) or a capture. The causes, their detail registers and how firmware clears them are in [the PROM's error handler](#the-proms-error-handler); see also [GART fetch error handling](#gart-established-the-provider) and [what the code says it is](#what-the-code-says-it-is); see also [PIO windows](pio-windows.md#3-what-the-tioca-does-with-these-cycles) |
| timing and ordering | Unknown: whether a read through the bridge is ordered behind earlier posted writes, and what `status2` bit 47 reports (named, never read); would be settled by a register specification. PIO writes are posted, inferred from the barrier. See [PIO windows, what the bridge does with the cycles](pio-windows.md#3-what-the-tioca-does-with-these-cycles) and [posted writes and DMA completion](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | [The four erratum masks and the revision-A GART flush](#what-the-code-says-it-is) |
| software expectations | [What Radeon with AGPMODE=8 needs](gart-and-agp.md#4-what-radeon-with-agpmode8-needs-from-the-host-bridge), [PIO windows](pio-windows.md#4-what-radeon-and-vgacon-touch) and [storage attach order, Linux](storage-attach-order.md#2-linux-in-order-established) |
| pixel formats and arithmetic | Not applicable: the bridge moves AGP and PCI cycles as bytes and does not interpret pixels |
| algorithms | [GART aperture and entry format](#gart-established-the-provider) and [the bus address split](#bus-address-map-established-tiocah) |
| errata and driver workarounds | [Four erratum masks and PV930029 prefetch disable](#what-the-code-says-it-is) |
| board wiring | The PROM takes a card's INTA as line A and INTB as line B and refuses INTC and INTD ([pins](#interrupts-and-pins)); which physical slot pins reach which line is unknown and would be settled by the Prism board wiring diagram |

Checklist: complete

## SGI's IST register table

SGI's IST 3.24 disc carries a register table for the TIO, design revision 01, pinned by path in the root as
`ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/tio_01_mmrs.pm`. It gives names, addresses, fields and a reset column, but no
access direction and no width (widths are the widest aligned access that holds the fields). It is SGI's own design data, so what it
adds is rated established; where the shipped part's Linux header differs, the header is kept and the register's notes say so.
Its reset column is zero in all 13087 fields, including the part numbers of the identification registers that are
hard-wired to a nonzero value, so no reset value was taken from it.

All 71 TIOCA registers of the table are here (offsets are the node offset less `0x2000_0000`); the node's time stamp that
carries a CA name is in the TIO unit. Twelve diagnostic RAM ports have a write view and a read view at one address; the write
views are in the `maint_wrt` space. 22 field rows differ: bits the Linux header defines and the revision 01 table lacks (the
PCI arbiter time-out among them), and the node id fields of the two DMA address extension registers.

## Cold read

Last read at ec6df4fc47bc on 2026-12-28 against the QEMU `sgi-origami` model at 5fb15d52a5cb (`hw/pci-host/sgi-tioca.c`): 10
gaps fixed (the error handler, the method table, direct DMA and the address extensions, configuration cycles, the
command-register forcing, pin to line, the trigger data, the translation buffer, the status words, the reset values), 6
hardware-only, 20 model approximations.

Hardware-only gaps that remain, each with the TIO AEGIS reference as what would settle it: cold-reset values; the data sent for an
interrupt, repeats and the error line's level or edge; byte-swap effects, access splitting and register widths; master-abort data
and bus errors, the bridge's answer to a bad GART entry and posted-write ordering; which form of the AGP 48-bit extension the chip
takes and what a Type 1 cycle or a device above 0 does; what `pio_addr_offset` and the aperture enables select.

Where the model differs from this page or chooses where it says unknown:

- Reset takes the warm-restart values and clears `int_status`; one real bridge kept bit 17.
- `id` reads 0 in the revision field.
- `control1` swap bits are kept, logged and have no effect.
- The internal arrays take aligned 8-byte stores, discard them and refuse reads.
- The graphics write buffer, the Type 1 window and other unlisted offsets are refused with a decode error.
- The legacy memory window is refused while `control1` bits 31:24 are nonzero.
- Configuration cycles of 8 bytes, and cycles with no single one-hot device bit, are refused.
- Register accesses other than aligned 8-byte, except a 4-byte read of `id`, are refused.
- A card's INTC and INTD reach lines A and B; the PROM refuses those pins.
- An interrupt is one store of the vector in bits 63:56, the rest 0, once per rise. A TIO slot's fields put the vector in bits 7:0;
  the model's TIO reads bits 63:56, so the two agree with each other and probably not with the chip.
- `int_status` bits 19 and 20 are never set.
- The error line is a level; only the GART fetch error sets a bit, and a rise with no destination sends nothing.
- No translation buffer: `gart_tlb_addr` is storage, the eight `status1` valid bits set together, and `control2` bit 36 stays set.
- The aperture enable bits are ignored.
- A GART entry with bit 63 clear refuses the access and latches `int_status` bit 4.
- 64-bit packets other than type 1 are refused and bit 55 is ignored.
- AGP 48-bit and PCI 32-bit direct addresses outside the aperture are refused.
- An absent function or unclaimed I/O port reads all ones and latches no `pcierr_type` or `int_status` bit 0.
- A GART fetch error leaves `gart_err` 0, so firmware reports no source or address.
- A card's write of any length succeeds; a Prism's TIO takes a partial cache line as fatal.
