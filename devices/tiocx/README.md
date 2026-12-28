# TIOCX

Also known as / searched as: TIOCX, TIO CX, CX port, CX probe, `TIO_Issue_CX_Probe`, TIO clock reset, `SAL_SYSCTL_OP_TIO_JLCK_RST`, `TIO_JCLK_RST`, L1 request `0x200f`, corelet 3, `cxdev_control`, TIO FPGA port, RASC FPGA bus, SSP port (inferred), `tiocx.c`, `tiocx.h`, `cx_device`, Core Services bus.

Mode: **no-spec**. **Not a chip**: TIOCX is SGI's Linux driver bus for the FPGA port of a [TIO](../tio/README.md), which the driver calls the CX port (Unknown: what CX stands for; the driver, the header, the SHub 2 PROM's strings and a Library search give no expansion; an SGI TIO specification would settle it) at widget 3 of the
TIO's small windows. The kernel header and driver (linux-5.3 pin 4d856f72c10e, `tiocx.h` and `tiocx.c`) define a bus type `tiocx` whose devices are whatever FPGA bitstream is
loaded behind that port; drivers match on the widget part and manufacturer number found at offset 0 of the port's window. There is no register map of its own: the three ICE registers
and the corelet number the driver uses are in [../tio/registers.md](../tio/registers.md), and the procedure is on [the TIO page](../tio/README.md).

The window is the TIO's small window 3, node offset `0x3000_0000` (256 MiB). The word at offset 0 is read with 8 bytes and holds the revision in bits 31:28, the part number in 27:12 and the manufacturer number in 11:1 (established, `tiocx.c` and `xwidgetdev.h`, linux-5.3 pin 4d856f72c10e).

## What the driver establishes

- Only TIO nodes (odd NASID) whose I/O board type, asked from the controller, is one of the three FPGA-carrying board types the driver lists
  (a "SA", an "Athena" and a "Daytona" board type in the controller header; two of the three are brick types and one is a board type) are scanned. Those names are the controller's board-type constants; no product name is given.
  A TIO whose widget 3 reports part `0xce00` is a [TIOCE](../tioce/README.md) on the same port and is skipped.
