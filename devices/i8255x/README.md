# Intel 8255x Ethernet controllers (82557, 82558, 82559, 82551; "eepro100", "e100", PRO/100)

The 8255x family is Intel's PCI 10/100 Ethernet controller line (PCI id `8086:1229`; `8086:1209` for the 82559ER).
Linux drives it with `eepro100` (old) and `e100`, the BSDs with `fxp`, Windows with the Intel PRO/100 drivers
(`e100bnt`, and SGI's relabelled `sgincen5.sys`); QEMU calls the models `i82557a`, `i82557b`, `i82557c` and so on.
An Intel 82557 is the onboard Ethernet of the SGI Visual Workstation 320 (see [the board page](../../platforms/visws/interrupts.md) and [the NT driver reading](../../software/visws/ethernet-and-usb-input.md)).
This page records what a model or a driver of the chip has to keep, starting with the system control block (SCB)
interrupt contract.

## Sources

- *Intel 8255x 10/100 Mbps Ethernet Controller Family Open Source Software Developer Manual*, Revision 1.3,
  January 2006 (first issued January 2003 as revision 1.0; the cover reads "Revision 1.3, January 2006"). Library copy:
  `datasheets/intel-8255x-open-source-sw-dev-manual-r1.3-200601.pdf`, SHA-256
  `25380343c521f411c4ab10d4d1fc615941f42ab5604a153847977d855fc89e65`, 175 PDF pages (re-read 2026-12-17: hash and cover
  checked against the held file). Page numbers below are its printed ones. Two other copies of the same revision were read
  earlier and their bytes differ from the Library copy: a 341-page copy (SHA-256
  `0c5d54f6e3b215fc49b875c7e1a2a9c36244136a58aa93fa3d7d8c0326b417fa`, no longer held, read for the SCB interrupt bytes) and an
  Internet Archive snapshot of Intel's download address (SHA-256
  `66fc8feab0e57ca6743c857da26bc05f184641cfcbab21c69115510c9323ac76`, 175 pages). The printed numbering of the tables cited
  here is the same in the snapshot, so those citations were rechecked there; they were not re-compared page by page against
  the 341-page copy. The per-bit CSR map below does not rest on it. The manual does not carry the 82557-only differences
  everywhere; where a bit is "not in the 82557" it says so.
- *Intel 82557 Fast Ethernet PCI Bus Controller*, data sheet, order number 644346-004, October 1996 (Library:
  `datasheets/intel-82557-ethernet.pdf`, SHA-256 `8b475fb33f6a2713f7cb2a4fbeb1e57cebac7e5389e4fd26fc2fb7475ecd4205`,
  57 pages), cited as "data sheet" with its printed page or section. Reset values, device identification and byte order below come from it.
- Public Linux `drivers/net/ethernet/intel/e100.c` (Library checkout `db2ddb87143519e20a95aa36c60b36107b736a58`), for
  register names and the bit values a driver uses.
- NetBSD `sys/dev/ic/i82557reg.h` (commit `a8d3b12b45c9`), for two names Linux does not use.
- The QEMU `hw/net/eepro100.c` model and the Visual Workstation wrapper `hw/i386/sgi/sgi-i82557.c` (sgi-origami
  `470ea4fa985a`), only to compare with the contract below.

No chip was read.

## PCI configuration

Established (manual, Tables 1 to 3, pp. 11 to 14). Class code `020000h`, interrupt pin INTA#. Three base address
registers: `0x10` is the control/status registers in memory space (4 KiB, prefetchable), `0x14` the same registers
in I/O space (32 bytes), `0x18` the flash window (1 MiB, not prefetchable). The 82557 always asks for the flash
window; the 82558 and 82559 ask for it only if an EEPROM bit says so. Both CSR windows are live at once and may be
mixed. The 82557 has no capability list and returns 0 from the cache line size register.

