# AT&T/Lucent 11C1:5802 two-port OHCI USB host controller

The part is a two-port USB host controller with an OpenHCI register interface, PCI vendor `0x11c1`, device `0x5802`.
The public IRIX hardware inventory of an Origin 300 IO-8 lists it at PCI device 5 and names its interface as OHCI.
Its register and identity constants are in [devices/lucent_ohci/registers.md](registers.md), generated from
[devices/lucent_ohci/registers.toml](registers.toml). Each item there carries its grade and its source.

Also searched as: Lucent USS-312, USS-302, USS312MC, USS312TC, AT&T/Lucent USB 2-port, `11c1:5802`, `11c1:5801`, OpenHCI, OHCI USB 1.1 host
controller, Origin 300 USB, Fuel USB.

## What the contract rests on

Three kinds of source are held. The OpenHCI 1.0a specification gives the driver-visible behaviour and the reset values the
specification states. The Lucent USS-312 datasheet gives the PCI configuration values and the low-speed threshold reset.
The IO-8 board test in the stock PROM diagnostics gives what the board's own check requires of the registers. The board
test is established. It shows what the diagnostic demands, not what the part does, so every fact taken only
from it is inferred.

The register offsets used here are confirmed by the USS-312 data sheet's register tables (Tables 31, 40, 42, 45 and 46 give offsets 10h, 34h, 3Ch, 48h and 4Ch) and match the word indexes the board test names in its messages, multiplied by four.

## Where it sits and what software does to it

The public IRIX `hinv` capture that gives the identity lists the vendor and device as decimal 4545 and 22530 (`0x11c1:0x5802`) at PCI
device 5 and names the interface OHCI (established). Online Diagnostics `108-0286-007`, printed pages 2-30 to 2-32, defines the `olusb`
host-controller and optional inventory tests for IP45. The published manuals give the section selection and pass or fail accounting of
the IO-8 board test but not its USB register sequence or expected values, so those stay software expectations from its disassembly.

