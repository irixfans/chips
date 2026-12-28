# OPTi FireLink 82C861 OHCI USB host controller (some Fuel system boards)

Also written Opti 82C861, OPTi 82C861 FireLink, "the OPTi USB chip" or PCI `1045:c861`; on the Fuel it is the alternative to the Lucent USS-312 (`11c1:5802`). PCI vendor `0x1045`, device `0xc861`. A two-port OpenHCI 1.0 USB host controller that OpenBSD reports at PCI device 5 of the Fuel's second XBridge head, in place of the [Lucent part](../lucent_ohci/README.md) that other Fuel boards carry. Mode: **spec-backed**, with a caveat: the OPTi data sheet held is preliminary and describes revision `0x01`, and SGI's part reports revision `0x10`.

"Data sheet p. N" below is the printed page of OPTi's *82C861/82C871 FireLink/FireBlast PCI-to-USB Bus Bridges*, document 912-2000-022, revision 2.0 (preliminary). The 82C871 is the same USB core with audio added. A fact cited to it is established for what the sheet describes; whether revision `0x10` differs is not known.

## Short answer

| Question | Answer | Grade |
|---|---|---|
| Identity and revision | vendor `0x1045`, device `0xc861`, class `0x0c0310`, PCI revision `0x10` on SGI's boards | established (two 2009 OpenBSD boot logs, apparently of the same Fuel on two dates, print "Opti 82C861" rev `0x10`; a 2011 log is a third capture, whose revision print was not recorded here; ids and class in the data sheet pp. 19 to 20). The data sheet's revision default is `0x01` |
| Placement | widget 15 (XBridge head F), bus 0, device 5, function 0, the same place as the Lucent part on the Origin 300 | established (OpenBSD logs: `ohci0 at pci1 dev 5 function 0`, `pci1` is the head at widget 15) |
| Which Fuel boards | at least a 600 MHz R14000 Fuel with 4 MB secondary cache and an Odyssey graphics board; and a package marked "OPTi FireLink 82C861" on the IP34 board `030-1707-005` revision B in a published photograph. The IP34 `030-1707-003` revision G of another Fuel has the Lucent part. | established for the three observations (the first from both 2009 OpenBSD Fuel logs, which print R14000 600 MHz, a 4096 KB L2 and "Odyssey" revision 11 at widget 13: OpenBSD on SGI story, part 5); the board revision of the OpenBSD Fuels is **unknown** |
| OHCI revision | `HcRevision` resets to `0x110`: OpenHCI 1.0 with the legacy-support bit set | established (data sheet p. 23; OpenBSD prints "version 1.0, legacy support" for the Fuel) |
| Interrupt | INTA to bridge input 5 | INTA established (data sheet p. 21); input 5 is the number OpenBSD derives from the pin and device number and prints as "irq 5" (established); delivery is shown by a USB keyboard and a mass-storage stick working on a Fuel with this part |
| Root-hub ports | two, wired on the Fuel to two USB-A rear connectors | two ports established (data sheet p. 27, `NDP` = 2; OpenBSD attached a stick at "uhub0 port 2"); connectors established ([placement page](../../platforms/ip35/usb-ohci.md)) |
| IRIX special case | IRIX and the IP35 PROM both force configuration byte `0x52` of this part to `6` | established; the data sheet marks the byte reserved, so its effect is **unknown** |

## What IRIX and the PROM do for this part