- At attach the driver resets corelet 3, enables the conveyor and registers a device with the widget's part and manufacturer numbers. A part number of zero (the driver's "none") means no bitstream was seen: the SHub 2 firmware reads widget 3's identification word only when the credit status register reads 15 and the CX set-up call then succeeds, and takes it as zero when the credit test fails ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md#the-lookup-and-who-runs-it-established), established for the firmware), the SHub 1 PROM (Prism, SAL 5.04) applies the same credit test and then reads widget 3's word with an 8-byte load ([TIO PROM access, SHub 1](../tio/prom-access-shub1.md)), and the driver's reload path also yields zero when the clock reset fails. Such a device is still registered so user space can see the state. A bitstream counts as present when bits 3:0 of `0xb000_be18` read 15. The sysfs device is named for the NASID in decimal, a driver is matched on the part number alone and probed only if the manufacturer number matches too, and the control file `cxdev_control` reads back as NASID, part, manufacturer and board type in hex; writing needs `CAP_SYS_ADMIN`. The file accepts 1 (reset then reload), 2 (reload) and 3 (reset only) (`store_cxdev_control` in `tiocx.c`, linux-5.3 pin 4d856f72c10e).
- A corelet reset writes `1 << 3` to `0xb000_b100`, waits 2 ms, writes 0 and waits 2 ms. The conveyor switch read-modify-writes bit 61 of `0xb000_8100` and writes only if the bit is wrong. Both PROMs already clear that bit during TIO set-up unless the node's slot letter is `b` (`0xff4ca8e0` in SHub 2, `0xffaae050` in SHub 1), so the kernel normally finds the conveyor enabled (inferred).
- Interrupts for devices on the port are allocated through a firmware call that takes the TIO NASID, the widget, a kernel vector and a target. The only caller of `tiocx_irq_alloc` in the pinned kernel, the Core Services driver, asks three times for any vector (`-1`, `mbcs.c`), and `-1` picks from `0x3c` up ([TIO interrupt allocator](../tio/bridge-interrupts-prom.md#tio_intr_alloctio_nasid-irq-target_nasid-target_slice-record-0xff59b0d0-established)). The TIOCX error vector is `0x37`. Neither PROM's direct calls of the TIO interrupt allocator pass it: the calls are at `0xff59451c` and `0xff59495c` in `shub2snprom.bin` (allocator `0xff59b0d0`) and at `0xffb756bc` in `shub1snprom.bin` (allocator `0xffb79bb0`), all with `0x36` (snprom 10.54, established). So the firmware routes `0x37` only if the OS requests it through `SN_SAL_IOIF_INTERRUPT`; that no indirect call inside the firmware supplies it is inferred (in the SAL code of both images, `mov`/`adds` of the constant 55 appear only in a progress code and two interruption-vector stubs; a computed value would not show).
- DMA macros: the header also defines a DMA mask for an FPGA device (see below for what the driver actually uses), with two bits stripped (`TIOCX_DMA_ADDR` clears bits 37:36 and keeps only the low 56 bits; the header's comment calls this stripping the address-space bits); a TIOCX-to-TIOCX view
  keeps bits 35:0 and moves bits 55:38 up by two.

## The CX probe (Linux's TIO clock reset)

Linux's `SAL_SYSCTL_OP_TIO_JLCK_RST` and the PROMs' "CX set-up" are the same operation: ask the node's controller to probe the port. The work is done by the L1 over JTAG, not by the host.

**Host side** (established, snprom 10.54). The PROM sends L1 request `0x200f` to task 6 with no arguments and waits up to 20 s for one integer with status 0. It succeeds when that integer is 0; a transport or status error gives a negative value. SHub 1 does this at `0xffa80580` (framing at `0xffa7f6b0`), SHub 2 at `0xff492850` (`0xff491860`). A simulator CPU identity skips the request and returns 0. SAL operation 2 calls the SHub 1 routine and returns -3 if it is non-zero ([SN2 runtime](../../software/firmware/snprom/sal/sn2-runtime.md)). Each PROM's `tio_init` asks only when the whole 64-bit credit status word is 15 (SHub 1 `0xffaaee50`), while the widget scan and Linux test bits 3:0, so a belt state in bits 33:32 would make `tio_init` skip a port the others accept.

**L1 side** (established for L1 1.62.1, handler `0xceb50`, probe `TIO_Issue_CX_Probe` at `0x7bc98`; the SN2 L1 link page of the sysco repository at 7a28c49 names the same handler). The L1 refuses with status -104 unless the node's type field is 4. It replies status 0 and the probe result, or status -106 and the result when that is negative. The probe holds the JTAG lock and does all TIO register accesses over JTAG:

1. Write all ones to the four external I/O permission words (`0xb000_88a0` to `0xb000_88b8`), read the node ID (`0x9006_0e80`) for the NASID.
2. Save the three error-timeout words (`0xb000_0028` GMS error mask, `0xb000_0100` timeout pulse, `0xb000_0108` prescale), then set mask bits 38 and 43, prescale 0 and pulse 200.
3. Up to 10 times: read `0xb000_be18`; write 8 then 0 to `0xb000_b100` (corelet 3 reset); poll `0xb000_be18` until bits 3:0 are 15, at most 50 polls 10 ticks apart; read 8 bytes at offset `0x3000_0000` of the node over NUMAlink. A successful read ends the probe: the three words are restored and the result is 0.
4. After a failed attempt: reset the DCM on an Abacus blade (type `0x700`); load the JTAG instruction `TIO_JCLK_RST` then `TIO_BYPASS`; pulse `0xb000_b100` again; read `0xb000_8118` and clear bit 63 of each freeze probe word (`0xb000_8200 + 0x10 j`) whose bit j is set; write 0 to `0xb000_0000`, `0xb000_8000` and `0xb000_8060`.
5. After 10 failures the words are restored and the result is the last read's status.

So the JTAG clock reset is issued only on the retry path. On the Athena and IP71 bricks the probe does no more; on some chassis blade types it also checks a [TIOCE](../tioce/README.md) found on the port (link training and a clock flip-flop), which no FPGA path reaches.

Earlier L1s differ: 1.44.0 (IRIX 6.5.30 package) runs the same loop without the `TIO_JCLK_RST` step, and 1.40.5 reads first, pulses only on failure and has neither the permission writes nor the credit wait (established, disassembly listings in the sysco repository at 7a28c49).

Both PROM images hold messages for this port: "TIO CX", "CX PORT init failed. nasid 0x%x. rv= %d", and per-corelet "Nack", "Credit Overflow" and "Belt A/B Timeout" lines for corelets 0 to 3 (established).

## What sits behind the port

In the public Linux tree one driver binds to it, the FPGA Core Services driver, which matches part `0xfff0` or `0xf001` with manufacturer 1 and presents the [MBCS register block](../mbcs/README.md)
(established, `drivers/char/mbcs.c`). SGI's RASC user's guide (007-4718-007, printed pages 9 to 12) describes the port as the TIO's "SSP" and gives the packaging, see [RASC](../../platforms/sn2/rasc.md). That the SSP and the
driver's corelet 3 are the same port is **inferred**: the guide says the FPGA connects to the TIO's SSP port and the driver calls the FPGA port the CX port, and no text equates them; the L1's probe printing "SSP Status good" for a chip it finds on this port adds to that inference. Interrupts a bitstream raises
reach the host through vectors the firmware allocates per device (the driver asks for three, one per engine); the defined vector `0x37` is not used by the files read.

The exported helper `tiocx_dma_addr` (used by the Core Services driver) applies the TIO DMA view `PHYS_TO_TIODMA`, the view the TIO's other bridges use, and does not use the `TIOCX_DMA_ADDR` mask this page lists above
(established, `tiocx.c` and `mbcs.c`). The mask is defined and unused in the files read.

The vectors are ordinary TIO interrupts: the firmware takes one of the TIO's eight interrupt slots and hands back the address the device must write and the vector to send, which the Core Services driver stores in its engines ([TIO interrupt slots](../tio/bridge-interrupts-prom.md#the-address-one-slot-of-the-tios-own-interrupt-block-established)). That the port's FPGA writes that address the way a bridge does is inferred.

The shipped SN2 kernel (SLES 9 SP3, 2.6.5-7.244, symbol table read with `readelf`, not Ghidra; no function was decompiled) carries `tiocx_init`, `tiocx_match`, `cx_device_probe`, `tio_corelet_reset`,
`tiocx_reload`, `tiocx_irq_alloc`/`_free` and the exported `cx_*` registration functions, plus `show_cxdev_control` and `store_cxdev_control` (established: the code shipped). No `mbcs` symbol is in that kernel image: its configuration sets the Core Services driver as a module (`CONFIG_SGI_MBCS=m`) and the same release's kernel package carries `mbcs.ko` (established, see the [MBCS page](../mbcs/README.md)).

## Which products carry the port

From SGI's RASC user's guide (007-4718-007, printed pages 9 to 12; [RASC](../../platforms/sn2/rasc.md#packaging-established-guide)): the first-generation RASC brick, a peer-attached I/O brick whose TIO attaches to NUMAlink directly, and the RASC blade of the Altix 450 and 4700, which carries two computational FPGAs, each on the SSP of its own TIO (established, manual). The firmware's board-type names agree for the blade: the type the driver calls Daytona (`0x0800`) is the firmware's "ADblade" and the Abacus blade type `0x0700` is its "RAblade", also an FPGA blade though the driver does not scan it ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md)); that the Daytona type is the RASC blade is inferred. The driver's SA and Athena brick types (controller codes `0x5e` and `0x2b`) are the firmware's "SAbrick" and "Athena", but the [I/O chain page](../../platforms/sn2/altix-4700-io-chain.md#the-accepted-values-decoded-established-as-constants-the-product-readings-are-inferred) records the controller's own label for `0x5e` as "TIO Test Card"; that SA is the first-generation brick is inferred from the Kconfig text ("SABrick") and is weakened by that label. Which bitstreams load: SGI's Core Services (part `0xfff0` or `0xf001`, manufacturer 1) is the only one the public driver recognises; a customer algorithm is built around it and loaded by the host's device manager (guide, pages 13 and 167 to 176), and its content is not public. Whether any retail system shipped the brick is unknown.

## Open

- What "CX" stands for is **unknown**; an SGI TIO specification would settle it.
- Behaviour of the port with nothing loaded is **unknown** beyond the credit word reading 3 on a Prism's two TIOs ([TIO](../tio/README.md)): what a read of the window returns or raises, what bits 33:32 of `0xb000_be18` encode, and what accesses do while the conveyor is disabled. A TIO specification, or reads on a system with the port, would settle them.
- The reset values of the three ICE registers, the byte order inside a bitstream and the board wiring of the FPGA's interrupt and side-band signals are **unknown** (see the checklist).
- What a bitstream other than SGI's Core Services looks like on this port, and whether a retail system shipped the first-generation brick, are **unknown**; a customer bitstream or SGI shipping records would settle them. The board-type constants come from the controller header with no product name. Bitstream-dependent behaviour (reset values, the algorithm registers, the SSP packet format) is recorded as unknown on the [MBCS page](../mbcs/README.md) and in [the open questions](../../questions/tiocx-rasc-open.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [The three ICE registers the driver uses](../tio/registers.md#registers); TIOCX has no register map of its own and the block behind the port is [MBCS](../mbcs/registers.md#registers) |
| reset values | [Reset behaviour of the block behind the port](../mbcs/README.md#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [the corelet reset pulse](#what-the-driver-establishes). Unknown: the reset values of `0xb000_8100`, `0xb000_b100` and `0xb000_be18` (SGI's IST table gives 0 in its reset column for every TIO register, so it says nothing); a TIO specification would settle it |
| bring-up sequence | [The CX probe](#the-cx-probe-linuxs-tio-clock-reset) (firmware and L1), [What the driver establishes](#what-the-driver-establishes) (corelet reset, conveyor enable, device registration) and [the TIO procedure](../tio/README.md#registers-and-constants-the-code-names) |
| interrupts | [What sits behind the port](#what-sits-behind-the-port) (TIO interrupt slots) and [What the driver establishes](#what-the-driver-establishes) (error vector 0x37) |
| DMA and descriptor formats | [What the driver establishes](#what-the-driver-establishes) (DMA address macros) and [what sits behind the port](#what-sits-behind-the-port) (`tiocx_dma_addr`); engine descriptors are on the [MBCS page](../mbcs/README.md#how-software-drives-it-established-driver) |
| byte order | [Byte order of the host](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) (little-endian Itanium); byte order inside a bitstream is Unknown: no source states it (text search of 007-4718-007 for endian found none); would be settled by a bitstream test on hardware, see [MBCS byte order](../mbcs/README.md#behaviour-checklist) |
| error behaviour | [The CX probe](#the-cx-probe-linuxs-tio-clock-reset) (retries, error clearing, statuses), [What the driver establishes](#what-the-driver-establishes) (zero part number; error vector 0x37 routed by neither PROM on its own and requested by no driver read) |
| timing and ordering | [The CX probe](#the-cx-probe-linuxs-tio-clock-reset) (20 s reply wait, 10 attempts of 50 polls), the corelet reset delays in [What the driver establishes](#what-the-driver-establishes), [completion ordering and clocks of the block behind the port](../mbcs/README.md#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [Altix-wide posting rules](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | [Which products carry the port](#which-products-carry-the-port); the driver treats three board types alike; [L1 releases probe differently](#the-cx-probe-linuxs-tio-clock-reset); the RASC release differences are on the MBCS page ([2.20 additions](../mbcs/README.md#identification-established-driver-inferred-the-link-to-rasc), [register overlap up to 2.20](../mbcs/README.md#address-layout-established-header-and-driver)) |
| software expectations | [What the driver establishes](#what-the-driver-establishes), [the CX probe](#the-cx-probe-linuxs-tio-clock-reset) and [what sits behind the port](#what-sits-behind-the-port) |
| pixel formats and arithmetic | Not applicable: the bus carries whatever a bitstream defines; the driver and the Core Services block interpret no pixel data |
| algorithms | [DMA address transforms](#what-the-driver-establishes) (the `TIOCX_DMA_ADDR` and TIOCX-to-TIOCX macros); the bus layer computes no hash or filter |
| errata and driver workarounds | [The CX probe](#the-cx-probe-linuxs-tio-clock-reset) (the clock reset and error clearing between retries), [What the driver establishes](#what-the-driver-establishes) (a zero part number can also mean a failed probe) and the [Core Services driver's quirks](../mbcs/README.md#how-software-drives-it-established-driver) (a wrong completion flag cleared, an ignored interrupt allocation result) |
| board wiring | The TIO-to-FPGA SSP connection and the loader FPGA are in [RASC packaging](../../platforms/sn2/rasc.md#packaging-established-guide) and the board types in [What the driver establishes](#what-the-driver-establishes). Unknown: how the FPGA's interrupt and side-band signals are wired on each board; would be settled by a RASC blade or brick schematic, none of which is cited on this page. SGI also ships an "SSP PROM" image for the Athena brick (`athena` 1.17, for an XC18V04 configuration PROM; `sn2-l1-1.62.1-packages.md` in the sysco repository at 7a28c49), so that brick likely loads an FPGA from its own PROM (inferred) |

Checklist: complete

## SGI's IST register table

The TIO's register table ([what it is](../tio/README.md#sgis-ist-register-table)) has no register block for this
port beyond the TIO's own ICE registers, which are in the [TIO](../tio/registers.md) unit.

## Cold read

Last read at e333b37e408b on 2026-12-28: 5 gaps fixed, 5 hardware-only, 1 model approximation listed below. The QEMU read was `sgi-origami` 5fb15d52a5cb.

Fixed: the layout of the identification word, what the CX set-up and clock reset do on the host and L1 sides, the conveyor bit and credit tests in firmware, the interrupt slots behind the vectors, and the sysfs interface.

Model approximation: QEMU's `sgi-tio` has no FPGA port. `0xb000_be18` reads 3, so neither PROM nor Linux goes further; a read of the corelet 3 window returns 0; and `sgi-l1-sn2` does not answer request `0x200f`. A model of a loaded port needs the whole credit word to read 15, an identification word at window offset 0, a status 0, integer 0 reply to `0x200f`, one of the three board types from the controller, and the TIO interrupt slots.

Hardware-only: the ICE reset values; what an empty or disabled port does; the belt state bits; byte order inside a bitstream; the board wiring of the FPGA's interrupt and side-band signals. Also still unknown, for want of a document: what "CX" stands for, what other bitstreams look like and whether the first brick shipped.