The vendor, device and subsystem ids are fixed on the 82557 B-step (`8086`, `1229`, subsystem 0). From the C-step on
they load from EEPROM words `0x0a` to `0x0c` (data sheet section 8.2): word `0x0a` bits 15:14 must read `01` for the
EEPROM to count, bit 13 chooses whether words `0x0b` and `0x0c` replace only the subsystem id and vendor id or the
device and vendor ids as well. While the chip reads the EEPROM after reset it answers configuration cycles with retry.

## SCB layout

The SCB is the first two dwords of the register window (manual p. 33, Table 12): the status word at offset 0 (byte 0
status of the command and receive units, byte 1 the interrupt status and acknowledge byte), the command word at
offset 2 (byte 2 command, byte 3 interrupt control), and the general pointer at offset 4. The manual advises
byte-wide accesses to the SCB, so that a command write does not disturb the interrupt-control byte (p. 33).

## Interrupt-control byte (SCB byte 3, command word bits 31 to 24)

| Fact | Grade |
|---|---|
| **Bit 25 `SI` (software interrupt) is write-only in effect.** Writing 1 generates an interrupt, writing 0 has no effect, **and reads of this bit always return 0**. So SCB byte 3 bit 1 reads 0 whatever was written. (Manual p. 37, Table 14.) | established |
| **Bit 24 `M` (mask) holds off the interrupt pin.** While 1 the chip does not assert INTA#. M takes precedence over bits 31 to 26 and over SI: writing 1 to both SI and M produces no interrupt (p. 37). | established |
| **A masked software interrupt is held, not lost.** The software-interrupt request waits while M is set; when M is cleared the interrupt propagates to the host (section 8.4, p. 137). | established |
| Bit 24 reads back as written. The manual does not say, but Linux reads byte 3, ORs in SI and writes it back to raise a software interrupt, which would unmask the line under its own poll loop if M read 0 (`e100_watchdog`), and the Windows PRO/100 and SGI drivers treat a byte 3 value of 1 as "masked". | inferred |
| Bits 31 to 26 are per-source masks (CX, FR, CNA, RNR, ER, FCP), present from the 82558 on and reserved in the 82557 (p. 37). | established |

## Interrupt status and acknowledge byte (SCB byte 1)

| Fact | Grade |
|---|---|
| **Status bits are latched and are cleared only by a host acknowledge.** Writing 1 to a set status bit acknowledges it; writing 1 to a clear bit is ignored; writing 0 does nothing (pp. 34 to 35). | established |
| **The interrupt line is level-triggered and stays asserted until every pending status bit is acknowledged.** The manual says the chip "supports latched level triggered interrupts" and that the line is PCI compliant and level-triggered (p. 35; section 8.4, p. 137). A new event while the line is already asserted does not cause an additional interrupt (p. 34). Acknowledging does not have to clear every bit in one write. | established |
| Status bit 10 of the status word (byte 1 bit 2, value `0x04`) is `SWI`, the software-interrupt status bit. It is set after SI is written and is cleared by acknowledging it; "setting the corresponding bit in the SCB Status word de-asserts the interrupt line" (p. 35; section 8.4, p. 137). Linux names it `stat_ack_sw_gen`. | established |
| The status word's other bits (byte 1) are CX/TNO 7, FR 6, CNA 5, RNR 4, MDI 3, SWI 2, FCP 0 (manual Table 13, pp. 35 to 36). CNA means the command unit left the active state (or, if Configure byte 6 bit 3 asks for CI, went idle); RNR that the receive unit left the ready state. | established |
| Byte 1 bit 1 (`0x02`), which the manual lists as reserved, is the early receive interrupt on 82558 and later parts (NetBSD `FXP_SCB_STATACK_ER`). | inferred |
| How many PCI clocks pass between the last acknowledge write and INTA# falling is not given. | unknown: would be settled by a logic-analyser capture of INTA# on a real card |

## Model needs