- **Attach.** IRIX 6.5.30's `usb_attach` attaches by class code `0x0c0310`, so this part needs no table entry to be driven. Its one id-specific step is for `1045:c861`: read configuration byte `0x52` and write `6` when it is not `6` ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), attach table, step 3; `usb_irix.o` 0x1d4 to 0x254, read in full).
- **PROM.** The IP35 PROM 6.210 CPU segment (address = `0x1fc00000` plus the offset) compares the identification dword `0xc8611045` at `0x1fc48508`. On a match it reads the 32-bit configuration dword at offset `0x50` of the device, and when byte `0x52` (bits 23:16) is not `6` writes the dword back with that byte replaced by `6` (`0x1fc4854c` to `0x1fc485d8`). The write puts the other three bytes of that dword, the host feature control and interrupt assignment registers at `0x50` and `0x51`, back as read. It gets there after the USB component record is built (the compare at `0x1fc48310` sends this id to that builder first). Established for the block; the PROM's other uses of the id were not followed. The two writes agree. The I/O PROM's stand-alone USB driver lists this id with the Lucent ids under one attach callback ([Lucent page](../lucent_ohci/README.md)); that image (`0xc000000013000000`) gives `1045:c861`, the two Lucent ids and NEC's `1033:0035` one table entry each, at `0xc000000013125ad8` to `0xc000000013125b37`, all naming the attach routine at `0xc000000013075044`. No other instruction or word in the image builds or holds `0xc861`, so the I/O PROM has no OPTi-only code and does not repeat the write (inferred: from a scan of the image, not a reading of the whole driver). It relies on the CPU PROM having done it.
- **Component record.** The same PROM routine that handles the Lucent id builds the USB component record for this id (type 34, the builder at `0x1fc46470`); see [the placement page](../../platforms/ip35/usb-ohci.md). The OPTi id reaches that builder: the compare at `0x1fc48318` leaves the `0xc8611045` path when the id differs, and for the OPTi id the unconditional branch at `0x1fc48320` goes to `0x1fc484bc`, which calls the builder at `0x1fc484fc` and then tests the same id again at `0x1fc48508` (established, disassembly of the 6.210 CPU segment).
- **No bridge change.** `xbridge_attach` raises the bridge's PCI retry hold interval and a Hub timeout field only for the two Lucent ids; this part gets neither ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), last section). Whether the OPTi part needs them is **unknown**; OpenBSD does not apply them to it either and a USB keyboard and a mass-storage device worked on a Fuel with this part (OpenBSD developer story, part 5, entries of 2009-05-03).

The data sheet lays out configuration `0x50` to `0x53` as host feature control, interrupt assignment and two reserved bytes (pp. 21 to 22), so the write lands in a byte it calls reserved. What `6` selects in revision `0x10` is **unknown**; a later revision of the data sheet would settle it.

## Register map

PCI configuration (data sheet pp. 19 to 22, established). Unlisted bytes are reserved and default to zero.

| Offset | Register | Reset | Notes |
|---|---|---|---|
| `0x00`, `0x02` | vendor, device | `0x1045`, `0xc861` | read only |
| `0x04` | Command | `0x0000` | bit 0 I/O, bit 1 memory, bit 2 bus master, bit 6 parity error response, bit 8 SERR; the rest read zero |
| `0x06` | Status | `0x0280` | fast back-to-back and medium DEVSEL; error bits below |
| `0x08` | revision | `0x01` | `0x10` on SGI's boards |
| `0x09` | class | `0x0c0310` | read only |
| `0x0c`, `0x0d` | cache line size, latency timer | `0` | read/write |
| `0x10` | BAR 0 | `0` | 32-bit memory, not prefetchable, 4 KB |
| `0x2c`, `0x2e` | subsystem vendor, subsystem id | `0` | writable until bit 3 of `0x50` is set |
| `0x3c`, `0x3d` | interrupt line, pin | `0`, `1` | pin INTA |
| `0x3e`, `0x3f` | Min_Gnt, Max_Lat | `0` | read only |
| `0x4e` | I2C control | `0` | bit 0 enable, 1 clock out, 2 data out, 3 and 4 read back clock and data |
| `0x50` | host feature control | `0` | bit 0 disables port 1, bit 1 disables port 2, bit 2 CLKRUN#, bit 3 makes the subsystem vendor id read only |
| `0x51` | interrupt assignment | `0x01` | bits 4:0 pick the line for OPTi's IRQ driveback, bit 6 enables driveback, bit 7 picks the host chipset type |
| `0x54` | IRQ driveback address | `0x33333330` | bits 1:0 read zero |
| `0x6c` | test mode enable | `0` | |

The data sheet puts `0x40` to `0x43` down as test registers that must not be written.

The memory window holds the OpenHCI 1.0a operational registers from `HcRevision` at `0x00` to `HcRhPortStatus2` at `0x58`, and the four legacy-support registers at `0x100` (`HceControl`), `0x104` (`HceInput`), `0x108` (`HceOutput`) and `0x10c` (`HceStatus`), with the bit layouts of OpenHCI Appendix B (data sheet pp. 23 to 34, established). Offsets and fields are those of the [Lucent page](../lucent_ohci/registers.md). Where this part departs:

