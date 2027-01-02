# XT-HD genlock daughtercard: what the software asks of it

Status: **read from the shipped binaries, not run, no board used.** Tags and labels are as in [attach.md](attach.md); tags L, CAL,
K35X, K27X, CK, DLA, DTV, DLS, DLV and DLU are listed in [the unit's sources](README.md#sources). Library and tool addresses are those of the product files.
What a model or a board must answer is what the software reads; what a real board returns beyond that is unknown.

## 1. What makes the library accept the card

The one-wire text must hold a second part with `Name:HDTV_GENLOCK` (L 0x53e3db8, flag stored at 0x53e3de0). The library looks
at no register to find the card. Established. The text the kernel returns is `Key:value;` fields, and the parser searches
forward only ([rules](start-up.md#the-one-wire-text)).

| Fact | Detail | Grade |
|---|---|---|
| Record | `Part:030-1382-NNN;Name:HDTV_GENLOCK;Serial:<6 characters>;Revision:<letter>;`. Per part the parser needs `Part`, then `Serial`, then `Revision`, and a `;` after the revision value when another part follows (L 0x53efb00) | established |
| Order against the main board | either order. The part whose number holds `1282` is the main board; if the first one does not, it is the card (L 0x53e4154) | established |
| Suffix | decimal from the tenth character of `Part`. Below 4 prints a downrev warning only (L 0x53e3ec4) | established |
| Revision letter | first character of `Revision`; used only by the row below | established |
| DAC offset and register 12 field | suffix below 2, 2 with a revision below `D`, 3 with a revision below `B`: offset 29, field 4. Suffix 2 from `D`, 3 from `B`, 4 and above: offset 0, field 2 (L 0x53e43a0) | established |
| Part `030-1382-001` anywhere in the text | the card is taken to have no EEPROM: all three calibration values are 1996 (L 0x53f0650) | established |

So `030-1382-004` or later gives no warning. `030-1382-003` rev A, the part in the owner's guide listing, works with one warning.

## 2. Start-up order

| Order | Where | What | Failure |
|---|---|---|---|
| 1 | L 0x53e34c0 | GIF image, then the reset ioctl (argument 3) | [FPGA loading](start-up.md#fpga-loading-library) |
| 2 | L 0x53e3574 | `hint_1`: select 0x40, 35428 bytes, DONE bit 14 and INIT bit 15 of `0x120000`, byte stored to `0x883804` after bit 7 of a read of `0x803804` is 1 (polled up to 10 times) | start-up refused |
| 3 | | the other five images and the reset ioctl (argument 4) | |
| 4 | L 0x53eb3a0 | video drain node set-up: HDOC word at block `0x2000` is stored as `0xc0000` with the card, `0xd800b` without | |
| 5 | L 0x53eb688 to 0x53eb6b4 | genlock initialisation, `xthdInitGenlock` (L 0x53f03a0), below | set-up returns `VLBadIoctl` (17) |

## 3. The indirect register file

The index is stored to `0x80380c`, then the data is stored to or read from `0x803804`; values are 8 bits (L 0x53ef840,
0x53ef8e0). Wider values use consecutive indexes, low byte first (L 0x53ef390, 0x53ef5f0). A **read** of `0x80380c` is a status
word. Established.

| Index | Width | Access seen | Meaning |
|---|---|---|---|
| 0 | 8 | write | bits 1:0 pixel clock; the library also sets bits 2, 3, 5 and 6 at various points. Meaning of bits 3, 5 and 6 unknown |
| 1-2, 3-4, 5-6, 7-8 | 10 | write (mask 0x3ff on reads) | 1-6 are set once at initialisation, 7-8 from the genlock table. Meaning unknown |
| 9-11 | 24 | write | two 12-bit DAC values |
| 12 | 8 | write: configuration; read (CAL only): status | read bit 2 reference present, bit 3 PLL locked |
| 13-14 | 13 | read | signed phase difference: bit 12 sign, bits 11:0 magnitude (CAL 0x10003318, 0x10003454) |
| 15, 16, 17, 18, 19 | 8 | write | 19 at initialisation (0x28), the others from the genlock table. Meaning unknown |
| 20-21 | 11 (mask 0x7ff on reads) | write | 0x0002 at initialisation. Meaning unknown |
| 128 | 8 | write, read | I2C controller data register |
| 129 | 8 | write, read | I2C controller control and status register |

Read handshakes, each polled up to three times:

| Read of | Sequence | Status bit that must read 1 |
|---|---|---|
| 128 or 129 (L 0x53ee800) | write index, read `0x803804` once and discard, read `0x80380c`, then read `0x803804` | bit 0 |
| 13 (L 0x53ef030) | write index 13, read `0x803804` and discard, read `0x80380c`, read `0x803804` (low byte), then read index 14 | bit 1 |

Grades: the sequences and bits are established. The names of the bits are not known.

## 4. Genlock initialisation, in order

`xthdInitGenlock` (L 0x53f03a0), with fixed values from L 0x5405370. Established.

| Step | Writes |
|---|---|
| 1 | index 1 = `0x0a`, 2 = `0x00` |
| 2 | index 3 = `0x01`, 4 = `0x00` |
| 3 | index 5 = `0x01`, 6 = `0x00` |
| 4 | index 19 = `0x28` |
| 5 | index 20 = `0x02`, 21 = `0x00` |
| 6 | I2C controller set-up (L 0x53ee5b0): index 0 = current value with bit 3 set; then 129 = `0x80`, 128 = `0x55`, 129 = `0xa0`, 128 = `0x14`, 129 = `0xc1` |
| 7 | read calibration value for 74.18 MHz (1080i at 59.94), then for 74.25 MHz (1080p24), then for 27 MHz (525) (L 0x53f05e0) |

Step 7, for each clock:

1. ioctl `0x6864760f` for the one-wire text. If it fails, initialisation fails.
2. If the text holds `030-1382-001`, the value is 1996 and the EEPROM is not touched.
3. Read 2 bytes from I2C device `0x50` at subaddress 8 (74.18 MHz), 10 (74.25 MHz) or 12 (other). Take a big-endian 16-bit word.
4. The word is valid when its top nibble equals the sum of the other three nibbles, modulo 16.
5. If valid, read 2 bytes at subaddress `word & 0xff`. If that word is valid, the value is `word & 0x0fff`.
6. A failed read or an invalid word gives 1996 and initialisation goes on.

**What fails initialisation:** a failed ioctl (a register write or the one-wire read). No value read from a register, the I2C
controller or the EEPROM fails it. Established from the code; not run. A card that answers nothing therefore prints I2C
timeout messages and uses 1996, and node set-up still succeeds.

## 5. I2C through the controller

The five control writes of step 6, the start (`0xc5`), stop (`0xc3`) and negative-acknowledge (`0x40`) values and the dummy
first read match the Philips PCF8584 datasheet (1997 Oct 21, initialisation and master flowcharts), so the controller is a
PCF8584 or a work-alike. Inferred. The 12 MHz clock value in the datasheet's example differs; `0x14` is this board's.

| Operation | Sequence | Source |
|---|---|---|
| set-up (L 0x53ee5b0) | the five writes of step 6; index 129 is not read during or after them | L |
| write (L 0x53eee10) | wait for bus free; 128 = address << 1; start; each byte (the subaddress first) to 128 after a transfer-done wait; stop | L |
| read (L 0x53eeb20) | a write of no bytes to set the subaddress; 128 = address << 1 \| 1; wait for bus free; start; one read of 128 discarded; then the bytes, with 129 = `0x40` before the last one | L |
| start (L 0x53ee720) | sleep 1 ms, then 129 = `0xc5`; no read of 129 | L |
| stop (L 0x53ee790) | transfer-done wait, then 129 = `0xc3` | L |

Every read of index 129 tests one bit. All go through the indirect read of section 3 (L 0x53ee800). Established.

| Wait | Read at | Test | Goes on when | Reads | On timeout |
|---|---|---|---|---|---|
| bus free before a write | L 0x53eee40, retry 0x53eeee8 | `status & 0x01` | 1 | 1, then up to 100 more, each after a 10 ms sleep and a 129 = `0xc3` | message, error returned |
| bus free before a read's start, after the address is in 128 | L 0x53eebb4, retry 0x53eec18 | `status & 0x01` | 1 | 1, then up to 100 more, 100 µs apart | message, error returned; no stop written |
| transfer done | L 0x53eea68, retry 0x53eeaa8 (routine 0x53eea40) | `status & 0x80` | 0 | 1, then up to 100 more, 100 µs apart | 129 = `0xc3`, error returned |

The transfer-done wait runs before each byte written to 128 after the start (L 0x53ee9d0), before every read of 128 (L
0x53ee910, and L 0x53eed9c for the last two bytes) and before the stop. No wait needs both bits, and bit 3 (the
acknowledge) is never tested.

The status byte of the indirect read itself (`0x80380c` bit 0) belongs to the bridge, not the controller. If it never reads 1
the read returns `0xff`, which passes a bus-free test and fails a transfer-done test.

A PCF8584 reads `0x81` when idle, which passes both bus-free waits. After a byte it clears bit 7, which passes the transfer-done
wait whatever bits 0 and 3 hold. So a controller that reports real PCF8584 status passes every wait. Inferred: from the code and
the datasheet; not run.

| 7-bit address | Device | Grade |
|---|---|---|
| `0x26` | clock synthesiser, ICS1523: the library writes registers 0 to 8 in one transfer, ending with `0x5a`, which the datasheet defines as the PLL reset written to register 8 | inferred (address, register shape and reset value match the datasheet; no read identifies it) |
| `0x50` | serial EEPROM | established (use); unknown (part) |

## 6. EEPROM contents

Written by the calibration tool (CAL, `initEeprom` 0x100039c4). Established.

| Subaddress | Content |
|---|---|
| 0 to 5 | the six characters of the card's one-wire serial number. Only the tool compares them (0x10006070) |
| 8, 10, 12 | checked words `0x4040`, `0x6060`, `0x8080`, pointing at `0x40`, `0x60`, `0x80` |
| `0x40`, `0x60`, `0x80` | calibration values for 74.18, 74.25 and 27 MHz, initially `0xf7cc` (1996) |

A checked word is `(v & 0x0fff) | (((n0 + n1 + n2) & 0xf) << 12)` for the three nibbles of `v`.

## 7. The genlock-sync path

`VL_SYNC` (control 22) is 0 (internal) or 2 (genlock) on the drain (L `xthdSetDrnVideoControl`; applied at 0x53ece50).
Control 58 is the sync source, `VL_SYNC_SOURCE`.

| Step | What | Address |
|---|---|---|
| internal | index 0 gets the pixel clock code, the DAC is programmed | L 0x53ed084 |
| genlock | HDOC bits by sync source; if the table entry for source and timing is not -1, `xthdConfigureGenlock`, whose failure prints `Genlock configuration error` and returns 17 | L 0x53ecef0 to 0x53ecf94 |
| pixel clock code | index 0 bits 1:0: 74.18 MHz is 0, 74.25 is 1, 36 is 3, 27 is 2 | L 0x53f07f0 |
| DAC | index 9 to 11 = `(c << 12) \| c`, plus the DAC offset of section 1, where `c` is the calibration value for the clock | L 0x53efff0 |

`xthdConfigureGenlock` (L 0x53efc90), in order: HDOC resync words `0x2060` and `0x2068`; the DAC; index 7-8, 12 (table value
ORed with the field of section 1 shifted up four), 15, 16, 17, 18 from the table; nine bytes to I2C `0x26` from the
synthesiser table (L 0x54052f0); index 0 with bit 2 set, a wait, then bit 2 clear and bit 6 set. Established.

The table (L 0x5405388, 36 bytes per entry, indexed by sync source times 29 plus timing) holds entries for source values 0, 1,
2, 3 and 10 only. For sources 0 and 1 (timings 10, 11, 14 to 16, 20, 22, 24, 25, 28) the values are: index 7-8 `0x3ff`, 12
`0`, 15 `0x20`, 16 `1`, 17 `0x0b`, 18 `0x0c`, synthesiser row 5 (`41 23 78 00 00 03 c2 fe 5a`). Established.

## 8. Lock and reference, as software learns of them

The library polls no lock or reference register. It reads index 13 only, and never index 12 (the four calls of its indirect
read routine are at L 0x53e5da8, 0x53efa78, 0x53f06d0 and 0x53f0768, and three of them read the I2C data register).
Established. Loss of reference reaches a program only as an event.

The output pipe's [status-ring flags](interrupts.md#status-ring-flags) become event codes, and the event thread turns each code
into a Video Library event (L 0x53e5160, 0x53e5950). Established.

Reason numbers (vl.h, matching Inferno's jump table): 2 stream busy, 3 preempted, 4 advance missed, 5 available, 6 sync lost,
7 started, 8 stopped, 9 sequence lost, 10 control changed, 11 transfer complete, 12 transfer failed. Established.

| Ring code | Video Library event | What the event thread also does |
|---|---|---|
| `0x1` | `VLStreamStarted` (7) | |
| `2` (posted by the driver's DMA routine, K27X near `.text` 0xe95c) | `VLStreamStopped` (8) | with the card and genlock: reads index 13 and warns about calibration when the magnitude exceeds 32 (L 0x53e5d64 to 0x53e5dd4) |
| `0x4` | `VLTransferFailed` (12) | |
| `0x8` | `VLTransferComplete` (11) | |
| `0x10` | `VLSequenceLost` (9) | |
| `0x20` | `VLTransferError` (23) | |
| `0x40` sync lost | `VLSyncLost` (6). With the card: not sent on internal sync; on another sync, sent only to a path with bit 4 of its word at +32 set | with the card and sync not internal: index 0 as above (L 0x53e5d24, 0x53e5e24) |
| `0x80` sync gained | none | with the card and genlock: index 0 = current value with bit 6 set (L 0x53e5cc0) |
| `0x100` field | `VLFrameVerticalRetrace` (15) | |

Without the card the flag is clear, so every output sync-lost reaches the program. Sync lost from the ring is forwarded on
genlock only when the path's event mask includes it. What a board needs to raise either flag is unknown.

Output sequence lost has one source on the output side. The driver's per-slot completion (K27X `.text` 0x169fc to 0x16a04)
posts `0x10` instead of transfer complete when the slot's word +172 is set. The post at K27X `.text` 0x18e54 is input-only.
Established. Inferred: +172 is set at K27X `.text` 0xfabc when no new client frame is queued and the driver re-attaches the
buffer it already holds (`.text` 0x118a4 to 0x118bc).

The calibration tool reads index 12: bit 2 reference present, bit 3 PLL locked (CAL 0x100030fc, 0x100031e4). Established.

The calibration tool writes index 9-11 as `0x7cc7cc` and then `(c << 12) | 0x7cc`, takes five readings of index 13, drops the
extremes, requires the rest within 6 of each other, and stores 1996 plus their mean plus the DAC offset (CAL 0x10003454).
Established as read.

### What a locked 1920x1080 at 59.94 fields reference looks like

| Item | Value | Grade |
|---|---|---|
| output status-ring entries | never pipe 0 bit 2 with bit 3 clear (sync lost), never bit 4 (transfer error) | established (what software takes as loss) |
| events during a transfer | no silence of 75 frame periods (about 2.5 s) on the path's event descriptor; field and buffer-complete events at their normal rate meet this | established (the timeout below) |
| index 12 (calibration tool only) | bits 2 and 3 set | established (use) |
| index 13-14 | magnitude 32 or less; 0 will do. It only controls a warning | established (use) |
| timing match | no register or event that compares the reference's format with the output format was found in L | inferred (from its absence) |

### Sync lost at output start

A genlocked output start posts `VLSyncLost` before its first DMA, until the board has reported sync gained. Established.

`xthdManageTransfer` (L 0x53e7f80), output-only branch (0x53e8618 to 0x53e865c), posts reason 6 when the output node is in
genlock (private word +28 is 2) and its locked flag (+60) is 0. Only ring code `0x80` on the output pipe sets the flag (L
0x53e5cf8), and only with the card present, the node in genlock and a matching output path. Sync lost clears it (L 0x53e5e68).
Unlike the ring's sync lost, this event is not filtered by the path's event mask or by internal sync (the filters are at L
0x53e5e34 to 0x53e5e4c and 0x53e5d50). Whether this start-time event is the one the Inferno path below handles is not traced.

When a real board reports sync gained: unknown. Inferred from software order: genlock is written when the sync controls are set
(`xthdConfigureGenlock`, called at L 0x53ecf44), with no DMA running, and the flag is tested at the next transfer start, which
does not wait for it. So the report would come on lock, after the genlock writes. A hardware status-ring capture or the board's
FPGA images would settle it.

### Discreet Inferno 6.2.5

The message "reference signal is not present or has wrong timing" comes from the program, not from the board's software
(DLA, error table entry 15 of the tape I/O process). The tape output process raises it when the output wait of
`DlVtrIOMPOutputProcess::process` (libDlVtrIO.so, 0xb48fe0c) returns code 8. The video layer returns 8 only when the
output thread below fails with status 4. Established as read.

The output thread, `DlVlMemoryToVideoBase::doActivateThread` (libDlVideoDeviceVl.so, 0xb5a2ce0), is in state 1 from start
until its first transfer-complete event, and in state 2 after that. Established as read.

The main path to code 8 is one Video Library `VLSyncLost` event handled in state 1 with path field [12] not equal to 2
(0xb5a3e98 to 0xb5a3f7c). The same event in state 2 gives "too many frames dropped" instead. Inferred from a static read.
The timeout path needs more than 75 (`DLVIDEO_TIME_OUT_COUNT`) consecutive empty `select()` waits of one frame time
(about 33 ms here) per expiry, with `DLVIDEO_VL_NUM_RESETS` at 2. It is unlikely at default settings, because the first expiry already fails with code 3. Inferred.

"sync lost" is logged without a debug check, through the app's notify callback or CoMsg. "timeout N of M" comes from
libDlVideoDeviceVl.so and prints only with library debug on. Established as read.

"too many frames dropped" (0xb490570) is one code-3 failure with no count or window when no controllable VTR is attached.
Code 3 on output comes from sequence lost, sync lost in state 2, transfer failed, stream stopped, or timeout expiry. It does
not compare queue depth or timestamps. Established for the codes; inferred from the paths read for the absence of a comparison.

So the message does not by itself show that a lock register or a timing comparison failed. The program's log can show which
path a run took, though a timeout leaves a line only with library debug on. The whole-program order is not traced beyond this.

## 9. Kernel driver

`xthd.o` does nothing for the card: no extra interrupt, no window of its own and no one-wire step beyond the shared read, and it
tests the text only for `Name:HDTV1`. The library reaches the card with the generic word ioctls `0x68647602` (write) and
`0x68647601` (read), whose offset must be below `0xc00000` and aligned (K27X `xthd_eval_ioctl`, `.text` 0x9c84). Established.

## Unknown

The parts behind indexes 1 to 21 and the DAC; the meaning of index 0 bits 3, 5 and 6 and of indexes 1-8 and 15-21; the write
fields of index 12; reset values; what a board returns; what raises sync gained and lost.
