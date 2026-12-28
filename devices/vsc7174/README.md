# Vitesse VSC 7174 four-port SATA controller

Mode: **no-spec**. No Vitesse data sheet or programming guide is held, only a product announcement. The chip has the same
package pinout and boundary-scan chain as Intel's GD31244 ("31244"), whose manual is public, so most of the register
behaviour below comes from that manual and is **inferred** for the VSC 7174.

Also called: VSC7174, VSC 7174, the Vitesse four-port "DPA" SATA host controller, the SATA controller on the Altix 350 IO10
base I/O card; the Intel 31244 or GD31244 is the same programming interface. Linux names the driver `sata_vsc`.

Sources, cited below by the word in brackets:

- [linux]: `sata_vsc.c`, Linux v2.6.18 (`drivers/scsi`, version 2.0) and `db2ddb871435` (`drivers/ata`, version 2.3). The
  offsets, PCI table and configuration write are the same in both.
- [prom]: the Altix PROM's EFI SATA driver (snprom 10.54 build 70399), polled and PIO only, described on
  [the base I/O page](../../platforms/sn2/altix-350-base-io.md#the-efi-side-1054-443-and-1040-carry-the-same-driver-set).
- [manual]: Intel 31244 PCI-X to Serial ATA Controller Developer's Manual, 273603-006 (April 2004), chapter 5; [update]: its
  Specification Update, 273794-007 (January 2005); [datasheet]: 273595; [bsdl]: Intel's GD31244 BSDL, revision 1.3 (B1 silicon).
- [scan]: SGI's IST 3.24 `snxscan` 1.62.0 data, `stand/sysco/data/scan`: `cmp/vsc7174_c.cmp` (sha256 `de16b058...1cca`),
  `dsh/vsc7174_c.dsh` (`d030d59f...977e`) and the IO10 board's chain `cmp/io10_003.cmp`.
- [ata7]: ATA/ATAPI-7 volume 3, T13 1532D revision 4b, section 15.5.

Labels follow [AGENTS.md](../../AGENTS.md). A fact read from a driver or the sibling's documents is **established** only as
that file's content; applied to this chip's behaviour it is **inferred**.

## Relation to the Intel GD31244

- **Pinout and test logic** (established). All 100 named boundary-scan cells in [scan] sit on the same balls as the same
  signals in [bsdl] (256-ball package). Both boundary registers are 197 bits long, in the same cell order; the only
  differences are four cells that [bsdl] names as the transmit pairs and [scan] leaves unnamed. Both have a 6-bit
  instruction register that captures `000001`, with `EXTEST` `000000`, `IDCODE` `000001`, `SAMPLE` `000010`, `HIGHZ`
  `000100` and `BYPASS` `111111`.
- **Same design** (inferred): from the pinout match, the Linux driver header's statement that the two share a hardware
  interface, and one driver serving both.
- **Where they differ**: PCI IDs. The VSC 7174's JTAG IDCODE is not in [scan]; the GD31244 B1's is version 2, part
  `0x1100`, manufacturer `0x009` ([bsdl]).

## PCI identity and configuration space

| Field | Value | Label |
|---|---|---|
| Vendor, device | `1725:7174` | established in [linux] `pci_ids.h`; that the IO10's chip reports it is inferred from Linux's IO10 detection |
| Class | `0x010600` | established in [linux]'s table |
| Second ID in the driver | `8086:3200`, the GD31244 itself | established |
| Revision, subsystem IDs | not read by any driver | unknown: an `lspci -vnn` capture of an IO10 would settle it (the sibling reports revision 0, subsystem `8086:3200`) |
| BAR 0 | 4 KiB, 64-bit, non-prefetchable memory; reads `0x00000004` before assignment; upper half in BAR 1 | inferred ([manual]); Linux maps BAR 0 only |
| BARs 2 to 5 | reserved in DPA mode | inferred |
| Expansion ROM BAR | 128 KiB window when a serial ROM is detected at reset, else reads 0 | inferred |
| Command, status | command 0; status advertises 66 MHz, a capability list and medium DEVSEL | inferred |
| Cache line size `0x0c` | reset 0, which disables the chip's cache-line alignment | inferred |
| Latency timer | 0 (PCI), 64 (PCI-X) | inferred |
| Interrupt pin, line, min grant, max latency | INTA#, `0x0e`, `0x10`, `0x01` | inferred; INTA# is the only interrupt pin in [scan] (established) |
| Capabilities (pointer `0xe0`) | PCI-X at `0xe0`, power management at `0xe8`, MSI at `0xf0` (64-bit, up to four messages, one per port) | inferred; the current driver enables MSI when offered |
| `0x90` to `0x97` | serial ROM command, sector, status and data registers | inferred |

Configuration `0x98`, Extended Control and Status 0 (32-bit), resets to `0x10000000` (inferred: [manual] table 68 and the
comment in [linux] agree):

| Bit | Function (inferred) |
|---|---|
| 28 | 1: LED0 shows the activity of all four ports. 0: one LED per port |
| 16 | superset-register channel select in the sibling's other mode; reserved in DPA mode |
| 2 | 1 allows writes to the device ID, vendor ID and class code registers |
| 1, 0 | hold the PCI-side and SATA-side clock domains in reset; write-protected while bit 2 is set |

Configuration `0xa0` controls DMA bursts (inferred): bits 15:8 burst length (reset `0x80` words), bit 2 disables the
memory-write-invalidate and read-multiple commands, bits 1 and 0 enable write and read cache-line alignment. Bit 27 resets
to 1. The reset value of bits 1:0 is **unknown**: [manual] table 69 says 0, [update] erratum 4 says both are set; a read
before any driver runs would settle it. No held driver touches `0xa0`.

`0xa4` is a scratch dword. `0xa8` and `0xac` are interrupt status and mask for the sibling's other mode and are read-only
zero in DPA mode (inferred).

Driver writes at probe (established as the file's content): cache line size `0x80` (512 bytes; the current driver only when
it reads 0), `0x98` = 0 (so each port gets its own LED), bus mastering on, 32-bit DMA mask. The comment on the cache line
write blames a chip bug in the default, which fits a reset value of 0 (inferred).

## Modes and straps

The GD31244 samples a mode pin at the end of PCI reset: low gives Direct Port Access (DPA), the memory-mapped per-port
layout below; high gives a legacy IDE layout with I/O BARs ([manual] 2.5.3; `MS_DA` or `DPA_MODE#`). Both drivers use the
DPA layout and class `0x0106` names it, so the IO10 straps DPA (inferred). Legacy IDE mode is not described here.

Other inputs sampled by the chip (pin names established by [scan], functions inferred): `REQ64_N` (64-bit bus),
`DEV64` (the 64-bit capability bit), `SSCEN` (unused, tied to ground), `XI` (37.5 MHz reference).

## Register map

The window is 4 KiB: common registers at `0x000`, then port `n` (0 to 3) at `0x200 * (n + 1)`, `0x200` bytes each.
The port stride and every offset the drivers use are established as their content; widths, names and reset values are
from [manual] and inferred.

### Common registers

| Offset | Register | Access | Reset |
|---|---|---|---|
| `0x00` | interrupt pending, one byte per port (port `n` at bits `8n+7:8n`) | 32-bit, read-only | 0 |
| `0x04` to `0x07` | interrupt mask, same layout, 1 = enabled; [linux] writes single bytes | read and write | `0x80808080`: device interrupts enabled, all others masked |
| `0x008` to `0x1ff` | reserved | | |

Bits of each port's byte:

| Bit | Pending source (cleared through) | Driver name | Label |
|---|---|---|---|
| 0 | PHY ready changed (`SError` 16) | `PHY_CHANGE` | inferred |
| 1 | PHY became ready (`SError` 1) | `M` | inferred |
| 2 | FIFO overrun or underrun (`SError` 11) | `E` | inferred |
| 3 | R_ERR received (`SError` 22) | `R` | inferred |
| 4 | unrecognised or malformed FIS (`SError` 10) | `P` | inferred |
| 5 | CRC, disparity or R_ERR on a data FIS (`SError` 8) | `T` | inferred |
| 6 | CRC error on a previous data transfer (`SError` 21) | `CRC` | inferred |
| 7 | device interrupt (the FIS `I` bit); cleared by reading the task-file Status register | not named | inferred |

The mask table in [manual] labels bit 6 "signal detect" where the pending table says CRC; which the mask bit gates does
not matter to software that writes all of them together.

- A pending bit reflects its source whether or not it is masked (inferred): [prom] never writes the mask and still polls
  the pending word for link events.
- `INTA#` is level-triggered and stays asserted while any pending bit whose mask bit is set remains (inferred). With MSI
  enabled the pin is not driven and writes are sent instead.
- [prom]'s `SataIntrClearSError` (10.54 EFI ELF `0x8beb0`) clears each set bit 0 to 6 by writing that one `SError` bit, and
  never writes the pending word, which matches the pairing above.
- [linux] gets mask bit 7 backwards (inferred): it sets the bit when the ATA interrupt-disable flag is set and clears it
  otherwise, while freeze writes 0 and thaw `0xff`. This explains why its handler expects interrupts during polled
  commands and clears them by reading Status.

### Port registers

Offsets are from the port block. Task-file registers marked 16-bit keep the previous byte for 48-bit commands: [linux]
writes the high-order byte in bits 15:8 with one store and reads both back the same way.

| Offset | Register | Width, access | Reset |
|---|---|---|---|
| `0x00` | Data | 16 or 32 | 0 |
| `0x04` | Error | 8, read-only | device dependent |
| `0x06` | Features | 16 | 0 |
| `0x08` | Sector count | 16 | device signature |
| `0x0c`, `0x10`, `0x14` | LBA low, mid, high | 16 | device signature |
| `0x18` | Device | 8 | device signature |
| `0x1c` | Status; reading clears the port's device interrupt | 8, read-only | `0x7f` with no link |
| `0x1d` | Command; write last | 8, write | 0 |
| `0x28` | Alternate status; no side effect | 8, read-only | as Status |
| `0x29` | Device control: only bit 2, `SRST`, is implemented (no `nIEN`) | 8, write | 0 |
| `0x64` | DMA descriptor table address, bits 63:32 | 32 | 0 |
| `0x6c` | DMA data address, bits 63:32, shared by all descriptors of a table | 32 | 0 |
| `0x70` | DMA command: bit 0 start, bit 3 set = write to memory; bits 8 and 9 are first-party DMA active and direction | 8 or 16 | 0 |
| `0x72` | DMA status: bit 0 active (read-only), bit 1 error, bit 2 interrupt (both write 1 to clear), bit 5 DMA capable (software bit) | 8 | `0x20` |
| `0x74` | DMA descriptor table address, bits 31:2 | 32 | 0 |
| `0x100` | SStatus: `DET` 3:0, `SPD` 7:4 (1 = 1.5 Gb/s, the only speed), `IPM` 11:8 | 32, read-only | 0 |
| `0x104` | SError, write 1 to clear | 32 | 0 |
| `0x108` | SControl: `DET` 3:0, `SPD` 7:4; `IPM` writes have no effect | 32 | `0x4`, the port offline |
| `0x10c` | SActive (Set Device Bits); write 1 to set, cleared by the device | 32 | 0 |
| `0x140` | PHY feature | 32 | 0 |
| `0x144` to `0x15c` | BIST control, error and frame counts and pattern words | 32 | 0 |
| `0x160` to `0x194` | queuing table base and DMA Setup FIS registers | 32 | 0 |
| `0x1cc`, `0x1d0` | two test registers, undocumented | | |

[update] withdraws PIO data transfer, BIST and native command queuing from the sibling (erratum 6).

`SError` bits implemented (inferred): 1 recovered communication, 8 data integrity, 9 no signal on the receiver (a live
level), 10 protocol, 11 FIFO, 16 PHY-ready change, 18 COMWAKE seen, 20 disparity, 21 CRC, 22 handshake, 25 unknown FIS.
Bits 1 and 16 stay clear if the PHY never becomes ready.

PHY feature, `0x140` (inferred): bit 14 full output swing (800 to 2000 mV peak to peak, for backplanes and external
cables, against 400 to 600 mV normally), bit 13 internal loopback, bit 12 disables the receive equaliser, bits 11:10 signal
detect threshold, bit 8 hands the transmit buffer enable to bit 9. The Altix PROM writes `0x4000` to all four ports of
every Vitesse chip it finds ([per-device initialisation](../../platforms/sn2/altix-350-base-io.md#per-device-initialisation),
established), and the 10.54 EFI writes it again from `AltixPciDeviceInit`: that is full swing on (inferred). No driver
reads it back.

## Bring-up

1. PCI reset samples the straps, restores every register to its reset value and leaves every port offline
   (`SControl.DET` = 4); no COMRESET is sent in DPA mode (inferred).
2. The Altix PROM assigns BAR 0, enables memory and bus mastering and writes `0x140` on each port (established).
3. [linux] then does the configuration writes above, zeroes `0x64` and `0x6c` on each port, and attaches the interrupt.
4. Software starts a port by writing `SControl.DET` 0, then 1, then 0 (inferred). `SStatus` then moves to `DET` 3, `SPD` 1,
   `IPM` 1; Status goes `0x7f`, then `0x80` once a device is detected, then the values of the device's signature FIS.
   `SError` 1 and 16 set, so pending bits 0 and 1 set.
5. `SRST` resets the device only; it sends a new signature FIS without renegotiating the link.

## DMA

Standard ATA bus-master DMA, one engine per port (inferred; [linux] uses the generic code):

- Descriptor, 8 bytes: dword 0 is the buffer address (word aligned), dword 1 has the byte count in bits 15:0 (0 means 64 KiB)
  and end-of-table in bit 31.
- The table is dword aligned; neither it nor a buffer crosses a 64 KiB boundary.
- The two upper-address registers give dual-address cycles, so addresses above 4 GiB work, but one table's buffers all lie
  in one 4 GiB segment. [linux]'s 32-bit mask is therefore a software choice, and its "64 bit address support is poor"
  comment names no fault.
- DMA status bit 2 sets when the device has interrupted and all the data has moved.
- DMA status bit 0 clears after the end-of-table descriptor; data read from the disk is then visible in memory. Bit 1 sets
  on a PCI master abort, target abort or parity error. Stopping the engine mid-transfer aborts it and state is lost.

Registers are little-endian PCI memory space, accessed as 8, 16 and 32 bits (established).

## Errors and interrupts in software

One shared PCI interrupt. [linux] reads the pending word once, ignores 0 and `0xffffffff` (logged as a PCI fault or
removal), then handles each non-zero port byte. Bits 0 or 1 freeze the port and run the error handler, bits 2 to 6 abort
the command (current driver); v2.6.18 writes `SError` back and carries on. Its comment that a PHY-change interrupt "will
sneak in at initialization time" on some chips, naming the 31244, is the reset behaviour of bits 0 and 1 above. Bit 7
alone is an ordinary command completion. The driver installs no lost-interrupt handler (established).

## Timing and ordering

[linux] waits for the device to go idle after loading the task file. [prom]'s reset and link-wait delays are on
[the base I/O page](../../platforms/sn2/altix-350-base-io.md#the-efi-side-1054-443-and-1040-carry-the-same-driver-set).
The chip's own latencies and the link training time are **unknown**: no held document gives them for either part beyond
PCI bus timing; a Vitesse data sheet would settle it.

## Link CRC

The frame CRC is 32 bits with polynomial `0x04c11db7`, initial value `0x52325032`, over the FIS dwords before scrambling,
an odd final word padded with zero ([ata7], established for the standard). The chip generates and checks it (inferred: it
claims Serial ATA 1.0a). Software never sees it, only `SError` and the pending bits.

## Errata and workarounds

- Cache line size must be non-zero ([linux], established; see configuration space).
- The sibling's C0 stepping has six errata ([update]): non-cache-aligned DMA can corrupt data (fixed by a non-zero cache line
  size with `0xa0` bits 1:0 set, or `0xa0` bit 2), it cannot receive spread-spectrum data from a drive, a drive's HOLD
  inside a non-data FIS corrupts the task file, warm boot hangs in legacy mode, some boards hang for lack of capacitance,
  and an NCQ race. Which of these the VSC 7174 shares is **unknown**; a Vitesse errata sheet would settle it.
- The EFI driver is PIO only, which the sibling later declared unsupported (inferred that nothing went wrong on the VSC).

## Board wiring

On the IO10 the controller is at PCI slot 3 of the IOC4's bus and its interrupt reaches the PIC on the pin its device
number selects: [the IO10 page](../../platforms/sn2/io10-board.md#pci-position) and
[the interrupt route](../../platforms/sn2/altix-350-base-io.md#interrupt-route-to-the-shub). [scan] lists it first in the
IO10's boundary-scan chain, before the Ethernet controller, a PROM and the IOC4 (established). The guide says one or two
disks (007-4660-002, p.115). A DVD on a port needs nothing extra from the controller: `PACKET` goes through the same
task-file and DMA registers (inferred). Activity LEDs in per-port mode are on `ACTLED0`, `ACTLED1`, `SCLK` and `SDO`; the last two are
shared with the serial ROM (inferred). Which port feeds which drive sled or DVD, and which LEDs the board fits, are
**unknown**: an IO10 board inspection or `dmesg` with drives fitted would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) and [configuration space](#pci-identity-and-configuration-space) |
| reset values | [Register map](#register-map) and [configuration space](#pci-identity-and-configuration-space) |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Common registers](#common-registers) and [errors and interrupts](#errors-and-interrupts-in-software) |
| DMA and descriptor formats | [DMA](#dma) |
| byte order | [DMA](#dma) and [port registers](#port-registers) |
| error behaviour | [Errors and interrupts](#errors-and-interrupts-in-software) and [port registers](#port-registers) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: no VSC 7174 revision is read by any driver; an `lspci -vnn` capture of an IO10 or a Vitesse data sheet would settle it |
| software expectations | [Bring-up](#bring-up) and [errors and interrupts](#errors-and-interrupts-in-software) |
| algorithms | [Link CRC](#link-crc) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (pixel formats and arithmetic): a SATA host controller moves sectors unmodified and has no pixel data.

Checklist: complete

## Cold read

Last read at 6fd269c58ed6 on 2026-12-28: 11 gaps fixed, 6 hardware-only, 0 model approximations listed below.

No emulator models the controller, so the page was read alone, as an implementer's only source. Hardware-only gaps: the
chip's revision, subsystem IDs and IDCODE; what reserved offsets read back; the reset value of `0xa0` bits 1:0; which of
the GD31244's errata the VSC 7174 shares; command, DMA-underrun and link-training timing; and the IO10's port-to-bay and
LED wiring. An `lspci -vnn` and register capture from an IO10, or Vitesse's documents, would settle them.