- `HcInterruptStatus` bit 4, unrecoverable error, is not implemented: hard-wired to zero and writes ignored. The same bit is reserved in the enable and disable registers (pp. 24 to 25).
- `HcControl` bit 9, remote wakeup connected, is hard-wired to zero, and bit 10, remote wakeup enable, is ignored (p. 23). Bit 8 routes the interrupts to SMI# instead of INTA#.
- `HcRhStatus` bit 0 reads zero (no local power status); written, it is ClearGlobalPower (p. 28).
- With legacy emulation enabled the part also decodes I/O ports `0x60` and `0x64`; a read of `0x60` clears OutputFull, a write of `0x60` or `0x64` sets InputFull and records which port in CmdData (p. 18). The sheet's table gives the `0x64` write as clearing InputFull, which contradicts its own register description; setting it is inferred.

IRIX maps only `0x94` bytes of the window, so it never touches the legacy registers (established).

## Reset values

PCI RESET#, held at least 1 microsecond, resets the part (data sheet p. 8 pin description). Configuration resets are in the [register map](#register-map). Operational registers reset to zero except (data sheet pp. 23 to 27, established):

| Register | Reset | Notes |
|---|---|---|
| `HcRevision` | `0x00000110` | |
| `HcFmInterval` | `0x00002edf` | FSLargestDataPacket zero |
| `HcLSThreshold` | `0` | OpenHCI gives `0x628`; the sheet prints zero |
| `HcRhDescriptorA` | `0x01000002` | two ports; power switched, global mode, global over-current reporting; power-good time 2 ms |
| `HcRhDescriptorB` | `0` | |

`HcRhDescriptorB` bits 15:1 are DeviceRemovable and bits 31:17 the port power control mask (p. 28). The sheet's DeviceRemovable description says 1 means removable, against OpenHCI and its own port status footnote, which treats a set bit as not removable; the OpenHCI sense is inferred.

The IP35 PROM's configuration check expects Command and Status `0x02800000` and BAR 0 zero from this id, which agrees with the sheet ([PIC note](../pic/notes/prom-pci-config-reset-diagnostic.md), inferred there). IRIX resets the controller and writes `HcControl` to zero before any other write, so it relies on no operational reset value except the fields it overwrites ([driver page](../../software/kernel/ip35/usb-ohci-driver.md#controller-bring-up-in-order-usb_ohci_bus_attach-0x218-to-0x74c-read-in-full)).

## Bring-up sequence

- The CPU PROM, when it builds the USB component record, forces configuration byte `0x52` to 6. IRIX attaches by class code, forces the same byte if the PROM did not, then runs the ordinary OHCI bring-up (controller reset, `HcControl` zero, communication area, frame interval fix-up, operational state, interrupt enable, root hub power) on this part exactly as on the Lucent one ([driver page](../../software/kernel/ip35/usb-ohci-driver.md), established; OpenHCI section 5.1.1).
- The data sheet asks for nothing beyond PCI set-up (memory space and bus master enables) before the OpenHCI sequence. It has no clock or power enable register; the USB clock is an input pin, normally 48 MHz.
- Root hub: the sheet says `HcRhDescriptorA` bits 8 to 12 should be written for the board's switching and over-current circuits, that bits 8 and 11 (the two per-port modes) should be written 0, and that the power-good time should always be written non-zero (p. 27). IRIX writes `0x900`, which sets both per-port bits and a zero time ([driver page](../../software/kernel/ip35/usb-ohci-driver.md)). Whether the per-port modes work on this part is **unknown**; a later data sheet revision, or a port status read on a Fuel after IRIX powers a port, would settle it.

## Interrupts

