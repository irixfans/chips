# DP83840A and DP83843 Ethernet transceivers

The Ethernet controller on the Origin 200 and Origin 300 base I/O boards reaches its
10/100 Mb/s transceiver only through the MII management registers. The Origin 200 carries
a DP83840A. The Origin 300 IO-8 board carries a DP83843. This page records the published
facts about the two parts that this repository does not already hold, and what is still
unknown. `devices/dp83843/registers.toml` holds the register fields of BMCR, BMSR, ANER, LBR, 10BTSCR, PCSR and PHYCTRL (generated reference
`devices/dp83843/registers.md`); ANAR, ANLPAR, ANNPTR, PHYIDR1 and PHYIDR2, PHYSTS, MIPSCR, MIPGSR, DCR, FCSCR and RECR are described only in the sections below and have no register entry. The DP83840A register map is summarised in
[DP83840A on the Origin 200](#dp83840a-on-the-origin-200); this repository has no machine-readable
register file for it.

Also searched as: DP83840, DP83840A, DP83843, DP83843BVJE, PHYTER, `nsphy`, `nsphyter`, "ethernet PHY",
"MII transceiver", "10/100 transceiver", "PHY address", `enet_phy_reg`, `ef_phyunreset`.

Each fact carries one of the labels used across this repository. **Established** means
the datasheet, a public driver, the IRIX source or a shipped binary states it, with the citation. **Inferred** means a reasoned
reading of established facts. A printed line from a published boot log of real hardware, cited by its source, is also established. **Unknown** means not settled, with the route that
would settle it.

## Sources

- **DP83843 datasheet, revision B** (TI publication SNLS021B), cited as `DP83843 revision B datasheet, PDF p. N
  (printed p. M)`. The chip page for the IOC3 already cites this document for the reserved
  register ranges. The page numbers were re-read against the PDF: the PDF page is the printed page plus one
  (register map Table 5 on PDF p. 46, BMCR Table 6 on pp. 47 to 48, BMSR Table 7 on pp. 48 to 49, ANER Table 12 on
  p. 53, LBR Table 21 on pp. 59 to 61, 10BTSCR Table 22 on p. 61, loopback prose in section 3.10 on p. 34).
- **DP83840A datasheet, version A** (National Semiconductor, literature number SNLS006A), held in the
  Library (`misc/theretroweb.com_chip_documentation_dp83840avce-67a4e1341449e807271366.pdf`), cited by
  section and printed page. Its register map is section 4.0 (printed p. 42) and the reset rules are
  section 3.10.3 and the timing table in section 8.9.
- **OpenBSD sgi mailing list, "Origin 300 with NUMA link"**, Maurice Janssen, 2014-02-12.
  The post quotes a boot log from a real Origin 300. The same post is already a source for
  the [IOC3 page](../ioc3/README.md), which carries the Origin 300 supplement.
- **OpenBSD MII device table** (`sys/dev/mii/miidevs`), for the model numbers of the National
  Semiconductor PHYs. Re-read at the OpenBSD pin `7011342f6a72`: `DP83840` is model 0, `DP83843` model 1 and `DP83815` model 2 under the National Semiconductor OUI
  (`miidevs`, lines 274 to 276). The facts that depend on them stay inferred.

- **IRIX source (6.5.7)**: the `ef` Ethernet driver and its errata table, and the PROM transceiver
  diagnostic `diag_enet_phy_reg` with its loopback test. It predates the DP83843 boards.
- **Shipped SGI binaries**: the IRIX 6.5.30 IP35 kernel and its `if_ef.o`, IP27 PROM 6.156 and IP35 PROM
  6.210 (PROM addresses below are in the loaded IO PROM segment).

## Identity and placement

- **The Origin 300 IO-8 transceiver is a DP83843 at MII address 1.** Established: the boot log
  quoted in the mailing-list post shows `iec0` attached under the IOC3 and the transceiver
  answering at `phy 1`, with the line `nsphyter0 at iec0 phy 1: DP83843 10/100 PHY, rev. 0`.
  The OpenBSD driver name `nsphyter` belongs to the DP83843 part, not to the DP83840A.
- **The identity registers read as PHYIDR1 `0x2000`, PHYIDR2 `0x5C10` on the DP83843 at
  revision 0.** Inferred. PHYIDR1 is the OUI's upper bits and is the same for both parts. In
  PHYIDR2 the model field is bits 9 to 4, and the DP83843 model is 1 where the DP83840 is 0,
  so the same OUI decodes to `0x5C10` for the DP83843 and to `0x5C0x` for the DP83840 family.
  This relies on the OpenBSD model constants (re-read, see Sources) and on the datasheet's PHYIDR2 layout, so the value is the arithmetic of those two.
- **The IRIX probe accepts this identity from 6.5.30, not in 6.5.7.** `ef_phyprobe` forms PHYIDR1 followed
  by PHYIDR2 without its revision nibble. The 6.5.7 source accepts `0x20005c0` (model 0) and no `0x20005c1`;
  the 6.5.30 driver and the IP35 PROM's copy accept both (established, `if_ef.o` `ef_phyprobe` `0x1098`
  and IRIX source; PROM `phyprobe` `0xc0000000130a6140`).
- **Which part the page describes.** The source is the DP83843BVJE datasheet (TI SNLS021B), which identifies PHY model 1 and
  revision field 0 (established). It does not say which package or silicon a given board carries, so revision 0 is a property of
  the part's identification, not a measurement of any board's package. The Fuel base I/O board uses the same PHYTER as the
  Origin 300 IO-8 (established: the Fuel base I/O firmware reads out all 32 registers, see the IOC3 page).