An 8255x model needs: byte 3 bit 1 reading 0; bit 0 reading back as written (inferred, see the interrupt-control byte); a masked software interrupt
kept pending and delivered when the mask clears; a reset that lowers the line; a single 32-bit write that carries mask bit and acknowledge byte
accepted; and INTA# asserted while any unacknowledged status bit remains and the mask is clear.

## Register window

The window is the control/status register block, six dwords, I/O or memory mapped (data sheet section 5.3.1 and Table 9,
printed p. 39; established). It starts with the SCB: status byte at `0x00`, interrupt status and acknowledge byte at `0x01`,
command byte at `0x02`, interrupt-control byte at `0x03`, general pointer at `0x04`. Then the PORT register at `0x08`, the flash control word at
`0x0c`, the EEPROM control bytes at `0x0e` and `0x0f`, the MDI control dword at `0x10` and the early receive DMA byte count at `0x14`
(Linux `struct csr`, checked against Table 9; established for the offsets). Bit meanings below are software expectations from Linux `e100.c`
unless the data sheet is named; a bit the driver never uses is left out rather than guessed.

| Register | What the driver relies on | Grade |
|---|---|---|
| Status byte `0x00` | RU state field `0x3c`: `0x08` no resources, `0x10` ready. The driver does not name the CU state bits. The manual (Table 13, printed p. 36) gives CU status in bits 7:6 (0 idle, 1 suspended, 2 low-priority-queue active, 3 high-priority-queue active) and RU status in bits 5:2 (0 idle, 1 suspended, 2 no resources, 4 ready, the rest reserved), bits 1:0 reserved. | established (manual) for the driver use |
| Status/acknowledge byte `0x01` | `0x04` software interrupt, `0x10` RU not ready, `0x20` CU left active, `0x40` frame received, `0x80` CU command done. The driver treats `0x00` as "not ours" and `0xff` as "card absent". Bit 3 is unnamed in the driver; the manual names it MDI (status word bit 11, set when an MDI cycle ends and only if MDI control bit 29 enables it), and bit 0 FCP (word bit 8, flow-control pause, 82558 and later; Table 13, printed p. 35). | established for the acknowledge rules above |
| Command byte `0x02` | RU command in bits 2:0: `0` no-op, `1` start, `2` resume (from suspended), `3` receive DMA redirect (82558 on), `4` abort, `5` load header data size, `6` load RU base, `7` RBD resume. CU command in bits 7:4: `0x10` start (from idle or suspended), `0x20` resume (ignored when idle), `0x30` high-priority start, `0x40` load dump address, `0x50` dump statistics, `0x60` load CU base, `0x70` dump and reset statistics, `0xa0` static resume (82558 on), `0xb0` high-priority resume. The chip clears the byte when it accepts the command. The general pointer carries the list or base address (start and load base), the dump address or the header size; the other commands ignore it (manual Tables 14 to 16, pp. 37 to 39). | established |
| Interrupt-control byte `0x03` | `0x01` mask all, `0x02` raise a software interrupt. Other bits are in the contract above. | established (manual) for the values |
| PORT `0x08` | Bits 3:0 select the function, bits 31:4 carry a 16-byte aligned host address: `0` software reset, `1` self test, `2` selective reset, `3` dump (writes the 596-byte dump area, ending in `0xA006` at dword 149), `7` dump wake-up packet (82559 on). A write in bytes takes effect when byte `0x0b` is written. After a reset, software waits about 10 us. The self test writes two words: a ROM signature, then a result with bit 12 general failure, bit 5 diagnose, bit 3 register and bit 2 ROM failures, and resets the chip afterwards with no interrupt (manual Tables 18 and 19, Figure 11, pp. 43 to 44). Linux clears the signature, sets the result to all ones, waits 10 ms and passes a zero result with a non-zero signature. | established |
| Flash control `0x0c` | The 82557 data sheet says the register enables writes to an external flash (Table 9); the developer manual's register map (Table 11, printed p. 32) marks the lower word at offset `0x0c` reserved. Neither Linux `e100`, NetBSD nor OpenBSD writes it, so no software read here depends on it. Bits unknown; an Intel flash utility's writes would settle them. | unknown |
| EEPROM control `0x0e` | `0x01` serial clock, `0x02` chip select, `0x04` data in to the EEPROM, `0x08` data out from it (bits 19:16 of the dword at `0x0c`). Protocol in [EEPROM](#eeprom). The manual draws only bits 23:16 of that dword (Figure 12, p. 46) and no driver read here touches byte `0x0f`; its bits are unknown. | established, except byte `0x0f` |
| MDI control `0x10` | Data in bits 15 to 0, PHY register in bits 20 to 16, PHY address in bits 25 to 21, write command `0x04000000`, read command `0x08000000`, ready bit `0x10000000`. The registers behind it are the PHY's IEEE 802.3 MII set (manual section 7.2). The driver polls ready before and after each command. A write in bytes or words takes effect when byte `0x13` is written; software writes ready as 0 with the command, and the chip sets it when the cycle ends (manual section 6.3.5, pp. 49 to 51). | established |
| Early receive count `0x14` | Not used by Linux. Read-only; it mirrors the internal receive DMA byte count: bits 10:3 hold the count (8-byte granularity, bits 2:0 read 0), bits 13:11 are reserved and zero; the manual does not describe bits 31:14 (manual section 6.3.6, Table 27, printed pp. 51 to 52). It reloads with the next receive buffer's size and counts down as the DMA passes frame bytes (same section). | established (manual) for the fields named; unknown for bits 31:14, which the manual does not describe; a register read on a real part would settle them (hardware-only) |
| Early receive interrupt `0x18` | 82558 on. A length X in 8-byte units: the chip interrupts about X units before the end of a length-typed frame (also IPX and IP frames if configured); zero disables it (manual section 6.3.7, pp. 52 to 53). Reported in status byte 1 bit 1 (inferred, above). | established (manual) |
| Flow control `0x19` to `0x1a` | 82558 on (bits 23:8 of the dword at `0x18`). Bits 2:0 of byte `0x19` set the receive FIFO threshold (`0` 0.5 KiB, `1` 1 KiB, then 0.25 KiB steps to `7` 2.5 KiB); byte `0x1a` has Xon (bit 0, write 1 to clear the Xoff request, reads 0), Xoff (bit 1, write 1 to request), and read-only FC full (bit 2), FC paused (bit 3) and FC paused low (bit 4) (manual Table 30 and text, pp. 53 to 54). | established |
| Power management driver `0x1b` | 82558 on. Write-1-to-clear bits 31 link change, 30 magic packet, 29 interesting packet (82559); bit 27 TCO ready (read/write); all default 0 (manual Table 32, p. 55). | established |
| General control `0x1c` | 82559 on. Bit 0 keeps the PCI clock running, bit 1 allows deep power-down on link loss; reset 0 (manual Table 34, p. 56). | established |
| General status `0x1d` | 82559 on. Read-only: bit 0 link up, bit 1 100 Mbps, bit 2 full duplex (manual Table 36, p. 57). Accessing `0x1c` upward on older parts is unpredictable (p. 31). | established |

The MDI control dword also has an interrupt-enable bit 29 (the chip raises the SCB status MDI interrupt when a read or write ends) and a two-bit opcode in bits 27:26, `01` write and `10` read (manual Table 26, printed p. 50; established).

## Reset values

Established (data sheet, Table 8, printed p. 38): a hardware reset resets all internal registers; a software reset (PORT write of `0`) resets all internal registers except the PCI configuration registers; a selective reset (PORT write of `2`) keeps configuration and loses all other setup; a self test (PORT write of `1` with an address) runs a selective reset first and a software reset after. After reset the chip is in an operational default state but cannot transmit or receive until a Configure command is issued (section 5.2). The PCI device ID is `0x1229` and vendor `0x8086`, revision 02h for the 82557C, with the subsystem fields zero unless an EEPROM supplies them (section 8.2, p. 53). Established (manual section 6.3.3.1, p. 43): a software reset clears the CSR, so the status and interrupt-control bytes, the general pointer and the MDI register read zero, both units are idle and the interrupt line is unmasked. The statistics counters start at zero (p. 42), general control and the power management bits at zero. Until an Individual Address Setup command runs, the chip takes `FF:FF:FF:FF:FF:FF` as its station address (p. 61), and a software reset empties the multicast hash table (p. 83). A selective reset keeps the CU and RU base addresses, header size, error counters, configuration and addresses, and idles both units (Table 8, p. 30).

## EEPROM

A serial EEPROM of 16 to 256 words hangs off the chip (the 82557 takes 64 words only, data sheet section 8.4). Software
raises chip select, clocks out a start bit, a two-bit opcode (`10` read, `01` write, `11` erase, `00` with the address
for write enable and disable) and the address, most significant bit first, one data bit per clock pulse. The address
is 6 bits for 64 words and 8 bits for 256; the EEPROM drives data out low after the last address bit, which is how a
driver finds the size. Then 16 data bits follow, most significant first. The clock needs 1 us high and low and a 4 us
period, chip select 1 us low between instructions (manual section 6.3.4, pp. 46 to 49). Established.

The words drivers use (established as software expectations): 0 to 2 the station address; 3 bit 7 enables MDI/MDI-X
switching and 6 gives the PHY (bits 13:8 device type, 7:0 address, bit 15 serial only; NetBSD; Linux reads bits 11:8);
`0x0a` the ID word above; `0x0d` management flags; the last word makes the 16-bit sum of all words `0xBABA`.

## Bring-up sequence

Established (Linux `e100_hw_init`, `e100_up`). Allocate the receive and command lists, then: selective reset, wait 20 microseconds, software reset, wait 20 microseconds, mask the interrupt line (it is unmasked after reset). Run the PORT self test with a host buffer address, wait 10 ms and check the signature and result words. Initialise the PHY, load the command-unit and receive-unit base addresses (SCB commands with a zero base), load microcode where the stepping needs it, then run Configure and Individual Address Setup commands, dump and reset the statistics counters, and leave interrupts masked. After that the driver sets the multicast list, starts the receive unit, requests the interrupt and unmasks. The chip does not answer PCI configuration cycles until it has read its EEPROM after reset; it retries them (data sheet section 8.3, p. 54).

## DMA and descriptor formats

Established (Linux `e100.c`). Everything is a list in host memory linked by 32-bit bus addresses.

- A command block (CB) has a 16-bit status (`0x8000` complete, `0x2000` ok), a 16-bit command (opcode in the low bits, `0x2000` interrupt on completion, `0x4000` suspend, `0x8000` end of list), a 32-bit link to the next CB, then a payload. Opcodes: `0` no-op, `1` individual address setup, `2` configure, `3` multicast setup, `4` transmit, `5` microcode, `6` dump, `7` diagnose, with the `0x08` (flexible mode) and `0x10` (CRC supplied from frame memory, not computed by the controller) flag bits on transmit.
- A transmit CB is status and command, link, the buffer descriptor array address (offset 8), then at offset `0x0c` a byte count (bits 13:0, bit 15 EOF), the transmit threshold in 8-byte units (1 to `0xE0`) and the descriptor count. Command bit 3 selects flexible mode and bit 4 (NC) takes the CRC and source address from memory. In simplified mode the array address is all ones and the frame (at most 2600 bytes) starts at offset `0x10`; in flexible mode each array entry is a 32-bit buffer address (absolute) and a 14-bit size with bit 16 ending the list (82558 on). Data at `0x10` is sent first (manual Figures 19 and 20, pp. 83 to 85).
- Setup payloads start at offset 8: Individual Address Setup the six-byte address, Configure its bytes, Dump the address of a 596-byte buffer. Diagnose sets status bit 11 if it fails (manual sections 6.4.2.2 to 6.4.2.8).
- The command unit runs the list until a block with end-of-list (it goes idle) or suspend (it suspends), raising CNA on either and CX after each block with the interrupt bit (manual pp. 83 to 84).
- After filling an RFD with end-of-list set the receive unit goes to no resources, after one with suspend set it suspends, and both raise RNR. Frames are dropped while it is not ready; only the no-resources state counts them as resource errors (manual section 6.5.4, p. 108, and Table 17).
- A receive frame descriptor (RFD) is a 16-bit status, a 16-bit command (bit 15 last, bit 14 suspend), a 32-bit link added to the RU base, a reserved dword (Linux's RBD pointer), an actual count (bits 13:0, with bit 15 EOF and bit 14 F set by the chip) and a buffer size, followed by the frame (manual Figure 25, p. 100). Software clears EOF and F before reusing it.
- The configure payload is 22 bytes. Those a model needs: byte 6 bit 4 standard (not extended) transmit block, bit 5 standard statistics counters, bit 7 save bad frames; byte 7 bit 0 discard short frames; byte 8 bit 7 CSMA disable (82558 on); byte 15 bit 0 promiscuous, bit 1 broadcast disable; byte 18 bit 0 padding stripping, bit 1 transmit padding, bit 2 receive CRC transfer, bit 3 long receive; byte 20 bit 6 multiple individual addresses; byte 21 bit 3 multicast all (manual section 6.4.2.3, pp. 60 to 81).
- Data structures are word aligned (transmit buffers byte aligned); the PORT self test and dump areas are 16-byte aligned (manual Table 10, p. 31).
- A statistics dump writes 32-bit counters (16 on the 82557, more later): transmit good 0, max collisions 4, late collisions 8, underruns 12, lost carrier 16, deferred 20, single 24, multiple 28 and total collisions 32, receive good 36, CRC 40, alignment 44, resource 48, overrun 52, collision 56, short 60; then a completion dword, `0xA005`, or `0xA007` after dump and reset (manual Table 17, pp. 40 to 43).

## Byte order

Established (data sheet pin description): the chip uses little-endian byte ordering on the PCI bus, AD0 to AD7 carrying the least significant byte. Descriptors are little-endian words in host memory (Linux declares the fields `__le16` and `__le32`); the chip has no swap control. A big-endian host swaps in software or through its bridge's byte-lane rules. Established for the descriptors.

## Error behaviour

- A CB or RFD's status word carries completion and ok bits; the chip posts the status of the command and receive units in SCB status bytes and raises the interrupt causes in byte 1 (interrupt contract above). Established for the SCB (manual). Linux tests only the complete (`0x8000`) and ok (`0x2000`) bits of a CB or RFD status.
  The manual's tables give the rest (established, manual Revision 1.3). Transmit command block: C (bit 15) means the transmit DMA finished with the frame, not that it reached the wire; OK (bit 13) is always set with C; U (bit 12) means an underrun happened on this or an earlier frame since the last status update, and the transmit underrun counter also counts it; bits 11:0 are zero (printed p. 83). Receive frame descriptor status (Table 52, printed pp. 101 to 102): bit 11 CRC error in an aligned frame, bit 10 alignment error, bit 9 out of buffer space, bit 8 DMA overrun failure to get the bus, bit 7 frame too short (under 64 bytes with CRC), bit 5 type frame (type/length field 0 or above 1500), bit 4 receive error (RX_ER seen during the frame, which also bumps the CRC error counter), bit 2 no address match, bit 1 individual-address mismatch (set for multicast and broadcast), bit 0 receive collision on the 82557 and 82558 and a TCO indication on later parts; bits 12, 6 and 3 are reserved. Bits 11, 10, 8, 7 and 4 can be set only in the save-bad-frames mode.
- The receive unit goes to "no resources" when it runs out of RFDs (`0x08` in the SCB status byte, Linux `rus_no_res`) and must be restarted by the driver. Established.

## Timing and ordering

Established. Ordering that matters: write a command byte, not the whole command word, so the interrupt-control byte is not disturbed (SCB layout, above); acknowledge by writing the status byte back; the chip raises an interrupt after a CB marked interrupt-on-completion completes. Linux waits for the SCB command byte to read zero (the previous command accepted) before it writes the general pointer and the next command. The delay from the last acknowledge to INTA# falling is unknown ([Interrupt-status byte](#interrupt-status-and-acknowledge-byte-scb-byte-1)).

## Revision differences

- PCI revisions: the data sheet says the 82557C presents `0x02` whatever its EEPROM holds, and Linux numbers the 82557 A, B and C steps 0, 1 and 2. The developer manual's Table 2 instead lists A, B, C as `01`, `02`, `03`; the two sources nearest the silicon agree on C = `02`, so that is inferred. Later parts: 82558 `04`, `05`; 82559 `06` to `08`; 82559ER `09`; 82550 `0c` to `0e`; 82551 `0f`, `10` (manual Table 2, p. 13).
- The 82557C (data sheet section 8.2) presents its fixed revision, and loads ids from the EEPROM (PCI configuration, above). The data sheet marks the registers that changed from the 82557B. Established (data sheet, as cited above).
- Later parts (82558, 82559, 82551, ICH LAN) add the per-source interrupt masks and the 82559-specific features; the interrupt page notes bits that are "not in the 82557". Linux selects microcode by PCI revision: `0x08` (82559 D101M) and `0x09` (D101S) load optional CPUSaver images, and `0x0f` and `0x10` (82551) load the D102E image, which also fixes B-step inline receive bugs, and fail initialisation without it, whatever the stepping within those revisions. ICH parts and every other revision, including `0x0c` to `0x0e`, load none (Linux `e100_request_firmware`). Established.

## Algorithms

The chip filters multicast with a 64-bit hash table, so some unwanted frames get through. Multicast Setup carries a
byte count (rounded down to a multiple of 6; zero empties the table) and the addresses from offset `0x0a`; the chip
clears the table, runs each address through its CRC and sets the bit that CRC bits 7:2 point to. A frame with the
group bit set is accepted if its bit is set, or if the multicast-all bit is set. Configure byte 20 bit 6 applies the
same table to unicast addresses (multiple individual addresses) (manual section 6.4.2.4, pp. 82 to 83). Established.
The chip also keeps the on-chip statistics counters above.

## Errata and driver workarounds

Software expectations from Linux `e100.c`; no vendor errata sheet is held.

- 82557 (PCI revisions `0x00` to `0x02`, steppings D100 A to C): every 2 seconds, link change or not, the driver reissues the Configure and Multicast Setup commands "to workaround a 557 lock up" (`e100_watchdog`, `e100_set_multicast_list`).
- ICH LAN parts at 10 Mbit half duplex need a software workaround for a transmit hang.
- Microcode loads depend on the PCI revision ([Revision differences](#revision-differences)).
- The PRO/100 and SGI drivers read byte 3 of the SCB as "masked" ([Interrupt-control byte](#interrupt-control-byte-scb-byte-3-command-word-bits-31-to-24)).

## Board wiring

On the Visual Workstation 320 the 82557 sits on Lithium bridge A at device 3 and raises INTA to interrupt line 3 (inferred from software; [Visual Workstation interrupt routing](../../platforms/visws/interrupts.md#the-path)). SGI's setup file for the board matches `8086:1229` with subsystem 0 and revision 1 or 2 ([NT drivers](../../software/visws/nt-drivers.md#ethernet-sgincen5sys-and-sgienetinf-package-40175)). The PROM's 82557 driver carries PHY names for DP83840, i82553, i82555 and i82503 ([boot path](../../software/firmware/visws/boot-path.md#boot-devices-and-drivers-11005)), which does not say which is fitted. The fitted PHY, and the board's EEPROM contents and LED wiring, are unknown; a photograph of the board settles the PHY and an EEPROM dump the contents (hardware-only). A PHY that is the only one on the management bus answers at address 1 (manual section 7.1, p. 117). See also the NT driver reading ([Ethernet and USB input](../../software/visws/ethernet-and-usb-input.md)).

## Software expectations

Inferred from software, from the held driver builds: the SGI NT driver (`sgincen5.sys`) and the Intel builds test interrupt delivery at start-up by setting the software-interrupt bit, waiting up to 0.5 s for the interrupt routine to clear a flag, then restoring byte 3. They return "not mine" from the interrupt routine when byte 3 is non-zero. Details and addresses: [Ethernet and USB input](../../software/visws/ethernet-and-usb-input.md#1-the-8255x-system-control-block-byte-3-and-interrupt-delivery).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [PCI configuration](#pci-configuration), [Register window](#register-window), [SCB layout](#scb-layout) and [EEPROM](#eeprom) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupt-control byte](#interrupt-control-byte-scb-byte-3-command-word-bits-31-to-24) and [Interrupt status and acknowledge byte](#interrupt-status-and-acknowledge-byte-scb-byte-1) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) and [Model needs](#model-needs) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at fccd98143ace on 2026-12-28, against this page, the developer manual, the data sheet and QEMU `sgi-origami`
470ea4fa985a (`hw/net/eepro100.c`, `hw/i386/sgi/sgi-i82557.c`): 14 gaps fixed (multicast is a hash, not a perfect-match
list; the 82557 step revisions; the mask bit's label; CSR reset values; PCI configuration; EEPROM protocol and words;
command codes; PORT self test and dump; the 82558 and 82559 registers; the early receive status bit; command and receive
unit behaviour; descriptor layouts; configure bytes; the statistics dump), 6 hardware-only, 19 model approximations
listed below.

Hardware-only gaps:

- The delay from the last acknowledge to INTA# falling.
- The flash control bits at `0x0c` (no driver read here writes them).
- Byte `0x0f` of the EEPROM control dword.
- Bits 31:14 of the early receive count.
- Which PHY the Visual Workstation board carries.
- The board's EEPROM contents and LED wiring.

Model approximations:

- Byte 3 bit 1 (SI) reads back as written. Only the Visual Workstation wrapper clears it.
- A 32-bit write at SCB offset 0 stores the bytes, over the status byte too, but does not acknowledge, issue the command
  or re-evaluate the line.
- The mask covers status bits 7 to 4 only, so the ER and FCP masks do nothing; the masks also act on the 82557.
- An MDI cycle sets the MDI status bit even with the interrupt enable clear.
- A reset keeps the pending interrupt and does not lower the line. A software reset also keeps the configuration,
  CU and RU base addresses, dump address and counters.
- CSR reset values are zero except MDI control, which holds PHY address 1.
- The station address after reset is the configured MAC address, not broadcast.
- The PORT self test passes at once and does not reset the chip; PORT dump and the Dump command are missing (the
  command completes without OK).
- A command list stops after 16 blocks and the unit stays active.
- CU resume from idle runs the list; CU static resume and the high-priority commands are missing.
- RU load header size, DMA redirect and RBD resume are missing.
- A transmit with NC set is not sent.
- A filled RFD gets its count without the EOF and F bits.
- A frame that arrives while the receive unit is not ready raises RNR and counts a resource error each time, idle or
  suspended included.
- Selective and software reset rewrite EEPROM words with the MAC address, `0x4000` at word 5 (`0x0100` on the 82557B
  and C), PHY word 1 and the checksum; the ID word `0x0a` is not used.
- MDI answers only PHY address 1, registers 0 to 6, with fixed values.
- A 32-bit read at `0x0c` returns the EEPROM bits in the low half.
- The early receive count at `0x14` is not modelled.
- The I/O window is 64 bytes, not 32, and the flash window is 128 KiB of CSR aliases, not 1 MiB of flash. `i82557c`
  presents revision `0x03`.