- **Placement** (established). Widget 15 (XBridge head F), bus 0, PCI device 5, function 0, on the Origin 300 and, in one Fuel inventory, on the Fuel. Two OpenBSD boots of an Origin 300 print `"AT&T/Lucent USB 2-port" rev 0x10: irq 5, version 1.0, legacy support`, so the PCI revision is `0x10` (revision C in the USS-312 data sheet's Revision ID table), the OHCI revision is 1.0 and the legacy-support bit is set. Both boots print `irq 5` (established); the number is the bridge interrupt input OpenBSD derives from the device number, so that input is established (see Interrupts). Details, the connectors and the other machines: [platforms/ip35/usb-ohci.md](../../platforms/ip35/usb-ohci.md). The Fuel Hardware User's Guide (007-4480-001, appendix A) names the part a USS-312 behind a 32-bit, 33 MHz PCI interface.
- **Firmware register set-up** (established, read from the I/O PROM's USB driver; [below](#what-the-firmwares-usb-driver-does)). It follows the same driver family as IRIX with differences in the reset sequence and the interrupt enable.
- **IRIX register set-up** (established, [the driver page](../../software/kernel/ip35/usb-ohci-driver.md)). `HcRhDescriptorA` is written `0x900` (per-port power switching, per-port over-current reporting, power-on-to-power-good time zero; the USS-312 reset word above is `0x10000902`, so the mode bits are written as they reset and the time is cleared) and `HcRhDescriptorB` `0xffff0000`. Every port's power is cleared, then set one port at a time. `FSLargestDataPacket` is set from the frame interval by the specification's formula (OpenHCI 1.0a section 5.4), which this part's reset value of zero (Table 40) needs.
- **Bridge workaround** (established, from the code). IRIX raises the bridge's PCI retry hold field (bits 20:16 of the bus timeout register) to 4 and replaces the 23-bit read-response prescale field of the Hub's crosstalk timeout register (bits 54:32 of `II_IXTT`, [bedrock_ii](../bedrock_ii/registers.md), reset all ones) with `0x4e20` when it finds `11c1:5801` or `11c1:5802` on a bus. OpenBSD does only the retry hold part, with the comment that the USS-302 and USS-312 need a larger retry hold. Both fields are bridge-side and Hub-side timers, not part registers, and IRIX prints the new values on its console. Why the part needs them is **unknown**: no held document gives the cause, and the public IRIX 6.5.7 tree holds no XBridge driver. A bus trace of programmed reads to the part with the Bridge default retry hold (1) would settle it.
- **Byte order** (established for the flags, inferred effect). Registers are accessed as 32-bit words through base address register 0 with the bridge's word-values setting. The communication area, endpoint descriptors and transfer descriptors are mapped with no endian flag; control and interrupt packet data is byte-stream memory; no mapping call was found for bulk or isochronous buffers. If the bridge leaves its swap bits clear, a part driven this way sees a big-endian host's descriptor words as their numeric values (inferred).

## What the firmware's USB driver does

The BaseIO monitor inside IP35 PROM 6.210 (`ip35prom.img`, SHA-256 `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`; the
monitor is a gzip stream at offset `0x8cbb0`, loaded at `0xc000000013000000`) has its own OHCI driver. Its PCI attach callback
(`0xc000000013075050`), bus attach and root-hub routines write nothing to the part's PCI configuration space (the callback's generic
library callees were not read), and the driver reaches the part by 32-bit accesses to a map of the first `0x94` bytes of base
address register 0, so it never touches the legacy registers (established).

The bus attach routine (`0xc000000013073cd8`) does this, in order (established):

1. Write `HcInterruptDisable` = `0xffffffff` and `HcControl` = 0, wait 10 ms, read `HcControl`.
2. Write `HcCommandStatus` = `0xffffffff` (HostControllerReset with the two list-filled and ownership-change bits) and wait 10 ms.
3. Require `HcControl` to read UsbSuspend (state bits `11`), polling up to ten times 1 ms apart, else the attach fails.
4. Move to UsbResume, wait 5 ms, and require the state to read back as UsbResume. (From UsbReset it first waits 10 ms and writes UsbSuspend.)
5. Write `HcHCCA`, then `HcControl` = `0x1c`: periodic, isochronous and control lists enabled, state UsbReset.
6. Read `HcFmInterval` and write it back with FSLargestDataPacket = `(6 x FI - 1260) / 7`; write `HcPeriodicStart` = `9 x FI / 10`.
7. Set UsbOperational, then require `HcFmNumber` to be non-zero 1 ms later, else the attach fails. (The message says 2 ms; there is one read after the move.)
8. Write `HcInterruptStatus` = `0xffffffff`; set `0x4000001b` in `HcInterruptEnable` (ownership change, scheduling overrun, writeback done head,
   resume detect, unrecoverable error). The master enable, bit 31, is not set.

The root-hub routine (`0xc000000013073078`) writes `HcRhDescriptorA` = `0x900` and `HcRhDescriptorB` = `0xffff0000`, reads descriptor A
for the port count and power-good time, clears every port's power, waits 10 ms, writes `HcInterruptStatus` = `0x40` and enables that
bit, the same descriptor writes IRIX makes (established).

A model therefore has to leave UsbSuspend after a HostControllerReset, accept the move to UsbResume, and advance `HcFmNumber` within
1 ms of UsbOperational.

## Identity and PCI configuration

The configuration space the data sheet (rev 5, Tables 3 to 25 and 57 to 63) gives the chip (established):

| Offset | Register | Reset and access |
|---|---|---|
| `00h`, `02h` | vendor, device | `11c1h`, `5802h`, read-only |
| `04h` | Command | `0000h`; I/O space, memory space, bus master, memory write and invalidate, parity error response, SERR# enable and fast back-to-back are writable |
| `06h` | Status | `0200h`, or `0210h` with PMIENABLE high; medium DEVSEL; bits 8 and 11 to 15 are the error bits |
| `08h` | revision | `11h` revision B, `10h` revision C |
| `09h` | class | `0c0310h` |
| `0Ch`, `0Dh` | cache line size, latency timer | `00h` read-only; latency timer resets to `00h`, upper five bits writable |
| `10h` | BAR 0 | `0`; lower 12 bits read zero, so a 4 KB window |
| `14h` to `30h` | BARs 1 to 5, CardBus pointer, expansion ROM | read zero |
| `2Ch`, `2Eh` | subsystem vendor, subsystem | `11c1h`, `5802h`; writable only while `4Ch` bit 0 is set |
| `34h` | capability pointer | `50h` with PMIENABLE high, else `00h` |
| `3Ch` to `3Fh` | interrupt line, pin, Min_Gnt, Max_Lat | `00h` (writable), `01h`, `03h`, `56h` |
| `4Ch` | subsystem write enable | `00000000h`; bit 0 writable |
| `50h` to `57h` | power management | present only with PMIENABLE high (they read zero otherwise): ID `01h`, next `00h`, capabilities `7602h` (D1, D2, PME from D1 to D3hot, version 2), control and status with PME_Status, Data_Select, PME_En and PowerState, then the bridge-support and data bytes |

The vendor and device IDs come from the public hinv capture and the USS-312 datasheet (Table 3, established). The datasheet
resets the subsystem vendor ID to `0x11c1` and the subsystem ID to `0x5802`, Min_Gnt to `0x03`, Max_Lat to `0x56`, the interrupt pin
to `0x01` (INTA) and BAR 0 to a 4 KB memory window (its lower 12 bits read-only, Table 14); BARs 1 to 5 read zero (all established
for the chip). The datasheet makes the subsystem fields read-only unless system firmware opens them through configuration register
`0x4C`. Neither the PROM's USB attach callback and driver nor the IRIX driver writes `0x4C` (established for the routines read), so no
USB driver changes the pair. An emulator should show `0x11c1:0x5802` (inferred); `0xffff:0xffff` is a placeholder.

The reset word of the PCI Command and Status registers is held for the chip: Command `0x0000` and Status `0x0200` (medium DEVSEL
timing, nothing else set) when the part's PMIENABLE strap is low, `0x0210` (capability list present, pointer `0x50`) when high
(USS-312 Table 3, established). Which way the IO-8 board ties PMIENABLE is unknown (with it high the power-management capability also appears); a raw configuration read of the function after
PCI reset would settle it. A model that reads `0x02000000` after reset, becoming `0x02000006` once memory space and bus mastering are
enabled, follows the low-strap case (inferred).

## Operational registers

The data sheet's reset value and driver access for every operational register (Tables 26 to 48, established). Offsets
`5Ch` to `FFh` hold no register in its list.

| Offset | Register | Reset | Driver access |
|---|---|---|---|
| `00h` | HcRevision | `0x110` (revision 1.0, Legacy bit set) | read |
| `04h` | HcControl | `0`; bits 0 to 10, functional state in bits 7:6 (reset `00` UsbReset) | read and write |
| `08h` | HcCommandStatus | `0`; bits 0 to 3, overrun count in 17:16 (read) | read and write |
| `0Ch` | HcInterruptStatus | `0` | read, write to clear |
| `10h`, `14h` | HcInterruptEnable, Disable | `0` | read and write |
| `18h` | HcHCCA | `0`; bits 7:0 read zero | read and write |
| `1Ch` | HcPeriodCurrentED | `0`; bits 3:0 read zero | read and write |
| `20h` to `2Ch` | control and bulk head and current ED | `0`; bits 3:0 read zero | read and write |
| `30h` | HcDoneHead | `0`; bits 3:0 read zero | read |
| `34h` | HcFmInterval | `0x2edf` | read and write |
| `38h` | HcFmRemaining | `0` | read |
| `3Ch` | HcFmNumber | `0` | read |
| `40h` | HcPeriodicStart | `0`, bits 13:0 | read and write |
| `44h` | HcLSThreshold | `0x628`, bits 11:0 | read and write |
| `48h` | HcRhDescriptorA | `0x10000902` | ports read, power and over-current fields write |
| `4Ch` | HcRhDescriptorB | `0x00060000` | read and write |
| `50h` | HcRhStatus | `0` | as OpenHCI |
| `54h`, `58h` | HcRhPortStatus 1, 2 | `0` | as OpenHCI |

The data sheet's HcInterruptStatus table (Table 30) prints ownership change at bit 31; its enable tables and OpenHCI put it at
bit 30, so bit 30 is used here (inferred).

- **Interrupt enable.** The USS-312 data sheet (Table 31) gives every field, the master enable included, a reset of zero (established), and the OpenHCI 1.0a reset table (section 7.1.5) agrees. One sentence in the HcInterruptDisable text (section 7.1.6) says the master enable "is set after a hardware or software reset"; the two reset tables and the board test, which reads zero after a host-controller reset issued through the command register (established), outweigh that sentence, so the register resets to zero. The test's write check narrows three masks (below), and which bits the part keeps there is unknown.
- **Frame interval.** The specification gives the frame interval field and the toggle the reset values `0x2edf` and zero.
  It marks the largest data packet size field TBD, leaving it to the part. The USS-312 data sheet (Table 40, "FS Largest Data Packet" reset `0h`, read and write by the driver) gives that field
  a reset of zero (established), so the word resets to `0x00002edf`. The board test also requires zero. The specification leaves the value to the driver (section 7.3.1). Linux instead programs `0x2778`, which is the specification's formula
  (6 x (interval - 210) / 7, rounded down; section 5.4, printed p. 85) applied to the interval `0x2edf` = 11999: 6 x 11789 / 7 = 10104 = `0x2778` (established, public driver).
- **Frame number.** The specification makes this register read-only to the driver, written only by the controller, with
  reset zero, and a HostControllerReset clears it again (OpenHCI 1.0a section 7.1.3, established). The board test writes `0xffff` to it while the controller is not operational and again during a USB reset,
  and requires the read-back under mask `0x0000ffff`. The board test's register table gives the full 16-bit field that
  mask. Neither the specification nor the test says what a driver write does. Whether the part keeps a driver write
  while not operational is therefore an inference from the test, and what the part does with a write while operational
  is unknown. Writing `0xffff` while operational on a real part and reading it back would settle it.
- **Interrupt enable sequence the board test uses** (established, from the IO-8 board test's disassembly). It parks HcControl,
  writes HcInterruptEnable `0xc000007f` (every source, the ownership-change source and the master enable), writes HcCommandStatus `0x1`
  to assert HostControllerReset, writes `0x0`, then reads HcInterruptEnable and requires `0x00000000`. A mismatch is reported as a
  reset error on the USB, naming the register word index (4) and the received and expected words.
- **Register write test** (established, `io8bt`, the 6.5.17 Origin 300 build, SHA-256
  `88ff20115b2b7897589a5f0e4d83d78bab02e25ae971a01f262b13622b13326d`, routine around `0x10033700`). For word indexes 2 to 20 it writes zero,
  all ones and a third generated value, reads each back and compares under a per-register mask:

  | Register | Mask | Register | Mask |
  |---|---|---|---|
  | HcCommandStatus | `0x00000006` | HcFmInterval | `0xbfff3fff` |
  | HcInterruptStatus | `0xffffffff` | HcFmRemaining | `0x80003fff` |
  | HcInterruptEnable | `0xc000006f` | HcFmNumber | `0x0000ffff` |
  | HcInterruptDisable | `0xc000007f` | HcPeriodicStart | `0x00003fff` |
  | HcHCCA | `0xffffff00` | HcLSThreshold | `0x00000fff` |
  | HcPeriodCurrentED, HcDoneHead | `0` | HcRhDescriptorA | `0x03001b00` |
  | the four control and bulk ED registers | `0xfffffff0` | HcRhDescriptorB | `0x00020006` |
  | | | HcRhStatus | `0x00008000` |

  Three cases store a wide mask and then overwrite it with a narrower one: HcInterruptEnable loses bit 4 (UnrecoverableError,
  from `0xc000007f`), HcFmInterval bit 30 (the top bit of FSLargestDataPacket, from `0xffff3fff`) and HcRhDescriptorA bits 31 to 26
  of PowerOnToPowerGoodTime (from `0xff001b00`). The toggle, bit 31 of HcFmInterval, stays in the mask. Narrowing suggests the part
  does not hold those bits as written (inferred). The IO-7 board test checks the same HcFmNumber field, so both tests expect the
  part to keep a driver's HcFmNumber write while not operational (inferred).
- **Descriptor B across USBRESET** (established). The reset check writes `0x3ffff` to HcRhDescriptorB, commands USBRESET through
  HcControl, resets the controller and requires `0x00020006`: the two DeviceRemovable port bits (1 and 2) and PortPowerControlMask bit 17 (port 1). The write sets bits 0 to 17, so reserved bit 16 drops out and port 2's bit 18 was never set; the readback is the written value under the two-port mask, not the reset word. The specification's reset column calls the descriptor registers "Power-On Reset" (sections 7.4.1, 7.4.2),
  which permits this; its prose on USBRESET (section 5.1.2.1) and HcControl (section 7.1.2) says the root hub is reset. The USS-312 data sheet has one reset column per register and none for USBRESET, so it does not settle the point (Table 46).
- **Port power reset check** (established). After USBRESET, a controller reset and USBOPERATIONAL the test requires both
  HcRhPortStatus registers to read zero, so port power must be off after that reset. The diagnostic's own mask for descriptor A is `0x03001b00`: bits 25 and 24 of PowerOnToPowerGoodTime, plus
  PowerSwitchingMode (bit 8), NoPowerSwitching (bit 9), OverCurrentProtectionMode (bit 11) and NoOverCurrentProtection
  (bit 12). Bits 31 to 26 of the time are writable on the specification's authority alone
  (section 7.4.1, printed pp. 124 and 125).
- **Root hub descriptor A.** The specification makes the power-switching and over-current fields, and the
  power-on-to-power-good time, driver-written. The board test writes zero and reads them back under mask `0x03001b00`.
  The USS-312 datasheet (Table 45) gives the reset value: two downstream ports, power switching mode set, over-current protection mode set, power-on to power-good time `0x10`, which makes the word `0x10000902`.
- **Root hub descriptor B.** The USS-312 data sheet (Table 46) gives DeviceRemovable `0000h` and PortPowerControlMask `0006h` at reset
  (established for the value) and prints the mask's bit range as 17:16, which cannot hold `0006h`. OpenHCI 1.0a section 7.4.2 puts the mask at
  bits 31:16, port n at bit 16 + n, so the reset word is `0x00060000`, masking both ports (the placement is inferred). The
  device-removable and port-power-control fields are driver-written, one bit per port
  starting at bit 1 of each half. A hardware reset does reset the root hub (HcControl, section 7.1.2: the hardware reset enters USBRESET and resets the root hub); a HostControllerReset does not (section 7.1.3). The board
  test's USBRESET check requires the port bits to survive a USBRESET followed by a controller reset. The specification's
  prose points the other way for USBRESET, though its reset column permits keeping the fields. Survival through USBRESET
  is therefore inferred from the test alone.

## Legacy support registers

The part implements OpenHCI legacy keyboard emulation: four 32-bit registers at `100h` to `10Ch` above the operational block
(data sheet Tables 49 to 54, established). HcRevision's Legacy bit advertises them.

| Offset | Register | Contents |
|---|---|---|
| `100h` | HceControl | reset `0`. Bit 0 EmulationEnable, 1 EmulationInterrupt (read), 2 CharacterPending, 3 IRQEn, 4 ExternalIRQEn, 5 GateA20Sequence, 6 IRQ1Active, 7 IRQ12Active (both write 1 to clear), 8 A20State |
| `104h` | HceInput | bits 7:0, the data written to I/O ports 60h and 64h |
| `108h` | HceOutput | bits 7:0, the data returned by a read of port 60h |
| `10Ch` | HceStatus | bits 0 to 7: output full, input full, flag, command or data, inhibit switch, aux output full, time-out, parity |

With emulation enabled the chip decodes I/O ports 60h and 64h and raises IRQ1, IRQ12 or SMI through separate pins. A memory access to
these registers has no side effects. The PROM and IRIX drivers map only the first `0x94` bytes, so neither reaches them (established).
Whether the Origin 300 or Fuel board connects the legacy pins is unknown; a board schematic would settle it.

## Root-hub port power

After a USBRESET, a controller reset and a move to USBOPERATIONAL, the board test waits 20 ms and requires both port
status registers to read zero. It then writes `0x00060000` to root hub descriptor B, which masks both ports for per-port
power control, and `0x00000100` to root hub descriptor A, which selects per-port power switching. It switches each port
off and on with clear and set port power commands 400 ms apart and checks each one powered and the other not. It ends
with a USBRESET and a controller reset and requires both ports unpowered. This sequence is read from the disassembly
of the board test, not traced. Each step is established as what the test does; what it means for the part is inferred.

The specification's switching rules (OpenHCI 1.0a sections 7.4.1 to 7.4.4, established) decide which power command reaches a port.
With NoPowerSwitching set, ports are always powered and PortPowerStatus always reads one. With it clear and PowerSwitchingMode
clear, only ClearGlobalPower and SetGlobalPower (HcRhStatus) switch the ports, all together. With PowerSwitchingMode set, a port whose
PortPowerControlMask bit is set answers only ClearPortPower and SetPortPower in its own HcRhPortStatus, and a port whose bit is clear
answers only the global commands. The specification does not say what a command does while NoPowerSwitching is set, nor what a port
holds when switching is selected again; both are unknown on the part. A read of both port status registers after a power command with NoPowerSwitching set, and again after clearing it, on a part would settle them.

## Published diagnostics

The Online Diagnostics manual, document 108-0286-007, describes the `olusb` host-controller test for IP45. Its default
check runs register read and write tests and prints `RSLT olusb PASS` or `FAIL`. The optional inventory probe enumerates
attached devices and reports nonresponsive devices and hub ports that supply no power. The manual does not name every
register it tests, so the register set is not confirmed by it.

The IO-8 board test (`io8bt`) section of *sMDK-based Field Diagnostics for SGI Origin 300 System and SGI 3000 Family*, document
108-0264-004, printed pages 2-10 to 2-14, selects sections for the PCI
configuration and reset checks, the USB section and a concurrent run of all IO-8 activity: section 0 covers PCI configuration-space
access, PCI reset, device-reset propagation and device-to-device reads and writes, section 2 USB and section 4 all activity at once (established, the published manual). Its device mask selects USB as
device 5. A skipped section, a timeout or a missing attachment is not a pass. The USB section's expected values are not in
any published document. The test's checks are established as what its disassembly does; what they require of the part is the inferred expectations above.

## Register map

The operational registers follow the OpenHCI 1.0a layout (Table 7-1, printed p. 108; established): `00h` HcRevision,
`04h` HcControl, `08h` HcCommandStatus, `0Ch` HcInterruptStatus, `10h` HcInterruptEnable, `14h` HcInterruptDisable,
`18h` HcHCCA, `1Ch` HcPeriodCurrentED, `20h` HcControlHeadED, `24h` HcControlCurrentED, `28h` HcBulkHeadED, `2Ch`
HcBulkCurrentED, `30h` HcDoneHead, `34h` HcFmInterval, `38h` HcFmRemaining, `3Ch` HcFmNumber, `40h` HcPeriodicStart,
`44h` HcLSThreshold, `48h` HcRhDescriptorA, `4Ch` HcRhDescriptorB, `50h` HcRhStatus and `54h` onward one HcRhPortStatus per
port (two here). The USS-312 data sheet's tables confirm the offsets named above (see What the contract rests on). The
machine-readable file holds only the registers this repository has evidence for; see [registers.md](registers.md).

## Interrupts

The controller raises one PCI interrupt. HcInterruptStatus has the scheduling-overrun, writeback-done-head,
start-of-frame, resume-detected, unrecoverable-error, frame-number-overflow and root-hub-status-change events in bits
0 to 6, an ownership-change event in bit 30 and a master enable in HcInterruptEnable bit 31; writing one to a status
bit clears it, and HcInterruptEnable and HcInterruptDisable set and clear enables (established, OpenHCI 1.0a
sections 6.5 and 7.1.4 to 7.1.6). The function's interrupt pin register reads `0x01`, INTA (USS-312 Table 3, established). On the Origin 300 it is at PCI device 5 of the
head F XBridge and reaches bridge interrupt input 5: the number OpenBSD derives from the pin and device number and prints as "irq 5" on
every capture, and IRIX uses the same rule ([the placement page](../../platforms/ip35/usb-ohci.md), established; delivery
through input 5 is shown only on the OPTi Fuel). The OpenHCI reset table (section 7.1.4, printed p. 114) gives every HcInterruptStatus field a reset of `0b`, RootHubStatusChange included (established; the USS-312 data sheet's Table 30 agrees), and a HostControllerReset resets most operational registers (section 7.1.3), so a controller reset leaves the register at zero (inferred). The specification sets that event only on a change to a root-hub status or port status bit
(section 6.5.7), and a reset takes the registers to their reset values rather than changing them, so no event is raised by reset
(inferred).

## Host memory structures

All of these are in host memory and shared with the controller (established, OpenHCI 1.0a):

- The HCCA is 256 bytes on a 256-byte boundary: 32 interrupt-endpoint list pointers at offset 0, the 16-bit frame
  number at `0x80`, a pad, and the done-queue head at `0x84` (section 4.4, printed pp. 34 to 35).
- An endpoint descriptor is four doublewords: function address, endpoint number, direction, speed, skip, format and
  maximum packet size; the TD queue tail pointer; the head pointer with halt and toggle-carry bits; and the next
  endpoint descriptor (section 4.2.1, printed p. 16).
- A general transfer descriptor is a 16-byte structure on a 16-byte boundary: buffer rounding, direction, delay
  interrupt, data toggle, error count and condition code in doubleword 0, then the current buffer pointer, the next TD
  and the buffer end (section 4.3.1, printed p. 19).
- The condition codes run from no error through CRC, bit stuffing, data toggle mismatch, stall, device not
  responding, PID check failure, unexpected PID, data overrun and underrun, to buffer overrun and underrun (section 4.3.3,
  printed p. 32). Isochronous descriptors carry up to eight packet offsets and status words (section 4.3.2).

## Reset and bring-up

The specification's initialisation order is: locate the controller, check the revision field of HcRevision, take
control of it from any firmware driver, set up the registers and the HCCA, then start sending start-of-frame tokens
(OpenHCI 1.0a section 5.1.1, printed pp. 38 to 40; established). The reset values this repository holds are on the
[register page](registers.md), and the IRIX driver's register set-up for this part is under "Where it sits and what
software does to it" and on [the driver page](../../software/kernel/ip35/usb-ohci-driver.md).

## Byte order

Registers and every descriptor field are 32-bit words. Neither the OpenHCI 1.0a specification nor the USS-312 data
sheet states a byte order in the passages read. Linux treats a PCI OHCI controller's registers and descriptors as
little-endian unless a platform flags it otherwise (`drivers/usb/host/ohci.h`, the `__hc32` types), and OpenBSD writes
little-endian descriptors for it, so the part is little-endian on the PCI bus (established). The Origin 300 handling (word-value register access and
unswapped descriptors) is the "Byte order" bullet under "Where it sits and what software does to it" and is graded
there.

## Error behaviour

A transfer's result is its condition code (see Host memory structures); an unrecoverable error stops the list and
raises the unrecoverable-error event; an over-current or no-device-responding port shows in the port status
registers (established, OpenHCI 1.0a sections 6.5.5 and 7.4.4). The part takes over-current from the active-low PWRFLT1N and PWRFLT2N
pins and switches port power with PRTPWR1 and PRTPWR2 (data sheet Table 2, established); it resets to per-port over-current reporting. The specification defines the event as a system error not related
to USB or one that cannot be reported otherwise. Which PCI Status bits (detected parity error, received master or target abort) the
part sets when it stops the list, and whether it asserts SERR#, is **unknown**: the data sheet lists the writable status bits (Table 7)
but not what sets them. Forcing a failed DMA on a real part and reading PCI Status would settle it. The Origin 300 board test's own
checks are under Operational registers and Root-hub port power.

## Timing and ordering

The part takes a 48 MHz clock for USB and runs a 1.0 ms frame within 0.05 per cent (data sheet Tables 69 and 71, established).
Frame timing is a 1 ms frame whose interval comes from HcFmInterval (reset `0x2edf` in the interval field, see
Operational registers), and the done-queue head is written back at the end of a frame when the writeback event is
enabled (OpenHCI 1.0a sections 6.3 and 6.5.2; established). The board test waits 20 ms after a move to USBOPERATIONAL
before reading the port status registers, and 400 ms between the port power commands (established). The Origin 300 BaseIO PROM also sets USBOPERATIONAL and requires HcFmNumber to be non-zero 1 ms later ([above](#what-the-firmwares-usb-driver-does)). In a run of the QEMU model where the read returned zero, the PROM took a TLB refill at EPC `0xc000000013073098`, BadVAddr `0x18`, and the boot stopped (QEMU `sgi-origami` commit `8169ef3c383a`; seen on the model, not on hardware). The counter therefore has to track the controller's own clock, not a lagging timer callback (inferred).

## Revision differences

The data sheet names two revisions: PCI revision ID `11h` is revision B and `10h` is revision C, also printed as the last letter of
the part code (USS312MB, USS312TC and so on; established, Tables 3 and 8). Both Origin 300 boots read `0x10`. No behaviour difference
between the two is stated in a held source; unknown, and it would be settled by an errata list. `11c1:5801` is the one-port
sibling that IRIX and OpenBSD treat the same way for the retry hold (established). The port count of `11c1:5802` is fixed at two
by the read-only NumberDownstreamPorts field (established, Table 45).

## Errata and driver workarounds

- Both operating systems raise the bridge retry hold for this part, and IRIX also changes the Hub's read-response prescale
  (see "Where it sits and what software does to it").
- Linux waits an extra 12 ms or so after resume, and its comment calls this a Lucent erratum (`drivers/usb/host/ohci-hub.c`,
  v7.2-rc7, established for what the code says; it applies to Lucent OHCI parts generally and names no chip). The SGI drivers read here wait 5 to 10 ms.
- The USS-312 data sheet held carries no errata list.

## Board wiring

The part is at widget 15 (XBridge head F), bus 0, PCI device 5, on the Origin 300 IO-8 and in one Fuel inventory;
the board-level slot map is on [the Origin 300 head E and IO-8 option slots page](../../platforms/ip35/origin300-head-e-option-slots.md).
Its interrupt pin register is INTA (datasheet Table 3, established) and the bridge input is the number OpenBSD derives from the pin and device number (established as that derivation; delivery through input 5 is shown only on the OPTi Fuel, see Interrupts); the two ports' connector wiring is not in a held source, unknown, and would be settled by the IO-8 board schematic. A read
of the Bridge interrupt-pin routing for device 5 would turn the input from established into a measurement.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) and [registers.md](registers.md) |
| reset values | [Operational registers](#operational-registers) and [registers.md](registers.md) |
| bring-up sequence | [Reset and bring-up](#reset-and-bring-up) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Host memory structures](#host-memory-structures) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Where it sits and what software does to it](#where-it-sits-and-what-software-does-to-it) and [What the firmware's USB driver does](#what-the-firmwares-usb-driver-does) |
| pixel formats and arithmetic | Not applicable: a USB host controller carries no pixel data |
| algorithms | Not applicable: the list-walk is fixed by the specification's service order and the part adds no computation |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

Each needs hardware or a document not held.

- Whether the board ties the part's PMIENABLE strap high (Status reset `0x0210` rather than `0x0200`, and whether the power-management capability appears). A configuration read after PCI reset would settle it.
- The subsystem identity a fitted part reports. A configuration dump from an IO-8 or a Fuel would settle it.
- Which PCI Status bits and signals the part raises when it stops the list on an unrecoverable error. A forced failed DMA would settle it.
- What a driver write to the frame number register does while the controller is operational, and whether the part keeps one while not operational beyond what the board tests expect. A write and read-back would settle it.
- Which bits of HcInterruptEnable, HcFmInterval and HcRhDescriptorA the board test's narrowed masks cover the part keeps. Reading them back on a part would settle it.
- Whether USBRESET keeps the root hub descriptor B port bits, which the specification's prose argues against, and what it does to descriptor A. A read after USBRESET would settle it.
- What a power command does while NoPowerSwitching is set, and what the ports hold when switching is selected again. Port status reads around a power command would settle it.
- Which Fuel boards carry this part: an IRIX inventory of an IP34 `030-1707-003` revision G lists it, and the Fuel guide names a USS-312, but a Fuel running OpenBSD reports an [OPTi 82C861](../opti_82c861/README.md) at the same device. More inventories with board part numbers would settle the split.
- Why the part needs the larger retry hold and the smaller Hub read-response prescale IRIX sets. A bus trace or an errata list would settle it.
- Behaviour differences between revisions B and C. An errata list would settle it.
- Board wiring of the two connectors, the legacy interrupt pins and the port power and fault pins. The board schematic would settle it.

## Cold read

Last read at 3ac9022307b6 on 2026-12-28, against this page, the pages it links, QEMU `sgi-origami` 9cdc774dee56
(`hw/usb/lucent-ohci.c`) and the QEMU manual page: 9 gaps fixed (PCI configuration layout, the full register reset and access table,
legacy registers, byte order, the firmware's bring-up sequence, the register test's masks, over-current pins, clock, revisions),
11 hardware-only (the list under Not known), 11 model approximations listed below.

Model approximations:

- Subsystem IDs read `0xffff:0xffff`; the data sheet pair `0x11c1:0x5802` is what this page recommends.
- PCI Status reads `0x0200`, the PMIENABLE-low case, and no power-management capability is modelled.
- An unrecoverable error sets Detected Parity in PCI Status; the part's status bits on that error are unknown.
- HcFmNumber keeps a driver write while not operational (inferred); a write while operational is dropped, which is unknown on the part.
- USBRESET returns HcRhDescriptorA to `0x10000902`; unknown on the part.
- With NoPowerSwitching set, no power command reaches a port; the specification does not say.
- Over-current is not modelled.
- HcFmNumber advances on register reads as well as by the timer, an emulator timing choice.
- The legacy registers at `100h` are not modelled, although HcRevision advertises them.
- The core decodes a HcHReset register at `64h` that the data sheet's register list does not have.
- The model's comment says the IO-8 test dropped four fields; the test drops bits in three (see Register write test), and
  HcFmInterval's toggle is not one of them. The model keeps the core's bits there.
