# LH28F800SU: x16 flash command set, status and pins

Also called the Sharp 8 Mbit flash, the LH28F800SUT-70, the IP30 (Octane) boot flash or "flash PROM", the `sflash` part (IRIX's name for its driver and command constants), the FPROM and RPROM store, and the Intel-style 28F008SA-superset flash (command set compatible with the Sharp LH28F008SA).

Status: from the published Sharp datasheet, *LH28F800SU 8M Flash Memory*, SMT96107
(May 1996), printed pages 1 to 14, with the software side from the IRIX 6.5.7 source and PROM 4.17. The timing and power-up figures also use the AC, power-up and performance tables on printed pages 24, 28, 30 and 36, and the ordering code is from page 37. Page numbers are printed pages, which match the PDF pages. Every claim below
was re-read against the published PDF. The one tie to an SGI board is the Octane (IP30) PROM, which accepts only this part's identifier pair `0x00b0` and `0x66a8` and issues this command set
([IP30 flash](../../platforms/ip30/flash.md#what-the-prom-does-to-the-flash-prom-417-ip30prombin-program-addresses-read-in-full-unless-noted)); the pin wiring is unknown. The constants, command opcodes and status fields are in `devices/lh28f800su/registers.toml`, and the
generated reference is `devices/lh28f800su/registers.md`. The 512 KiB part that O2 boards carry is on the
[AT29C040A page](../at29c040a/README.md), and the AMD AM29LV800B named in the base board note is in [baseio.md](../baseio/README.md).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Array and blocks (established, pp. 2, 4 to 7)

- The array is 1 MiB, in sixteen independently lockable 64 KiB blocks of 32,768 words each.
- In x16 mode `BYTE` is high, `A0` is unused, and `A1` is the lowest word address input.

## Pins

- Both `CE0` and `CE1` must be low to select the chip. `OE` low enables output. A rising edge of `WE` latches an
  address and a command or data. (p. 4, established)
- `RP` low aborts current and pending work and enters deep power-down (p. 4). The Deep Power-Down row of the
  bus-operations table puts `DQ0` to `DQ15` in high-Z (p. 9).
- `WP` low protects each block whose nonvolatile lock bit is set. `WP` high permits program and erase in every block
  regardless of those bits (pp. 4 to 5, 9).
- `VPP` must be at its 5 V programming level for program, erase and lock operations (pp. 5, 9). The pin description
  gives the level as 5.0 V ±0.5 V (p. 5).
- `RY/BY` is open drain. In its default level mode it pulls low while the write state machine is busy, and it
  releases when the device is ready, erase is suspended, or the part is in deep power-down. It stays active
  whatever `CE` and `OE` do, unless a pin-disable command changes its configuration (pp. 4, 9). That command is not
  imported here.
- `DQ0` to `DQ7` carry commands and status. `DQ8` to `DQ15` carry high array and identifier data in x16 mode and
  are not used for status register reads (p. 4).

## Command set (p. 10)

| Write cycle | Next cycle or read | Result |
| --- | --- | --- |
| `0xff` | Read | Selects array output. |
| `0x90` | Read word address 0 or 1 | Selects identifier output. |
| `0x70` | Read | Selects compatible status output. |
| `0x50` | None | Clears CSR bits 3 to 5, GSR bit 5, and bits 5 and 2 of every BSR. |
| `0x40` or `0x10` | Write data at the destination word | Starts one word program. |
| `0x20` at any address | Write `0xd0` at an address in the target block | Starts the erase of that block. |
| `0xb0` | Write `0xd0` to resume | Suspends an erase, and resumes it. |

- A program, an erase and a suspend each select compatible status output by themselves (p. 10). (established)
- `0x50` clears only the listed error bits, so on an idle part a status read after it still shows ready (`0x80`). (inferred from the
  bit list.) The datasheet does not say whether `0x50` also changes the read mode (unknown; would be settled by reading an array
  word right after `0x50` on a part). The PROM and the update tool follow every operation with `0xffff`.
- An array read follows the current read mode, even at an address read before.
- A data cycle after a setup cycle is data, even when its low byte matches another opcode. (inferred from the
  table's next-cycle column)
- The setup address of `0x20` is not used. The confirm address of `0xd0` names the block that is erased (p. 10).
  (established)
- Commands are taken from `DQ0` to `DQ7` (p. 4); where the command table says `X` the address is ignored (p. 10).
- IRIX 6.5.7 and the IP30 PROM issue `0xff`, `0x90`, `0x70`, `0x71`, `0x50`, `0x40`, `0x20` and `0xd0`, and no other
  opcode (established: the IRIX flash header, kernel driver, PROM library and update tool). Nothing they ship depends on
  the commands in the next section.

## Enhanced commands (pp. 6, 11)

Opcodes and cycle forms are established from the command table on p. 11. Notes there defer the details to the Sharp
User's Manual, which is not held.

| First write | Further cycles | What it does |
| --- | --- | --- |
| `0x72` | none | Swaps the selected page buffer (0 or 1). |
| `0x75` | read at a page buffer address | Reads a page buffer. |
| `0x74` | write page buffer address and data | Loads one location of the page buffer. |
| `0xe0` | count low, then count high; data loads follow from the fourth cycle | Sequential load. The count is in words in x16 mode, minus one (`0x0000` is one word), in `DQ0` to `DQ7`; the high byte must be `0x00`. |
| `0x0c` | count low, then the array address with count high | Writes the page buffer to the array. The array address must match the buffer address. |
| `0xfb` | two data writes | Two-byte write, x8 mode only. |
| `0x77` | `0xd0` at a block address | Sets that block's lock bit. |
| `0x97` | `0xd0` | Status upload, below. |
| `0x99` | `0xd0` | Device information upload. |
| `0xa7` | `0xd0` | Erases every unlocked block. |
| `0x96` | `0x01`, `0x02`, `0x03` or `0x04` | Sets `RY/BY` to level mode, pulse on write, pulse on erase, or disabled. |
| `0xf0` | none | Sleep. `GSR.4` reports it and the `GSR.5`/`GSR.4` pair `01` covers sleep or pending sleep (p. 13). |
| `0x80` | none | Aborts. An aborted operation reads as failure in the GSR pair `11` and the BSR pair `11` (pp. 13 to 14). |

- `0xf0` is sleep on this part, not the reset command that AMD-style parts use. (established, p. 11)
- Lock-block, erase and program operations complete only with `VPP` at its programming level (p. 9, note 5). `GSR.7`
  reports completion of a block lock and of the status upload (p. 13, note 1). (established)
- The page buffers are two of 256 bytes, and a sequential load must not cross a 256-byte segment (p. 11). `GSR.2` to `GSR.0`
  report a free buffer, the selected buffer's ready state and which is selected (p. 13). (established)
- Operations can be queued while one runs, and a block can be programmed while another erases (p. 6). `GSR.3` and `BSR.3`
  report a full queue; `GSR.7` clears until all queued operations end. (established)
- Unknown: the queue depth, what a command does when the queue is full, the abort and sleep latencies, how to leave sleep
  other than by `RP`, the layout of the device information, and the sequence for erase-all with locked blocks. These would
  be settled by the Sharp LH28F800SU User's Manual.
- The datasheet lists no command that clears a lock bit, and does not say whether a block erase clears it. (unknown; would
  be settled by the User's Manual)

## Erase suspend (pp. 6, 9, 10, 12)

- `0xb0` suspends a running erase and `0xd0` resumes it. While suspended, `CSR.6` reads 1, `RY/BY` releases, and the array
  can be read (pp. 9, 12 and 20). `0xb0` selects status output (p. 10, note 2). (established)
- The bit to check for the end of the suspend request is `CSR.7` (or `RY/BY`), then `CSR.6` (p. 12, note 1). (established)
- Unknown: the suspend latency, what `0xb0` does on an idle part or during a program, and what `0xd0` does with nothing
  suspended. Would be settled by the User's Manual. No shipped software suspends.

## Array contents and programming

- A blank word reads `0xffff` after an erase. Software relies on it: the IP30 PROM treats a 64 KiB block as blank
  only when every word is all ones, and writes its environment header only into one (established for the PROM's test; the
  datasheet pages read do not state the erased value).
- Software programs over written words without erasing, only ever clearing bits: the PROM library writes `0x0000` over a
  header's magic word to invalidate it, and over an environment entry's valid word (`0xffff`), then verifies the result
  ([PROM environment](../../software/firmware/ip30/prom-environment.md#flash-pds-variables)). A part or model must
  accept that. (established, IRIX 6.5.7 PROM library)
- Unknown: what a program that would turn a 0 back into 1 does to the word and the status bits. No shipped software tries
  it. Would be settled by the User's Manual or a program of a written word on a part.

## Invalid sequences

- An erase setup followed by anything but `0xd0` is an improper sequence: `CSR.5` and `CSR.4` both set (p. 12, note 2).
  (established) The read mode afterwards is unknown; the IRIX routines always write the confirm.
- Unknown: what an opcode the datasheet does not list does, for example `0x60`, `0x98` or `0xe8` (the Intel 28F008SA
  family's later relatives use some of these, which is not evidence for this part). No shipped software issues one. Would
  be settled by the User's Manual.
- Unknown: what identifier reads return above word address 1, and what extended-status reads return at the reserved word
  offsets 0 and 3 or above offset 2 in a block (p. 8 marks them reserved). Software reads only the listed addresses.

## Identifier (established, p. 9)

- After `0x90`, the read at word address 0 returns `0x00b0`, and the read at word address 1 returns `0x66a8`, with
  every other address pin zero.
- In byte-wide mode (`BYTE` low, `A0` as the select address) the same two reads return `0xb0` for the manufacturer code and `0xa8` for the device code, with every other address
  pin low (p. 9). The x16 values `0x00b0` and `0x66a8` and the x8 values therefore differ in width as well as in the select pin (`A1` in x16 mode, `A0` in x8 mode); a model that
  returns one fixed word at every width is not this chip. (established)

## Extended status (pp. 8, 11 to 14)

- `0x71` selects extended-status reads. The read address that follows, not the write address of `0x71`, selects
  a GSR or a BSR (p. 11, note 1 on p. 12). (established)
- In x16 word addresses, block `n` for `n` from 0 to 15 has its BSR at `n × 0x8000 + 1` and its GSR at
  `n × 0x8000 + 2` (Figure 6, p. 8). Word offsets 0 and 3 in each block are reserved (p. 8). (established)
- The field layouts of the GSR and BSR are in `devices/lh28f800su/registers.toml`. The encodings are: GSR bits 5 and 4 `00`
  success or running, `01` sleep, `10` failure, `11` failure or abort. BSR bits 5 and 4 `00` success or running,
  `10` failure, `11` abort, and `01` invalid (pp. 13 to 14). (established)
- BSR bit 4 cannot assert until BSR bit 7 says ready. (inferred from the field descriptions)
- The error bits are read only after completion. (inferred from the order of the ready bit and the error bits
  on pp. 12 to 14)

## Status upload (pp. 11 to 13)

- `0x97` followed by `0xd0` uploads the status bits. Both write addresses are not used (p. 11). (established)
- At power-up every displayed BSR lock bit reads locked, even when the stored bit is clear. An upload makes each
  displayed bit reflect its stored bit (p. 12, note 2). (established)
- The stored lock bits already govern protection before an upload. (inferred)
- IRIX never uploads, so its block status reads show the lock bit as locked (`BSR.6` clear) whatever is stored.
  (inferred from p. 12 and the absence of `0x97`)
- A `0x97` cycle with no `0xd0` after it is a setup cycle, not an upload. (inferred from the two-cycle form of
  the command)
- Page 13 lists the upload among the operations checked through GSR bit 7, but gives no upload duration. The
  duration is unknown; would be settled by timing the status read after 0x97 0xd0 on a part, or a revision of the datasheet that states it.

## Status register (CSR, p. 12)

- Bit 7 is ready when set and busy when clear. Bit 6 is erase suspended, bit 5 is erase error, bit 4 is program
  error, and bit 3 is low `VPP` detected during an operation. Bits 2 to 0 are reserved. (established)
- Bits 5 and 4 both set after an erase attempt mean an improper command sequence. (established)
- The low-`VPP` bit is sampled during an operation: it records that low `VPP` was detected then, not the pin's level at the time of the read, so it is not a live voltmeter. (inferred from the data sheet's wording "detected during an operation")

## Typical times (p. 6)

- Word program is 8 µs typical. Block erase is 0.7 s typical. Page 6 gives these as typical figures. The performance table on
  p. 36 (5 V supply, 0 to 70 C) gives the same typicals and adds limits: block erase at most 10 s, a block word-write at most
  1.0 s, full chip erase 11.2 s typical, and the table excludes system-level overhead. (established)
- Endurance is 100,000 erase cycles per block (p. 1). (established)
- While busy, CSR bit 7 is clear and `RY/BY` is low. (established from the status and pin descriptions)

## Reset and power (pp. 2, 4 to 7, 12)

- `RP` low aborts current and pending operations, floats the outputs, and returns all status registers to ready
  with their flags clear. The device returns to its default configuration. (p. 4) (established)

- After `RP` is released, the device returns to array mode after a recovery interval (established). Page 4 gives 400 ns
  at 5.0 V ±0.25 V and p. 7 gives 400 ns at 5.0 V ±0.5 V. The read-only AC table on p. 24 settles it: `tPHQV` (`RP` high to
  output delay) is at most 400 ns at 5.0 V ±0.25 V, which is the 70 ns grade (4.75 to 5.25 V, p. 6), and at most 480 ns at
  5.0 V ±0.5 V (the 80 ns grade). The power-up table on p. 28 also gives 480 ns for 5 V ±10%. So p. 7's "400 ns at ±0.5 V" disagrees
  with the table, and the 400 ns figure belongs to the ±0.25 V range of the 70 ns grade, the `LH28F800SUT-70` held here. (table values established; the
  choice of p. 4 over p. 7 is inferred from the table)
- Array data and the stored lock bits are nonvolatile (pp. 2, 5 to 6). (established)
- Whether `RP` returns the displayed BSR lock bits to locked is not stated: p. 4 says only that the status registers return to
  ready with flags clear and the device to its default configuration. (unknown) Settled by the Sharp LH28F800SU User's Manual
  the datasheet cites (p. 12, note 9; not held), or a BSR read after an `RP` pulse on a part that had been uploaded.
- The final contents of a word or block interrupted by `RP` or by power loss are not defined (pp. 2, 5 to 6).
  (unknown; would be settled by reading the word or block back after an RP pulse on a part)
- Page 7 describes the `RP`-low state in shorter words: the `CSR`, `GSR` and `BSR` registers are "cleared". Page 4 says the status registers return to ready with all status flags
  cleared. The page-4 wording is the one that fixes what a status read shows after reset (ready bit set, every error flag clear). (established; the two passages do not conflict)

## Failure cases (pp. 5, 9, 12 to 14)

- Low `VPP`: the write state machine checks `VPP` only after the program or erase command sequence is entered, and then sets
  `CSR.3` (and `BSR.2`) and aborts the operation (p. 12, note 3; p. 14). The bit is not a live reading of the pin, and the
  datasheet does not guarantee it between the low and high `VPP` levels. (established)
- A block erase or program that fails sets `CSR.5` or `CSR.4`, `BSR.5` and `GSR.5` (pp. 12 to 14, bit definitions). The datasheet
  does not say whether a low-`VPP` abort also sets `CSR.5`, `CSR.4`, `BSR.5` or `GSR.5`, nor which bits a program or erase aimed at a
  locked block with `WP` low sets; `WP` is described only as protecting the block (pp. 4 to 5). The status tables on pp. 12 to 14
  and the bus tables on p. 9 give no further pattern. (unknown) Settled by the Sharp LH28F800SU User's Manual (not held) or a
  status read after each case on a part.
- No partial result is described for a failed or interrupted operation. (unknown; would be settled by reading back after a forced failure on a part, or a Sharp application note)
- `WP` high does not change the stored lock bit. (inferred from the description of `WP` high permitting writes
  and erases regardless of the lock bits)

## Reset values

- After `RP` low and after power-up the device is in read array mode and every status register is ready with its flags clear (p. 4,
  established). The displayed BSR lock bits come up locked until an upload (p. 12, note 2, established).
- The datasheet prints no hexadecimal reset values. The idle CSR byte `0x80` is arithmetic on the bit definitions on p. 12 (inferred).
- Unknown: the factory state of the stored block lock bits of a new part; would be settled by a read of a new part's BSR bits after
  the `0x97`, `0xd0` upload, or a later Sharp document. The device identity and the command tables carry no reset state.

## Bring-up sequence

- There is nothing to program for reads: the part powers up in array mode (p. 4), so the reset vector fetch works as with a ROM.
- Established (the IP30 kernel driver, the PROM and the user-level update tool): turn on the Bridge's flash write enable,
  write `0x9090` at the flash base and read two halfwords, accept the part only when they are `0x00b0` and `0x66a8`, write `0xffff` to
  return to array mode and turn the write enable off. If the pair is not at the base the driver tries the base plus `0x200000`. The
  platform detail is on [the IP30 flash page](../../platforms/ip30/flash.md).
- `VPP` must be at its programming level before a program or erase (p. 5); no held source says how the IP30 supplies it.

## Interrupts

- The part has no interrupt pin. Its open-drain `RY/BY` output reports busy and ready (p. 4) and can be OR-tied (p. 6).
- Established: the driver, the PROM and the update tool poll CSR bit 7 and never wait on an interrupt.
- Unknown: whether `RY/BY` is connected to anything on the IP30; would be settled by a board schematic.

## Byte order

- In x16 mode (`BYTE` high) a word is 16 bits on `DQ0` to `DQ15` and `A0` is unused (p. 5, established). The part has no byte order of its
  own; a byte-wide mode exists (`BYTE` low, `A0` picks the byte, p. 5) that this unit does not model.
- Commands travel on `DQ0` to `DQ7` (p. 4). IRIX software writes every command with its byte repeated in both halves (`0x9090`, `0xffff`),
  so it uses 16-bit accesses; that the board is wired x16 follows (inferred; no held source states the `BYTE` strap).
- Halfword accesses (established, PROM 4.17): the PROM accepts the identifier only when the CPU halfword at byte offset 0 is
  `0x00b0` and the one at offset 2 is `0x66a8`, the same numbers as the part's `DQ15` to `DQ0` in x16 mode, so a halfword access
  shows no byte swap between the part and the CPU, and byte offset 2 reaches word address 1 (`A1` high). Its status reads at offsets 2 and 4
  reach the block status and global status words. Whether that is wiring or a swap in the Bridge is not stated (inferred). The IP30 Bridge
  flash data path is 16 bits wide and accepts 16-bit writes only (Bridge specification rev 4.0, printed pp. 12 and 155).
- A read wider than 16 bits is broken into halfword reads by the Bridge, each of which sees the current read mode, so a
  32-bit status read returns the status twice. (inferred: the flash data path is 16 bits and Bridge reads may be any size)
- What `DQ8` to `DQ15` carry during a status read is unknown; the datasheet says only that they are not used (p. 4).
  IRIX masks the low byte or tests bit 7, and polls status with halfword loads, so no shipped software depends on it.
- Which physical byte lane carries which data pins for a sub-halfword read, and what the Bridge does for a doubleword read, is not stated in any
  held source (unknown); only halfword accesses are used by the PROM's stores and identifier reads. Settled by a legible copy of the Bridge read and write timing figures (printed p. 116, unreadable in the held scan)
  or a byte read on an Octane.

## Error behaviour

- The status fields (CSR bits 3 to 5, GSR bit 5, BSR bits 5 and 2) are above in [Status register](#status-register-csr-p-12) and [Failure cases](#failure-cases-pp-5-9-12-to-14).
  An erase attempt that ends in an improper command sequence sets CSR bits 5 and 4 together (p. 12, established). `0x50` clears them.
- Established: the PROM accepts a finished operation only when the status byte is exactly `0x80`, and otherwise clears the status
  register and fails the operation. The update tool does the same after its busy wait, which it abandons after 20 seconds, and
  verifies the written image against headers and checksums afterwards. Nothing in the read sources retries a failed operation.
- With the Bridge write enable off, a write to the flash window is refused by the Bridge and not completed (Bridge specification rev 4.0,
  printed p. 21, established); the response on the bus is unknown ([IP30 flash](../../platforms/ip30/flash.md#unknown)).

## Timing and ordering

- Typical and maximum program and erase times are in [Typical times](#typical-times-p-6). At 5 V the write cycle is at least 70 ns
  (5.0 V +/- 0.25 V) or 80 ns (+/- 0.5 V), `VPP` is set up 100 ns before `WE` goes high, and `WE` high to `RY/BY` low takes at most
  100 ns (p. 30). `RP` must stay low at least 100 ns, must stay low until `VCC` is at its rated level, and data is valid at most
  480 ns after `RP` rises (p. 28, 5 V +/- 10%). All established.
- After a program or erase starts, reads return status without a further `0x70` (p. 10, note 2), and the write
  recovery time before a read is 60 ns or 65 ns (`tWHGL`, p. 30). (established)
- The status mode stays selected across repeated reads until another command: every IRIX poll loop reads it repeatedly
  after one `0x70`. (established, IRIX 6.5.7 source)
- Ordering rules from the datasheet: a program or erase starts on its second cycle, reads follow the current read mode, and a suspend
  stops an erase until the resume (p. 10).
- Established: each operation is command, data or confirm at the target address, a poll of the status, then `0xffff`. The update
  tool erases the first main-PROM block first so an interrupted update leaves an invalid header, then programs the main PROM from
  high addresses to low so that the header, which is at the start, is written last.

## Revision differences

- One datasheet revision is held (Sharp SMT96107, issued May 1996) and one ordering code, `LH28F800SUT-70` (70 ns, 56-pin TSOP; p. 37).
  Its command set is a superset of the Sharp LH28F008SA's (p. 6). The identifier pair carries no revision field (p. 9).
- Unknown: other speed grades, die revisions or later Sharp revisions of the document and what they change; would be settled by another
  Sharp datasheet revision, none of which is held.

## Software expectations

- **Kernel driver (IP30, 6.5.7 source, own words).** At attach it checks the Bridge status bit that says PCI mode (GIO mode is skipped
  because a probe there hung the bus, per the author's note), switches the write enable on, probes as described under bring-up and
  turns the enable off again. It allows several readers or one writer, exposes the flash for mapping, switches the write enable on at map
  time only when opened for writing, and off at unmap. A software power-off is refused while the device is open for writing, since losing power during a write could ruin the
  part. Writes through the driver are refused; programming is done by the user-level tool through the mapping. Three counters in the real-time clock RAM count
  how often the recovery PROM, main PROM and settings block were erased.
- **User-level update tool.** Maps the whole 1 MiB. Layout in 64 KiB blocks: blocks 0 to 2 the recovery PROM (192 KiB), blocks 3 to 14 the
  main PROM (768 KiB), block 15 the settings block. It checks the identifier pair first, uses command `0x4040` then the data word for a
  program, `0x2020` then `0xd0d0` at the block address for an erase, polls CSR bit 7, requires `0x80`, and writes `0xffff` after
  every operation.
- **PROM.** The IP30 PROM probes and drives the part with the same set; its addresses are on [the IP30 flash page](../../platforms/ip30/flash.md#what-the-prom-does-to-the-flash-prom-417-ip30prombin-program-addresses-read-in-full-unless-noted). Its one status routine writes `0x7171` twice, each time before a read, so this is the extended-status read (`0x71`), not a mode change:
  after `0x7070` and a read of the compatible status byte at the block address, it reads byte offset 4 (word 2, the global status register)
  and byte offset 2 (word 1, the block status register), each masked to the low byte. The only caller found, a status wrapper at `0x9fc61834` that the flash-information print routine calls with a block number,
  keeps the three bytes in locals and checks only the routine's own return code, so the extended bytes are fetched and not used (PROM 4.17 main image,
  status branch at `0x9fc61110`; disassembly read, established).
- **Deadlines and lights.** The PROM library waits at most 4 s for an erase and 1 ms for each halfword program, and the
  update tool 20 s, so busy must end inside those (established, 6.5.7 source; the PROM 4.17 counter limits `0x02faf080` and
  `0x30d4` match at a 12.5 MHz HEART counter, inferred). Around each operation the library drives IOC3 GPIO 0 and 1, which
  are the board's two-colour status LED (pin 0 alone green, pin 1 alone amber): amber for the first half second of an
  erase, off during a program, then green on success or amber on failure (established, 6.5.7 source). They are not a flash power or protect control.
- **Blocking behaviour.** The library waits for bit 7 and then requires exactly `0x80`, so a model may finish a program or
  erase at once, but the status after success must read exactly `0x80`.
- All of these are software expectations of the 6.5.7 source and the PROM 4.17 image; they do not show what the part does beyond the datasheet.

## Errata and driver workarounds

- No Sharp errata sheet is held. Unknown: any erratum for the part; would be settled by a Sharp product change notice or errata sheet.
- Workarounds in software (established): the GIO-mode skip above; the alternate probe base for recovering a damaged flash;
  invalidate-the-header-first update order; the exact-`0x80` acceptance test; refusing power-off during a write.
- Whether any of these works around a chip fault rather than a board or Bridge issue is not stated (unknown; would be settled by a Sharp errata sheet or the board schematic).

## Board wiring

- **Bridge side (Bridge specification rev 4.0, printed pp. 12, 13, 21; established).** The flash shares the local SSRAM address,
  data and write-enable pins, has its own output enable and two chip selects, a 16-bit data path, and a strap that picks which chip select
  serves the window at `0xc00000`. Bridge control bit 31 is the write enable and resets to 0. The window extent, response to a refused write and
  board strap are on [the IP30 flash page](../../platforms/ip30/flash.md).
- **Fitted part (inferred).** The PROM and the kernel driver accept only this part's identifier pair, so the fitted chip is taken to be
  this part. No held photograph or schematic shows its marking.
- **IOC3 pins (established).** The two IOC3 GPIO pins the PROM drives around an erase or program are the status LED
  (above), so they gate nothing on the flash.
- Unknown: the wiring of `VPP`, `WP`, `RP`, `CE0`, `CE1`, `3/5` and `BYTE`; would be settled by an Octane board schematic or a board
  photograph with traces.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Command set](#command-set-p-10), [Enhanced commands](#enhanced-commands-pp-6-11) and [Extended status](#extended-status-pp-8-11-to-14) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: a memory part with no bus master; the Bridge's own DMA is not this device's |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): the part computes nothing visible to software; its program and erase algorithms run inside the write state machine (p. 6) and are not a sequence software performs beyond the commands above.

Checklist: complete

## Cold read

Last read at b1b408ecf150 on 2026-12-28, against this page, the register reference, the Sharp datasheet and QEMU `sgi-origami`
470ea4fa985a (`hw/block/pflash_cfi01.c`, `hw/pci-host/sgi-bridge.c`, `hw/mips/sgi/octane.c`): 9 gaps fixed (the enhanced
command contracts; erase suspend; erased value and program-over-data; invalid sequences; wide and upper-byte status reads;
status mode persistence; lock bits under IRIX; software deadlines; the IOC3 pins), 13 hardware-only, 11 model
approximations listed below.

Hardware-only gaps:

- Whether `0x50` changes the read mode.
- Status upload duration, and whether `RP` returns the displayed lock bits to locked.
- What a word or block holds after an interrupted program or erase, and after a forced failure.
- Which status bits a low-`VPP` abort or a program or erase of a locked block sets.
- Queue depth and full-queue behaviour; suspend, abort and sleep latencies; leaving sleep; device information layout;
  erase-all with locked blocks.
- How a lock bit is cleared.
- `0xb0` and `0xd0` out of place; a program that would set a cleared bit; unlisted opcodes; reads at reserved addresses;
  read mode after an improper erase sequence.
- `DQ8` to `DQ15` during a status read.
- Factory lock bits of a new part.
- Errata and other revisions.
- Byte lane order on sub-halfword reads through the Bridge.
- The wiring of `VPP`, `WP`, `RP`, `CE0`, `CE1`, `3/5`, `BYTE` and `RY/BY`.
- The fitted part and the alternate chip select.

Model approximations (generic `pflash_cfi01`, shaped by the Octane board file):

- `0x50` sets the status register to 0, not `0x80`, and returns to array mode, so a later `0x70` reads not-ready until the
  next program or erase. IRIX acts on the status only after starting an operation.
- Program and erase finish at once: no busy window and no `RY/BY`.
- `0x20` erases the block at the setup address on the first cycle, before `0xd0`; a wrong confirm sets no error bits.
  IRIX writes setup and confirm at the same address.
- A program stores the written value, so it can set a cleared bit.
- `0x71`, `0x77`, `0x97` and the other enhanced commands fall back to array mode, so GSR and BSR reads return array data.
  The PROM's status request reads and ignores those bytes.
- `0xb0` and a bare `0xd0` are not modelled.
- `0x60` is accepted as an Intel block lock, with no lock state and no `WP`.
- `0x98` answers a CFI query; the datasheet lists no such command.
- `0xf0` selects array mode, where this part sleeps.
- `0xe8` write-to-buffer is accepted; this part's buffer commands are `0x74`, `0xe0` and `0x0c`.
- A 32-bit status read returns the status byte in both halfwords.