- **The Origin 200 DP83840A** answers at MII address 31 and reads as revision 1; see
  [DP83840A on the Origin 200](#dp83840a-on-the-origin-200).

## Autonegotiation restart

The DP83843 datasheet describes the restart in these terms. Each is established unless noted.

- BMCR bit 9 (restart autonegotiation) is read and written, and self-clears (PDF p. 48,
  printed p. 47). It reads one until the PHY initiates autonegotiation, then clears.
- A restart suppresses link pulses until a break-link timer of about 1.5 seconds expires
  (PDF p. 31, printed p. 30). A renegotiation request halts transmit data and link pulses for
  that interval.
- Completing negotiation takes roughly 2 to 3 seconds as a general estimate (PDF p. 31). The
  datasheet does not say whether that estimate includes the break-link interval.
- Software clearing bit 9 after the request does not cancel negotiation (Table 6).
- A part strapped to a forced mode needs BMCR bit 12 cleared and then set before negotiation starts (section
  3.1.5, PDF p. 30). The ANAR abilities are what the next negotiation sends (section 3.1.2); a write while a
  link is up changes nothing until a restart or link loss (inferred: ANAR only feeds the FLP bursts).
- A partner without negotiation is found by parallel detection: ANLPAR reads `0x0081` (100 Mb/s) or `0x0021`
  (10 Mb/s), ANER bit 0 reads zero and BMSR bit 5 sets; a bad detection sets ANER bit 4 (section 3.1.3 and
  Table 12, PDF p. 53). From a negotiating partner ANLPAR also carries the acknowledge bit 14 (Table 11).
- What SGI software waits: the 6.5.7 driver polls for completion for about 2 seconds and the 6.5.30 driver for
  about 3 (`ef_phyinit`, 30000 polls of 100 microseconds), then writes BMCR `0x1000` and assumes 10 Mb/s half
  duplex. Neither restarts negotiation. The IP35 PROM's external-cable loopback test sets bit 9 and polls 2000
  times at 1 ms (established, IRIX source, `if_ef.o` `0x14e8`, PROM `diag_enet_loop` `0xc0000000130bccf4`).

**Unknown:**
- When bit 9 clears relative to the break-link interval. The datasheet allows it to clear when
  the request is accepted, or to hold through the break-link interval and clear when link pulses
  start. The datasheet's "initiated" wording reads as the second, and a Fuel diagnostic expects the bit
  still set 5 ms after the write (below). Route: read BMCR and BMSR before the restart, immediately after it, near 5 ms after it,
  across break-link expiry, and after negotiation completes, on a DP83843 of the board's revision,
  with the partner, cable and timestamps recorded.
- Whether disabling autonegotiation while a restart is pending cancels the break-link interval,
  and when a forced link becomes valid. Route: the same capture, with autonegotiation disabled at
  two points, once during break-link and once after negotiation starts.

## Forced mode and link status

- With BMCR bit 12 (autonegotiation enable) clear, bit 13 selects the forced speed and bit 8
  the forced duplex (PDF pp. 47 to 48, printed pp. 46 to 47, Table 6).
- BMSR bit 5 (autonegotiation complete) and bit 2 (link status) report different conditions.
  A forced link can be valid without a completed autonegotiation (PDF pp. 48 to 49, printed
  pp. 47 to 48, Table 7).
- BMSR bit 2 latches a link loss low until software reads the register (PDF p. 49, printed p. 48).
- The link-validity criteria are left to the implementation (PDF p. 49).
- **Unknown:** the settling time of the link after a forced-mode write, and the bit 5 readback
  after autonegotiation is disabled during a pending restart. No public page gives either.

## Loopback

- Setting BMCR bit 14 (loopback) sets LBR bits 5 (Twister loopback) and 4 (10 Mb/s ENDEC
  loopback) automatically (PDF p. 34, printed p. 33, and Table 21, PDF p. 60, printed p. 59).
- Table 21 also says a BMCR bit 14 write overrides the values in bits 9 to 7, 5 and 4 (PDF p. 60).
- The IP35 PROM's loopback test ORs LBR bit 5 and writes BMCR `0x2100` (Twister), `0x6100` (100 Mb/s) or
  `0x4100` (10 Mb/s, with LBR bit 4 ORed in as well), and resets the PHY afterwards, so it never reads LBR
  after clearing BMCR loopback (established, `diag_enet_loop` `0xc0000000130bccf4`).
- Writing either value to BMCR bit 14 returns the LBR 100 Mb/s data-path field, bits 9 to 7,
  to normal operation (PDF p. 34).
- **Unknown:** whether LBR bits 5 and 4 stay set after BMCR loopback is written back to zero.
  The datasheet does not give their readback then. Route: an LBR readback on a physical part
  after a loopback write of one and then of zero.
  No SGI driver or PROM reads it then.
- **Unknown:** whether BMCR loopback cancels a pending restart request. The datasheet does not
  say. Route: write BMCR restart, then BMCR loopback within the break-link interval, and read BMCR and
  BMSR across the next 4 seconds on a physical part.
- **Conflict:** the loopback prose (section 3.10, PDF p. 34) names a Dig_Loop bit 6 of LBR that a BMCR loopback
  write clears. Table 21 (PDF p. 60) marks bit 6 reserved, read only, reads as 0. Both are in the same datasheet
  revision and neither is settled, so bit 6 has no field in `devices/dp83843/registers.toml`.
  **Unknown:** whether bit 6 stores a write. Route: write `0x0040` to LBR on a physical part and read it back.
- LBR bits 9 to 7 (100_DP_CTL) select 0 normal, 1 CorePhy loopback, 3 normal fibre; the other values are reserved. They reset
  to 3 when the FXEN strap is true and 0 otherwise (Table 21, PDF p. 60; section 3.10, PDF p. 34; established).

## Register 8 and the other reserved addresses

Register `0x08` (the IEEE link-partner next-page register, ANLPNPR) does not exist on this part: the datasheet's register map
(Table 5, PDF p. 46) lists `08h` to `0Fh` and `1Ah` to `1Fh` as reserved, and the link partner's next-page contents are read from
register 5 (ANLPAR) once next-page exchange is in use (Table 11, PDF pp. 50 to 52; established). The datasheet states no read value
for the reserved addresses; zero is inferred from the way every reserved bit inside a defined register reads as zero (**unknown**
for the addresses themselves, settled by one read of register 8 on a physical part). The Fuel base I/O firmware's read-out of all
32 registers is on the [IOC3 page](../ioc3/README.md).

## Isolate and power down

- BMCR bit 10 (isolate) cuts the part off from the MII data inputs and outputs, but serial
  management still answers and the TD outputs keep sending idles or link pulses (PDF p. 34,
  printed p. 33, section 3.9; Table 6, PDF p. 48, printed p. 47). Link signalling therefore
  continues while isolate is set.
- Isolate resets to one only when the PHY address latches `00000`, and otherwise to zero. After
  reset only software changes it (PDF p. 48, printed p. 47; section 2.4.2 on PHYAD). The board's
  part answers at address 1 in the boot log quoted above, so the rule gives zero there. That
  reading is inferred from the observed address, not read from a board's strap pins.
- BMCR bit 11 (power down) stops the part transmitting or receiving on an active network and
  disables Wake-on-LAN and receive reaction (PDF p. 47, printed p. 46, Table 6).
- **Unknown:** what a restart request does while power down is set. The datasheet does not
  define whether bit 9 reads back one, or whether negotiation completes, in that state. Route: a
  BMSR and BMCR readback on a physical part after a restart with power down set.

## Registers 16h to 19h, strap bits and the mode readback

Fields, access and reset values of the four registers are in `registers.toml`; this section holds what does not fit a
field.

- **PCSR (16h).** Table 20 (PDF pp. 57 to 59, printed pp. 56 to 58; established). All bits are read-write except
  CIM_STATUS (bit 4, read only) and FEFI_EN (bit 14), which reads zero and ignores writes while BMCR bit 12 is set
  and reads one and ignores writes while PHYCTRL bit 5 (FX_EN) is set. The datasheet does not say which rule wins when both are set, and fibre mode needs autonegotiation off. **Unknown:** the bit 14 readback with both set. Route: a PCSR read on a physical part with FX_EN and autonegotiation both set. Bits 14 and 5 are the strap-latched bits;
  CIM_DIS (bit 5) latches the complement of the THIN/REPEATER strap. For a node strap the register resets to
  `0x0020` (inferred: this board's strap is not held). The register holds descrambler, transmit-test and
  error-code controls for the 100 Mb/s path; a driver that only does MII management never touches it.
- **LBR (17h).** Bit 14 (BP_STRETCH, bypass of LED stretching) is the one bit above the bypass range; bits 13 to 10
  are bypass bits and bits 9 to 7 the 100 Mb/s data-path control (established, Table 21). Bit 12 is driven internally
  while PHYCTRL bit 5 is set.
- **10BTSCR (18h).** Bits 15, 14 and 13 are read only; bits 12 and 11 are the serial-mode straps; bit 9 enables
  AUI/TPI autoswitch and bit 5 selects AUI (established, Table 22, PDF pp. 61 to 62).
- **PHYCTRL (19h).** Bits 4 to 0 hold the PHY address latched from the PHYAD pins, bit 9 the repeater strap and
  bit 5 the fibre strap (established, Table 23, PDF pp. 62 to 63). A latched address of zero sets BMCR isolate;
  writing zero to the field afterwards does not. Whether the part moves to the newly written address on the MII is
  inferred from the field being read-write (the datasheet states no effect); a read of 19h on the board would settle
  it.
- LBR bits 13 to 7, 10BTSCR bits 12 and 11, PHYCTRL bits 9 and 5 and PCSR bits 14 and 5 are the strap-latched bits
  (established). The board's straps are not verified, so their reset values on the Origin 300 are unknown.
- **What the part does with them set.** The datasheet defines each as a mode change and never says the link goes
  down: 4B5B or scrambler bypass moves symbols or unscrambled data to the MII; the serial bits select 10 Mb/s serial
  MII (not supported at 100 Mb/s); repeater makes CRS follow receive activity only; fibre mode needs autonegotiation
  off; AUI selection and autoswitch choose the AUI port (all established). What BMSR link status reads in those modes
  is not stated: unknown; a read of BMSR and PHYSTS on a part with each strap set would settle it. The QEMU model
  reports the link down whenever any of the bypass, serial, autoswitch, AUI, repeater or fibre bits is set, because it
  models none of those modes. That is inferred, not part behaviour. No Origin software is known to set any of
  them.
- 10BTSCR bit 7 reads one in full-duplex or repeater mode (established, Table 22).

## Reset values

- BMCR has no single reset value: Table 6 (PDF pp. 47 to 48, printed pp. 46 to 47) gives a per-bit default (established). Bits 15, 14, 11, 9, 7 and 6:0 reset to zero; bit 10 (isolate) resets to one when the PHY address latches `00000` and to zero otherwise; bits 13 (speed), 12 (autonegotiation enable) and 8 (duplex) are strap-set. Section 3.1.2 (PDF p. 29) says the AN0 and AN1 pins do not affect BMCR, which conflicts with the table's text; the datasheet does not reconcile them, so the strap-set bits are unknown here (route: a BMCR read on the board before any write).
- BMSR resets to `0x7849` with no link and no completed negotiation (established, PDF pp. 48
  to 49). That value has bit 6, preamble suppression, set.
- ANER resets to `0x0004` (established, PDF p. 53, printed p. 52). Bit 2, next-page capability,
  is permanently one.
- LBR and 10BTSCR reset to zero in the nominal table for copper, nibble-mode straps (established
  for the table; the strap-dependent bits above are not covered by that reading).
- ANNPTR (register 7) resets to `0x2001` on the DP83843BVJE, not the `0x2801` its register table gives.
  The table's default has MP (bit 13) one, TOG_TX (bit 11) one and CODE one; the part's User Information
  entry 7.6 says the toggle bit initialises to zero whatever ANAR bit 11 holds (established, DP83843
  revision B datasheet, Table 13 on PDF p. 54 and section 7.6 on PDF p. 44, printed pp. 53 and 43).
  The combination of the two into `0x2001` is inferred.
- ANAR (`04h`) resets from the AN0 and AN1 straps (Table 3, printed p. 29, PDF p. 30). Both at mid level gives
  `0x01e1`, all four modes advertised; both low gives `0x0061`, and the other pairs give other values. The
  board's AN pin levels are unknown, so the ANAR reset is unknown here (route: read ANAR before any write).
- The full strap table (Table 3, PDF p. 30), as AN1, AN0 with M the mid level: M M `0x01e1`; 0 0 `0x0061`;
  0 1 `0x0181`; 1 0 `0x00a1`; 1 1 `0x0021`, all with negotiation; 0 M `0x0021`, 1 M `0x0041`, M 0 `0x0081`
  and M 1 `0x0101` are forced modes, where PHYSTS bit 9 reads zero. Bits 4 to 0 are the selector 00001.
- The repeater pin has an internal pull-up: a floating pin selects repeater mode, and a node board pulls it
  low (section 3.8, PDF p. 34).
- PHYIDR1 and PHYIDR2 are fixed identity values, not reset-dependent; see Identity and placement.

## DP83840A on the Origin 200

- **Placement.** Established: 31 published Origin 200 boot captures all print
  `nsphy0 at iec0 phy 31: DP83840 10/100 PHY, rev. 1`, and the nine with a second controller print
  `nsphy1 at iec1 phy 31`. The part answers at MII address 31, not 1 (OpenBSD attach lines, kept in the
  Origami boot-log archive `dmesgd-ip27`).
- **Identity.** The datasheet's PHYIDR1 default is `0x2000` (OUI `080017h`) and PHYIDR2 is OUI bits 19 to 24
  in bits 15 to 10, model 0 in bits 9 to 4 and a revision field in bits 3 to 0 whose default is 1
  (established, DP83840A datasheet, sections 4.4 and 4.5). That is `0x5C01`, matching the model and revision
  OpenBSD prints. The silicon revision register (16h) defaults to `0001h` (section 4.12).
- **Register map** (established, DP83840A datasheet section 4.0, printed p. 42): `00h` BMCR, `01h` BMSR,
  `02h` and `03h` PHYIDR1 and PHYIDR2, `04h` ANAR, `05h` ANLPAR, `06h` ANER, `07h` to `0Fh` reserved,
  `12h` DCR, `13h` FCSCR, `14h` reserved (the datasheet says not to read or write it), `15h` RECR, `16h` SRR,
  `17h` PCR, `18h` LBREMR, `19h` PAR, `1Bh` 10BTSR, `1Ch` 10BTCR; `10h`, `11h`, `1Ah` and `1Dh` to `1Fh`
  are reserved. The DP83843 moves these: its `17h` is the loopback and bypass register and `18h` the 10BASE-T
  status and control register, where the DP83840A has the PCS configuration at `17h` and the loopback, bypass
  and receiver-error mask at `18h`. A driver that sets bits in `17h` or `18h` therefore means different things on
  the two boards. The DP83843 also has PHYSTS, MIPSCR and MIPGSR at `10h` to `12h`, where the DP83840A reserves `10h` and `11h` and has DCR at `12h`, and a PCS register at `16h` and a PHY control register at `19h`, where the DP83840A has SRR and PAR.
- **Reset.** The hardware reset needs a positive pulse, the internal reset takes 500 microseconds (T1,
  section 8.9), and the first serial transaction must wait at least 500 microseconds after reset (T3).
  A software reset by BMCR bit 15 returns every register to its default, re-latches the strap pins and reads
  one until done; the datasheet says to start it no sooner than 500 microseconds after power-up or the end of
  hardware reset and to wait another 500 microseconds before the next serial access (established, sections
  3.10.3, 4.2 and 8.9).
- **Strap pins.** The scrambler bypass, 4B5B bypass and several other pins latch into LBREMR bits 12 to 14,
  PCR and PAR at reset (established, DP83840A datasheet pin descriptions), so those reset values depend on the
  Origin 200 board's straps, which this repository does not hold. LBREMR bit 10 is reserved but also pin-latched (pin 49), and
  PAR bit 11 latches pin 47 (sections 4.14 and 4.15, printed pp. 52 to 54).
- **Reset values of the other registers** (established, DP83840A datasheet sections 4.2 to 4.6 and 4.17, printed pp. 43 to 47 and 56). BMCR
  bits 13 (speed), 12 (autonegotiation enable) and 8 (duplex) default to one and the rest to zero, except isolate, which is one only
  when the PHY address latches `00000`; the AN0 and AN1 pins also act on bits 12 and 13. With the nominal pins that is `0x3100`.
  BMSR resets to `0x7849`: the four 10 and 100 Mb/s abilities (bits 14 to 11), preamble suppression (bit 6), autonegotiation ability (bit 3) and extended
  capability (bit 0) are permanently one, link and completion are zero. ANAR resets to `0x01e1` (100BASE-TX full and half duplex, 10BASE-T full and half duplex, selector 00001),
  ANER resets to `0x0000` (section 4.8, printed p. 49), PHYIDR1 `0x2000` and PHYIDR2 `0x5C01`. 10BTCR (`1Ch`) resets to `0x80b9`, taking its undefined (X) bits as zero. The sums are inferred arithmetic on the established per-bit defaults.
- **PAR (`19h`)** (section 4.15, printed pp. 54 to 55; established). Bits 4 to 0 are the PHY address latched from the PHYAD pins and are read-write; bit 11 (DIS_CRS_JAB) latches pin 47;
  bit 8 (FEFI_EN) is read-write; bit 10 (autonegotiation status), bit 7 (duplex), bit 6 (speed, one for 10 Mb/s) and bit 5 (carrier integrity status) are read only. Bits 15 to 12 and 9 are reserved.
  So the register reports operating speed and duplex only through bits 7 and 6, and those are valid only with link or a completed negotiation.
- **Counters and status registers** (established, DP83840A datasheet sections 4.9 to 4.12, 4.16 and 4.17,
  printed pp. 49 to 57). DCR (`12h`) counts disconnects, rolls over and clears on read. FCSCR (`13h`) counts
  false carriers, freezes at `FFFFh` and clears on read. RECR (`15h`) counts receive errors, rolls over and
  clears on read. SRR (`16h`) is read only and resets to `0x0001`. 10BTSR (`1Bh`) holds only bit 9,
  10 Mb/s serial mode, latched from pin 98. PAR bit 6 is one at 10 Mb/s and IRIX reads it when the partner
  cannot negotiate.
- **Static defaults of registers `17h` and `18h`.** Established for each bit (DP83840A datasheet sections 4.13 and 4.14, printed pp. 50 to 53). In the PCS configuration register `17h` the non-strap bits that reset to one are NRZI_EN (bit 15) and F_LINK_100 (bit 6); every other writable bit resets to zero, except REPEATER (bit 12) and CIM_DIS (bit 5), which are latched from pin 47, and the reserved bits 10:8, 3 and 0, whose default is listed as "X". In the loopback, bypass and receiver-error mask register `18h` the non-strap bits that reset to one are BAD_SSD_EN (bit 15) and LBK_XMT_DS (bit 5); BP_4B5B, BP_SCR and BP_ALIGN (bits 14:12) are latched from pins 100, 1 and 99, and LB[1:0] (bits 9:8) show a default of `<00>`. Bit 11 (10BT_LPBK, 10BASE-T ENDEC loopback) defaults to zero and is read-write (section 4.14, printed p. 52, PDF p. 53). With every pin-latched bit taken as zero and the reserved bits as zero, the registers read `0x8040` and `0x8020`. Inferred: that is the arithmetic of the table's defaults, not an observed readback.
- **The pin-latched bits do not reach `0x8040` for either repeater setting.** Inferred from the same tables: bit 12 is one in repeater mode and bit 5 (CIM_DIS) is one in node/switch operation, both from the REPEATER pin, so a repeater strap gives `0x9040` and a node strap `0x8060`. `0x8040` is neither. The real value on the Origin 200 board depends on pin 47 and on the three bypass pins, whose levels this repository does not hold (see "Strap pins" above). The Origin 200 PROM test (below)
  does not compare `17h` bit 5 but does compare bit 12 and `18h` bits 14 to 11, 9 and 8, so a board that passes
  it silently is in node mode with the bypasses off and reads `0x8060` rather than `0x8040` (inferred from the
  PROM's masks). Would be settled by an Origin 200 capture of registers `17h` and `18h` after reset, or the board schematic.

## Interrupts

- **DP83843:** registers `11h` (MIPSCR, INTEN bit 1 and the test-interrupt bit 0) and `12h` (MIPGSR, MINT bit
  15) implement the MII interrupt. Sources are link change, jabber, remote fault, autonegotiation complete and
  any counter reaching half full. MINT clears on read, and a read clears PHYSTS bit 8 as well (established,
  DP83843 revision B datasheet, Tables 14 to 16, PDF pp. 55 to 56, and the paragraph above Table 15).
- **DP83840A:** the register map in section 4.0 has no interrupt control or status register. The part signals
  through its status bits and LEDs only (inferred from the map).
- **Board use.** No SGI software read here enables the PHY interrupt: the 6.5.30 `if_ef.o` writes only
  BMCR and, through the errata table, register 23 or 18, and the IP27 and IP35 PROM drivers and diagnostics
  write no `11h` (established). Unknown whether the interrupt pin is wired on either board; would be settled by
  the board schematic. Nothing shipped depends on it.

## DMA and descriptor formats

Not applicable: the part has no bus-master or descriptor interface. Its data path is the MII, and it is
configured only through the serial management port.

## Byte order

Not applicable: management accesses are 16-bit words shifted serially, and the part has no memory-mapped
view. The IOC3's byte rules for its MII data register are on the [IOC3 page](../ioc3/README.md).

## Error behaviour

- The DP83843 counts false carrier events (FCSCR, `14h`) and receive errors (RECR, `15h`) in 16-bit counters
  that roll over at `FFFFh`, clear on read and are readable and writable, and counts isolate events (each carrier integrity transition to link unstable) in DCR
  (`13h`) (established, DP83843 revision B datasheet, Tables 17 to 19, PDF p. 57). The counters are
  the clause 30 attributes the datasheet names.
- PHYSTS (`10h`, Table 14, PDF pp. 55 to 56; established) also reports link (bit 0), speed (bit 1, one for 10 Mb/s) and duplex (bit 2, one for full), valid only with a valid link
  and, with autonegotiation enabled, a completed negotiation; loopback status (bit 3, one while BMCR loopback is on); reset in progress (bit 4); autonegotiation complete (bit 5);
  autonegotiation enabled (bit 9, strap, read only); and device ready (bit 11, one when the part is ready to transmit). The datasheet gives no timing for bit 11:
  **unknown**, settled by reading PHYSTS across reset and link-up on a physical part.
- PHYSTS carries latched receive-error, false-carrier, carrier-integrity and page-received flags that clear
  on the read of the matching counter register or ANER, and a remote-fault bit that clears on a BMSR read or
  reset (established, Table 14, PDF pp. 55 to 56).
- The DP83840A has DCR, FCSCR and RECR at `12h`, `13h` and `15h` (established, DP83840A datasheet section
  4.0).

## Algorithms

Autonegotiation resolves the common abilities in the fixed order 100BASE-TX full duplex, 100BASE-TX half
duplex, 10BASE-T full duplex, 10BASE-T half duplex (established, DP83843 revision B datasheet, printed p. 29, PDF p. 30, Auto-Negotiation Priority Resolution). Nothing else on the part is a computation the host depends on.

## Revision differences

- The two parts differ in model number (0 and 1) and in the register map above. The DP83843BVJE's own
  reset readback differs from its table for ANNPTR (see Reset values).
- DP83840A revision 1 is the only revision seen on Origin 200 (31 captures, established). The silicon revision
  register defaults to 1 on the datasheet's part.
- DP83843 revision 0 is the only revision seen on Origin 300 (one capture, established). Revisions beyond it are
  unknown.

## Errata and driver workarounds

DP83843BVJE User Information (revision B datasheet section 7, printed pp. 42 to 44; established, vendor
published):
- 7.1: the link LED does not light in forced 100 Mb/s good-link mode unless the descrambler is in sync or
  bypassed. Data still transmits.
- 7.2: forcing 10 Mb/s while the partner sends 100BASE-TX idles can read as a valid link (BMSR bit 2). The
  workaround is to autonegotiate and advertise only 10BASE-T.
- 7.3: repeater use with a coaxial interface, and 10 Mb/s serial or nibble repeaters, are not supported.
- 7.6: the next-page toggle bit initialises to zero. Do not set ANAR bit 11 when a next-page exchange will
  follow, or negotiation never completes.
- 7.7: the burst spacing from the base page to the first next page can reach 28 ms against the 22.3 ms limit
  in IEEE 802.3 clause 28. The datasheet says it causes no functional problem.
- 7.8: after both ends exchange 100 Mb/s abilities, a partner that then sends no idles leaves the part sending
  100 Mb/s idles. The recovery is to force 10 Mb/s or restart negotiation with reduced abilities.
- 7.10: a particular invalid receive pattern can leave the receiver stuck until link is broken. No workaround.
- 7.4 and 7.5 are board design items (BGREF and TWREF resistor values and magnetics).
No SGI software applies any of these, and none writes ANAR at all (established for the 6.5.30 `if_ef.o` and
the IP35 PROM driver and diagnostics), so 7.6 cannot be triggered by them.

## Board wiring

- The PHY sits behind the IOC3's MII management port and is reached by MII address: 31 on the Origin 200
  base I/O board and 1 on the Origin 300 IO-8 board (established, boot captures above). The Origin 300 PROM's
  MII helpers use the single fixed address 1 (established, from the PROM readings summarised on the
  [IOC3 page](../ioc3/README.md)).
- **PHY reset.** On IOC3 boards, IOC3 GPIO pin 5 is gated with the system reset, inverted and wired to the
  PHY's reset input: driving 0 holds the PHY in reset and 1 releases it. The Origin 200 system board is the
  exception, resetting its PHY from the Hub's `MD_LED0` output, also low to reset (established, IRIX source,
  the `ef` driver and `diag_enet_phy_reset`). The DP83843 RESET pin is active high and needs at least 1
  microsecond (section 5.2, PDF p. 38); the drivers hold it about 10. The IP35 driver and PROM use the same pin
  5 sequence, so the IO-8 is taken to be wired this way (inferred); the IO-8 schematic would settle it.
- Which board nets the DP83843 straps (PHY address, bypass, repeater) are tied to is not held here; would be
  settled by the IO-8 schematic.
- The Fuel base I/O firmware's PHY register expectations are on the IOC3 page.

## Software expectations

IRIX scans all 32 addresses with `ef_phyprobe` and applies its errata table by identity: register 23 bit 5
for the DP83840 (model 0) and register 18 bit 5 for an ICS1890, and nothing for the DP83843 (established,
IRIX source; 6.5.30 kernel `ef_phyerrata` at `0xc00000000153fdc0`). It never resets the PHY in `ef_phyinit`
beyond the GPIO pulse at attach. To find speed and duplex it uses BMCR in forced mode, else ANAR and ANLPAR when ANER
bit 0 is set. Otherwise (partner without negotiation) a DP83840 is read from PAR bit 6 and reported half
duplex, and from 6.5.30 a DP83843 from PHYSTS bits 1 and 2 (`ef_phymode` `0x11cc`). It polls BMSR for remote
fault, jabber and link. OpenBSD's `nsphy` and `nsphyter`
drivers attach by the same model numbers. The `nsphy` driver (DP83840A) also read-modifies-writes register `17h` on every media change, setting the
carrier integrity monitor disable bit among others (`sys/dev/mii/nsphy.c`, `MII_MEDIACHG`, openbsd-sgi
`2df91d80c104`). The `nsphyter` driver (DP83843) reads PHYSTS (`10h`) for speed and duplex once negotiation
completes and never writes `17h` (`sys/dev/mii/nsphyter.c`, same revision). Both are established as driver
behaviour; neither is a hardware spec for the registers beyond them.

## Firmware diagnostics on the Origin 300 and Fuel base I/O

What the base I/O PROM expects of the PHY. Every item is established: the PROM's own tables and code, not a measurement of a part.

- **Address.** The IP35 base I/O PROM 6.210 MII helpers never vary the address field. The read helper (`0xc0000000130679e4`) ORs the fixed word `0x420` into the IOC3 MII management register and the write helper (`0xc0000000130676f0`) ORs `0x20`; these decode as read or write, PHY address 1, register 0. Address 1 is the only address the firmware asks for, which agrees with the observed `phy 1` above. OpenBSD and IRIX instead scan all 32 addresses and take the first that answers, so neither forces 31 or 1.
- **Identity checks.** `diag_enet_phy_reg` warns, without failing, when PHYIDR1, PHYIDR2 or register 22 differ
  from what it knows. IP35 PROM 6.210 wants `0x2000`, `0x5c10` and `0x0020`: register 22 is PCSR on this part
  and `0x0020` is its node-strap reset value (`0xc0000000130bfc80`). IP27 PROM 6.156 wants `0x2000`, `0x5c00` or
  `0x5c01`, and 0 or 1 in the silicon revision register (near `0xc000000011c59e60`).
- **IP35 reset-value compare** (`0xc0000000130bfc80`, warnings only). Value under mask, registers not listed are
  not compared:

  | Register | Expected | Mask |
  |---|---|---|
  | BMCR | `0x0000` | `0x8aff` |
  | BMSR | `0x7849` | `0xffc9` |
  | PHYIDR1, PHYIDR2 | `0x2000`, `0x5c10` | `0xffff`, `0xfffe` |
  | ANAR, ANLPAR, ANER, ANNPTR | `0x0001`, `0x0000`, `0x0004`, `0x0000` | `0xde1f`, `0x1c00`, `0xffe4`, `0x4000` |
  | PHYSTS, MIPSCR, MIPGSR | `0x0000` | `0x1010`, `0xffff`, `0x7fff` |
  | PCSR | `0x0000` | `0xbfcf` |
  | LBR | `0x0000` | `0xffff` |
  | 10BTSCR | `0x0000` | `0xc77f` |

  So a board that passes silently has LBR's bypass straps off. The strap-set BMCR bits, the ANAR abilities and
  PHYCTRL are not compared. It then sets BMCR bit 7, reads it back under `0xff80`, restores BMCR and resets.
- **IP27 (Origin 200) reset-value compare** (IRIX source, masks checked against PROM 6.156). BMCR `0x3100`
  under `0xff80`; BMSR `0x7809` under `0xf83f`, so preamble suppression (bit 6) is not compared; `0x2000`,
  `0x5c00` under `0xfffe`; ANAR `0x01e1` and ANLPAR 0 under `0xe3ff`; ANER 0 under `0x001f`; `15h` 0; `16h`
  0 under `0xfffe`; `17h` `0x8040` under `0xb8d6`; `18h` 0 under `0x7b1e`; `19h` `0x005f` under `0x001f`
  (address 31); `1Bh` 0 under `0x0200`; `1Ch` `0x0039` under `0x003d`. It then writes BMCR, `17h` bit 5 and
  `18h` `0x0b00`, each read back. It reads BMSR, ANLPAR and ANER before any write.
- **Reset sequence.** The PROM drives pin 5 low, waits, releases it, waits 500 microseconds, writes BMCR
  `0x8000` and polls bit 15 once a millisecond up to 1000 times, so either datasheet reset time passes
  (established, `diag_enet_phy_reset` `0xc000000013067418` and IRIX source).
- **Loopback test.** The `enet_tw_loop` diagnostic writes BMCR `0x2100` (autonegotiation off, 100 Mb/s, full duplex, no BMCR loopback bit) and then ORs `0x20` into register `0x17`. On the DP83843 that is `LBR_TW_LBEN` (Twister loopback enable, bit 5; OpenBSD `nsphyterreg.h` names register `0x17` `MII_NSPHYTER_LBR`, "loopback and bypass"), so the test's frames loop back inside the PHY. On the DP83840A, register `0x17` is the PCS configuration register and bit 5 is the carrier integrity monitor disable, which OpenBSD's `nsphy` sets on every media change, so the same write selects no loopback there. Register `0x18` is the DP83840A's loopback-select storage and the DP83843's 10BTSCR, plain storage with no loopback function. Neither OpenBSD driver ever writes LBR; only this diagnostic does, so the DP83843 loopback selection has no OS-driver corroboration.
- **Autonegotiation restart readback.** The Fuel `io8bt` diagnostic writes BMCR `0x7300` (loopback, 100 Mb/s, autonegotiation enable, restart, full duplex), delays 5 ms and compares the whole readback with `0x7300`. It therefore expects restart bit 9 still set 5 ms after the write with loopback selected. The part's datasheet does not say whether bit 9 holds that long (see Autonegotiation restart); the board revision of the part the diagnostic was captured against is not recorded.

## Bring-up sequence

SGI's order is the GPIO pulse (pin 5 low, about 10 microseconds, high, 500 microseconds), then for the PROM a
software reset. In general: software reset by BMCR bit 15, a wait of at least 500 microseconds, then autonegotiation by BMCR bits 12 and 9,
reading BMSR bit 5 and bit 2 for completion and link (established, datasheets for both parts; DP83840A
section 3.10.3 and DP83843 section 5.3, printed p. 37). On the parts the link comes up when a partner answers; with no cable it stays
down, and reading BMSR starts nothing (the datasheet gives a status read only the latched-low link clear, and the
remote-fault clear, BMSR bit 4, Table 7). The Origin 200 power-on diagnostic reads the status registers before it writes
BMCR and expects the no-link state (established, from the Origin 200 power-on diagnostic).

The QEMU model has no cable, so it invents link in two ways the parts do not have: a BMSR read with
autonegotiation enabled starts a 2 second timer after which link reads up, and a BMCR write that neither isolates nor
restarts negotiation brings link up at once. Both are approximations that keep the diagnostic's no-link read and still
let a Linux driver see a link; they are not part behaviour. On the DP83843 a restart request instead runs the timed
break-link and negotiation sequence in Autonegotiation restart.

## Timing and ordering

The DP83843's software reset takes about 5 microseconds, and section 5.3 (printed p. 37, PDF p. 38) asks
drivers to wait 500 microseconds before the next serial access. Its BMCR table (Table 6, printed p. 46, PDF p. 47)
says the reset bit reads one for about 1.2 ms and that reset finishes once negotiation has begun or forced mode
is entered. **Unknown:** which of the two governs the bit 15 readback. Route: read BMCR bit 15 on a physical
DP83843 at 0, 500 microseconds and 1.2 ms after a reset write.

SGI's PROM polls bit 15 for up to a second, so both figures pass it. A DP83843 hardware reset needs a pulse of
at least 1 microsecond, then 500 microseconds of internal reset before the first register access, and latches
the straps within 800 nanoseconds of release (established, section 9, parameters T8.23.1 to T8.23.5, PDF p. 83).
The other timings are the 1.5 second break-link interval and the 2 to 3 second negotiation estimate in
Autonegotiation restart; the datasheets state no total from reset to a usable link.

## Not on this page

- Bit-level DP83840A register definitions beyond those above; the datasheet holds them.
- The IOC3 side of the IO-8 boot firmware's accesses, which the IOC3 page holds.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [DP83840A on the Origin 200](#dp83840a-on-the-origin-200) and [registers.md](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: the part has no bus-master or descriptor interface |
| byte order | Not applicable: management accesses are 16-bit words shifted serially with no memory view |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a network transceiver carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at f21ff069bb7b on 2026-12-28: 13 gaps fixed, 12 hardware-only, 20 model approximations listed below.

Read against QEMU `sgi-origami` a92743acb4c0 (`hw/net/dp83840.c` and its manual page). The model's reset values
pass both PROMs' transceiver compares (inferred from the values and masks).

Hardware-only gaps:

- When BMCR bit 9 clears, and whether the 2 to 3 s estimate includes break-link.
- What disabling negotiation, BMCR loopback or power down does to a pending restart.
- How soon a forced link is valid.
- What LBR bits 5 and 4 read after BMCR loopback is cleared, and whether bit 6 stores a write.
- What reserved addresses such as `08h` read.
- PCSR bit 14 with both negotiation enabled and FX_EN set.
- The software reset readback time and PHYSTS device-ready timing.
- Whether clearing INTEN drops a pending interrupt, and whether either board wires the interrupt pin.
- Link status with a bypass, serial, AUI, repeater or fibre setting.
- Whether a PHYCTRL address write moves the part's MII address.
- The boards' strap levels, so the DP83843 strap-set resets and the DP83840A's `17h`, `18h` and AN pins.
- Whether the IO-8 wires IOC3 pin 5 to PHY reset as other IOC3 boards do.

Model approximations:

- Strap-dependent resets use one profile: copper, node, nibble mode, all modes advertised (DP83843 BMCR `0x3100`,
  ANAR `0x01e1`, LBR, 10BTSCR, PHYCTRL, PHYSTS `0x0200`).
- DP83840A `17h` and `18h` are plain storage, reset `0x8040` and `0x8020` with no pin-latched bit set.
- DP83840A DCR, FCSCR, RECR, SRR and 10BTSR read zero: no counters, and SRR reads 0 where the datasheet says 1.
- DP83840A `19h` reads only the address, so speed (bit 6) always reads 100 Mb/s.
- Reserved addresses read zero and drop writes.
- Link comes up 2 s after the first BMSR read, or at once on a non-isolating BMCR write.
- A DP83843 restart takes 3.5 s with bit 9 set for the first 1.5 s. The IP35 PROM's external-cable test polls
  for about 2 s, so it would time out (inferred; a manufacturing mode).
- Enabling negotiation without restart completes at once, where the datasheet gives 2 to 3 s.
- Clearing negotiation enable during a restart forces the link up at once.
- The result is held until reset, restart or disable; an ANAR write applies at the next negotiation.
- The partner advertises `0x01e1` without the acknowledge bit, never faults and sends no next pages. There is
  no parallel detection.
- Reset completes at once, and the part reads `0xffff` while GPIO5 holds it.
- A PHYCTRL address write moves the answering MII address until reset.
- LBR bits 5 and 4 stay set after BMCR loopback is cleared; bit 6 drops writes.
- Bypass, serial, autoswitch, AUI, repeater and fibre settings take the link down.
- Interrupt sources are link change and negotiation complete only, though the datasheet adds jabber, remote
  fault and half-full counters.
- Clearing INTEN leaves a raised flag pending.
- DP83843 counters never increment; the PHYSTS error, carrier, remote-fault, jabber and page bits read zero.
- PHYSTS bit 11 is set with link up and not isolated.
- PCSR bit 14 reads zero while negotiation is enabled, even with FX_EN set.