- INTA#, level. A status bit, its enable and MasterInterruptEnable must all be set (OpenHCI section 6.5). Status bits are write-one-to-clear; enable and disable set and clear by writing 1 (data sheet pp. 24 to 25, established).
- Sources: scheduling overrun (bit 0), writeback done head (1), start of frame (2), resume detect (3), frame number overflow (5), root hub status change (6), ownership change (30). There is no unrecoverable-error interrupt. IRIX sets bit 4 in its enable word `0xc000001b`; on this part that does nothing.
- SchedulingOverrunCount, `HcCommandStatus` bits 17:16, counts each overrun and wraps from 3 to 0 (p. 24).
- `HcControl` bit 8 moves the interrupt to the SMI# pin. IRIX never sets it or hands over ownership (driver page, bring-up table row 3). Whether SMI# is wired on the Fuel is **unknown**; a board schematic would settle it.
- Board: single function, bridge input 5 (see the [Short answer](#short-answer)). Configuration `0x51` only steers OPTi's own driveback scheme, off by default, so it does not affect INTA# (inferred from p. 22).

## DMA and descriptor formats

- A 32-bit PCI bus master that walks the OpenHCI communication area, endpoint descriptors and transfer descriptors (OpenHCI sections 4.2 to 4.4), enabled by Command bit 2. `HcHCCA` holds bits 31:8, so the area is 256-byte aligned; descriptor pointers hold bits 31:4 (data sheet pp. 25 to 26, established). Formats are the specification's and not repeated here.
- IRIX allocates them with the same mapping flags for every OHCI part ([driver page](../../software/kernel/ip35/usb-ohci-driver.md#dma-which-memory-is-swapped)).
- List processing may differ from the specification with full-speed devices: see [Errata and driver workarounds](#errata-and-driver-workarounds).

## Byte order

- The part is an ordinary little-endian PCI device. The data sheet's configuration and operational registers hold no byte-order option (established).
- IRIX reads and writes the registers as 32-bit words with the bridge's word-values setting, writes descriptors as host words with no endian flag on the communication area, and maps control and interrupt data as byte streams ([platform page](../../platforms/ip35/usb-ohci.md), answer row 4b). The flags are established; the byte order they produce at the bridge is inferred. OpenBSD instead sets both swap bits. Either way it is a bridge setting, the same as for the Lucent part.

## Error behaviour

- Transfer errors write a condition code into the transfer descriptor (OpenHCI sections 4.3.1.3.6 and 4.3.3).
- PCI errors are recorded in Status, each write-one-to-clear (data sheet p. 20, established): detected parity (bit 15, set even with parity response off), signalled SERR# (14), received master abort (13), received target abort (12), signalled target abort (11), data parity reported (8, needs Command bit 6). SERR# is driven only with Command bit 8.
- The part cannot raise the OpenHCI unrecoverable-error interrupt, so a driver learns of a failed DMA only from those Status bits.
- What the controller does with its lists after a master or target abort (carries on, halts, writes a condition code) is **unknown**; the data sheet does not say, and a read of `HcControl` and `HcCommandStatus` after a DMA to an unmapped address on a Fuel would settle it.

## Timing and ordering

- The frame timer counts 12 MHz bit times. `HcFmRemaining` (14 bits) counts down while operational, loads on entry to operational and reloads from FrameInterval at zero; `HcFmNumber` (16 bits, read only) increments on each reload (data sheet pp. 26 to 27, established). The sheet's "rolls over from FFFh" is a misprint for `0xffff`, the field width (inferred).
- Port power switching takes effect within 2 ms (p. 27). The controller reset bit clears itself when the reset is done; the sheet gives no time, OpenHCI allows 10 microseconds, and IRIX waits 10 microseconds.
- IRIX waits 10 ms in the USB reset state before going operational, then up to 2 ms for the frame number to move (driver page).

## Revision differences

- The data sheet (preliminary, revision 2.0) gives PCI revision `0x01`; SGI's part reads `0x10` (both established). Apple's driver applies its OPTi workaround to revisions `0x00` to `0x1f`, so it covers both.
- What revision `0x10` changed, including whether configuration byte `0x52` became a real register there, is **unknown**; a later data sheet or an OPTi errata sheet would settle it. Neither is held.

## Software expectations

- IRIX, the PROM and OpenBSD: [What IRIX and the PROM do for this part](#what-irix-and-the-prom-do-for-this-part) and the [driver page](../../software/kernel/ip35/usb-ohci-driver.md).
- IRIX reads the port count from `HcRhDescriptorA` and reads back the power bit after setting it on each port, giving up after 1 s.
- Linux matches the id and only logs "OPTi workarounds unavailable" (`drivers/usb/host/ohci-pci.c` at `db2ddb87143519e20a95aa36c60b36107b736a58`, lines 55 to 66 and 203 to 205).

## Errata and driver workarounds

- IRIX and the CPU PROM write configuration byte `0x52` = 6 (established).
- Apple's OHCI driver carries the one published workaround with content (`opensource-apple/IOUSBFamily` at `7fec39743a5f05254c7e5366d9b0223ecc5dce71`: the errata table in `IOUSBController_Errata.cpp`, the code in `AppleUSBOHCI_Optifixes.cpp` and `AppleUSBOHCI_UIM.cpp`; established as driver behaviour). It calls it the LSHS fix and, on this part:
  - runs full-speed control endpoints from the bulk list, leaves the bulk list enable off, and links the end of the control list to the bulk list head;
  - adds 27 dummy endpoint descriptors, each with one dummy transfer, after the control list and after each of the eight 8 ms interrupt queues;
  - polls full-speed interrupt endpoints more often than every 8 ms;
  - requeues each dummy transfer when it completes and sets ControlListFilled again.
  That the silicon mishandles the bulk list or mixed-speed scheduling is inferred from this. IRIX does none of it and uses the lists normally.
- Whether the byte `0x52` setting is what lets IRIX do without that workaround is **unknown**; the same data sheet revision or errata sheet would settle it.
- IRIX applies the PCI retry hold change to the Lucent ids only. Whether this part needs it is **unknown**; OpenBSD does not apply it either, a keyboard and a mass-storage device worked on a Fuel with this part, and an IRIX console log from such a Fuel would show whether IRIX ran on it unaided.

## Board wiring

- Placement and interrupt are in the [Short answer](#short-answer): widget 15, bus 0, device 5, function 0, bridge input 5.
- The part gives each port a power-on output (PWRON1, PWRON2), an over-current input (PWRFLT1, PWRFLT2, polarity set by a strap) and a power-good input, and takes a 48 MHz USB clock (data sheet pin list, established). PWRGD1 and the two test pins also select 5 V or 3.3 V PCI (p. 14).
- The Fuel guide describes two USB-A ports on a USS-312 (the Lucent part), so it does not describe a board carrying this chip; the photographed IP34 `030-1707-005` revision B board shows this package (placement page, [Fuel section](../../platforms/ip35/usb-ohci.md#fuel-ip34)).
- Which of the power and over-current pins that board connects, and which port drives which connector, is **unknown**; a board schematic would settle it.

## Not known

| What | What would settle it |
|---|---|
| What configuration byte `0x52` does, and whether it replaces Apple's list workaround | a data sheet or errata sheet for revision `0x10` |
| What revision `0x10` changes from the sheet's `0x01` | the same |
| Whether the per-port power and over-current modes IRIX selects work | a later data sheet, or port status on a Fuel after IRIX powers a port |
| What the controller does after a PCI abort during DMA | a read of the controller state after a DMA to an unmapped address |
| Whether the part needs the Lucent retry hold change | an IRIX console log from a Fuel with this part |
| Which Fuel board revisions carry which part | more Fuel inventories that print vendor and device ids, or board photographs |
| How the board wires port power, over-current, SMI# and the two connectors | a board schematic |

Sources: the OPTi data sheet above; OpenBSD on SGI story, part 5 ("Hardware galore"), the 2009-04-20 and 2009-05-03 Fuel logs; Miod Vallat's Fuel page, the OpenBSD 4.9-current dmesg of 2011-04-23; OpenBSD `sys/dev/usb/ohci.c` and `sys/arch/sgi/xbow/xbridge.c` (both at `2df91d80c104636deeef8124252ddd5951b55fbf`); OpenHCI 1.0a; a published photograph of the IP34 `030-1707-005` revision B board (graphica.com.au, 2021-11, `fuel-system-board-030-1707-005-rev-b-01.jpg`), the package near the rear connectors read as "OPTi FireLink 82C861"; IRIX 6.5.30 `usb_irix.o`; IP35 PROM 6.210.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): a USB host controller applies no pixel format, and the only computations it performs (USB CRCs and the frame timing counters) are internal and not software-visible beyond the error codes above.

Checklist: complete

Not yet independently reviewed.

## Cold read

Last read at af792bb48c49 on 2026-12-28, against the `lucent-ohci` model, the nearest one: 6 gaps fixed, 7 hardware-only, 8 model approximations listed below.

Hardware-only, or needing a document not held: the rows of [Not known](#not-known).

- No OPTi model: `baseio_build_fuel` puts `lucent-ohci` on the rev G board only, so the id, the configuration registers from `0x4e`, the PROM's `0x52` write and the component record are not modelled.
- Window: the OHCI core's memory region is 256 bytes with no legacy registers or I/O port decode; the part's BAR is 4 KB.
- PCI Status: the model reads `0x0200`; the part resets to `0x0280`, and Min_Gnt, Max_Lat and subsystem ids read zero.
- Unrecoverable error: the core raises it and sets Detected Parity; this part has no such interrupt and records master or target abort in Status.
- Root hub power-on: the part's descriptor words are `0x01000002` and `0`, global switching; the Lucent words differ.
- `HcLSThreshold`: the core resets it to `0x628`; the sheet prints zero.
- Remote wakeup: the core keeps `HcControl` bits 9 and 10; the part hard-wires bit 9 to zero and ignores bit 10.
- `HcFmNumber`: the Lucent overlay keeps a driver write while not operational; this sheet calls the field read only.
