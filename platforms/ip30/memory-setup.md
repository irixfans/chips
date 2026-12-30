# Octane (IP30) PROM: how it sets up and sizes memory

Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. Register layouts are in [devices/heart/registers-extra.toml](../../devices/heart/registers-extra.toml) (`sdram_mode`, `mem_ref`, the `BANK_CFG` word); the chip page is [devices/heart](../../devices/heart/README.md).

## Which code was read

The 4.17 image (sha256 `ee4722ca...a49972`) carries two copies of this code: the recovery PROM (version 4.9) at `0xbfc00000` and the main PROM (4.17) from `0xbfc30000`. Addresses below are the recovery copy's; where a second is given it is the main copy's. The two differ only in how they form addresses and in one extra message the main copy prints ([revisions](#prom-revisions)). Routine names are those of the IRIX 6.5.7 PROM source, which agrees with the instructions read. **established**.

The recovery PROM runs this at reset, and the main PROM's own start-up runs it again from the beginning (call at `0xbfc307fc`). **established** for both calls. That a normal boot therefore sizes memory twice is **inferred**: the instruction that hands over to the main PROM was not traced.

## Write sequence

All HEART registers are at physical `0x0ff00000` plus the offset, uncached. IOC3 is at `0x1f600000`. Nothing else in the memory set-up writes a HEART memory, timing or arbitration register: there is no timing register write, and `MEM_ARB` is touched only by the later [error scrub](../../devices/heart/README.md#register-inventory). **established** for the routines listed.

| Step | Write | Value | Address | Grade |
|---|---|---|---|---|
| 1 | IOC3 `+0x50` (GPPR 4), `+0x34` (GPCR set), `+0x50` again, 32-bit | `1`, `0x10`, `1`: drive the DIMMs' DQM line high | `0xbfc0097c` to `0xbfc0098c` | established |
| 2 | HEART `SDRAM_MODE` `+0x08`, 64-bit, eight times, seven `nop`s after each | `(n << 16) \| 0x21`, n from 7 down to 0 | `0xbfc0099c`, `0xbfc30754` | established |
| 3 | IOC3 `+0x50`, 32-bit | `0`: release DQM | `0xbfc009c8` | established |
| 4 | HEART `MEM_REF` `+0x10`, 64-bit | `0x84000`: 8 lines per burst, period `0x4000` memory clocks | `0xbfc009d8`, `0xbfc30790` | established |
| 5 | HEART `MODE` `+0x00`, read-modify-write | clear bit 17 (cached PROM); set bit 21 (forced memory write), bit 11 (refresh enable) and bit 4 (error enable) | `0xbfc00a04`, `0xbfc307bc` | established |
| 6 | HEART `+0x20` and `+0x28`, 64-bit | `0`, `0`: all four banks off (`init_memconfig`) | `0xbfc00de8`, `0xbfc31178` | established |
| 7 | For each bank n from 0 to 3, the word at `+0x20 + 4n` | probe word, then the results of [sizing](#sizing-a-bank) | `0xbfc00df0` to `0xbfc00eb4` | established |
| 8 | The words again | valid bit, size and base for every good bank ([base assignment](#base-assignment)), probe base still in place | `0xbfc0171c` | established |
| 9 | Each valid word | the same value minus `0x40`: base moves down 2 GiB to its final place | `0xbfc00f50` to `0xbfc00f80` | established |
| 10 | RAM `0x20f00000` to `0x21000000` | zeros (PROM data and stack) | `0xbfc00fa4` | established |
| 11 | HEART `MODE` | clear bit 21 | `0xbfc00a64`, `0xbfc3081c` | established |

Every bank word write is a 32-bit store followed by a 64-bit load from `0x18000000` (HEART's widget block) as a write flush (`0xbfc017a8`). Bank n's word is at byte offset `4n`, so on the big-endian processor bank 0 is bits 63:32 of `+0x20`. A little-endian processor would see the halves of each doubleword swapped ([reset-byte-order](reset-byte-order.md)). **established** for the store; the little-endian view is **inferred**.

Later, in C code, the PROM zeroes the rest of RAM (`0x0` to `0x4000`, `0x20004000` to `0x20f00000`, `0x21000000` to the top; uncached accelerated stores at `0xbfc15ab0` to `0xbfc15af4`, main copy `0xbfc32a70` to `0xbfc32acc`), then `init_heart` writes `MEM_REF` with `0x84000` a second time (`0xbfc1331c`, main copy `0xbfc5b6b4`) and sets the rest of `MODE`, including global ECC and data checking. **established**.

## Detection

There is no serial presence detect. The sizing code reads only the memory under test, HEART's widget ID (for the revision) and Bridge interrupt status bit 5 (the password jumper, which turns on progress messages). No I2C, one-wire or other identification device is read. DIMM size and type come entirely from which address bits alias. **established** for the sizing routines. Whether the DIMMs carry an identification device that something else reads is **unknown**.

A bank is a pair of DIMMs; bank n is S(2n+1) and S(2n+2). The DIMM at doubleword offset 0 is the first and the one at offset 8 the second. **established** (the PROM's messages).

### Sizing a bank

Each bank is probed alone, with the probe word `0x81bf0040`: valid, density 6, size field `0x3f` (2 GiB), base field `0x40`, so it decodes at physical `0x20000000 + 2 GiB = 0xa0000000`. Call that address B. The other banks are zero or invalid. All accesses are uncached doublewords (`size_bank`, `0xbfc01350`, main copy `0xbfc316e0`). **established**.

1. **Presence.** Store `0x5555555555555555` at B and `0xaaaaaaaaaaaaaaaa` at B+8, then zeros at B+16 and B+24 to change the data lines, and read B and B+8 back. Both wrong: empty bank. One wrong: the PROM names the missing DIMM and treats the bank as empty. Either way it writes zeros to B..B+31 and writes the bank word 0.
2. **Geometry**, run once through B and once through B+8 (`get_DIMM_config`, `0xbfc01610`). Each test stores a pattern at one address, the complement at the other, and reads the first back.

| Test | Addresses | Result if the two stay distinct | Index bit |
|---|---|---|---|
| Second chip select | B + `0x100`, B, read B + `0x100` | two-rank DIMM | 8 |
| Row address bit 14 | B, B + `0x8000000` | present; the bit 12 test is skipped | 4 |
| Row address bit 12 (only if bit 14 aliased) | B, B + `0x2000000` | present | 2 |
| Column bit | B, B + `0x40000000`; B + `0x4000000` if HEART revision is 6 or more and row bit 14 aliased | present | 1 |

3. The sum of the index bits selects a word from a 16-entry table (`0xbfc1bf78`). If the two DIMMs give different words, the bank is reported mismatched and written 0.
4. Otherwise the PROM writes `word | 0x80000000` to the bank.

The names of the address lines are the PROM source's (**established**); how HEART maps the other physical address bits to SDRAM pins is **unknown**.

| Index | Word | Size field | Bank size | Density |
|---|---|---|---|---|
| 0 | `0x00000040` | `0x00` | 32 MiB | 0 |
| 1 | `0x00010040` | `0x01` | 64 MiB | 0 |
| 2 | `0x00430040` | `0x03` | 128 MiB | 1 |
| 3 | `0x00470040` | `0x07` | 256 MiB | 1 |
| 4 | `0x008f0040` | `0x0f` | 512 MiB | 2 |
| 5 | `0x009f0040` | `0x1f` | 1 GiB | 2 |
| 8 | `0x01010040` | `0x01` | 64 MiB | 4 |
| 9 | `0x01030040` | `0x03` | 128 MiB | 4 |
| 10 | `0x01470040` | `0x07` | 256 MiB | 5 |
| 11 | `0x014f0040` | `0x0f` | 512 MiB | 5 |
| 12 | `0x019f0040` | `0x1f` | 1 GiB | 6 |
| 13 | `0x01bf0040` | `0x3f` | 2 GiB | 6 |

Indices 6, 7, 14 and 15 cannot occur and hold `0x40`. The table is the same in every revision read. **established**. Density bit 22 marks 64 Mbit parts (the PROM uses it so), bit 24 a second chip select; reading bits 23:22 as 0 = 16 Mbit, 1 = 64 Mbit, 2 = 256 Mbit is **inferred**.

### HEART revision checks

The PROM reads the widget ID word at `0x18000004` and takes bits 31:28 as the revision (`0xbfc0150c`). PROM 3.10 and later only. **established**.

- **Below 6**, when density bit 22 is set: store 0 at B + `0x80` and all ones at B + `0x2000080`, read both. Equal means four-bank 64 Mbit parts, which this HEART does not support: the bank word is written 0 (the main copy also prints a message).
- **6 and above**, for every bank: store 0 at B and all ones half-way through the size found, read B. If B changed, halve the size: the new size field is the old one shifted right by one. The source explains that two address pins are tied while the bank is set to its largest configuration, so 64 Mbit parts read at twice their size.

### After sizing

- A walking-one data test of the doublewords at B and B+8 (`0xbfc16680`). A bank that fails is reported and written 0.
- A bank that passes is parked as `(word & 0x7fffffff) | 0x1ff`: invalid, base `0x1ff`. That keeps a 32 MiB bank distinguishable from an empty one, whose word is 0.

### Base assignment

`set_bank_addrs` (`0xbfc0171c`) goes through size fields from 64 units down (64, 32, ... 1 units of 32 MiB), and within one size through banks 0 to 3. Each non-zero word of that size gets the valid bit and the next base: the first at field `0x40`, each following one higher by the sizes already placed. So the largest bank is at the lowest address and banks are contiguous. It returns the total; an address-as-data test then covers the whole total from B (stores at B + 8, 16, 32 and doubling; `0xbfc165c0`), and only then is `0x40` subtracted from each base (step 9). **established**.

With no memory found the PROM turns messages on and probes once more, then prints an error and blinks the LED for ever. **established**.

One measured machine agrees: an Octane2 with 256 MiB reads bank word 0 as `0x81470000`, table index 10 with the valid bit and base 0 ([reads measured](../../devices/heart/README.md#reads-measured-on-an-octane2)). **established** for that machine.

### What a memory model has to do

These follow from the probes (**inferred**: no run). The bank words must decode, including the probe base `0x40` at 2 GiB above RAM base. An unfitted bank must not read back what was stored. A fitted bank must alias at the address bits its geometry lacks, and a one-rank bank must not keep B + `0x100` distinct. RAM that never aliases is sized as 2 GiB in each enabled bank (index 13).

## PROM revisions

All 21 images of the public PROM index (2.15 to 4.17) were compared, both copies, by the instructions of the sizing routines and of the mode and refresh set-up. The separate 6.5 Rev 4.9 image of May 22 2003 listed in [prom-images](../../software/firmware/prom-images.md) is not in that set and was not read. **established** for the comparison.

| Versions | Difference from 4.17 |
|---|---|
| 4.6 to 4.16 | None in logic. |
| 3.10 to 4.5 | None in logic; address constants are formed differently. |
| 2.20 to 3.9 | No HEART revision checks: the column bit is always B + `0x40000000`, there is no four-bank test and no halving. |
| 2.15, 2.17 | As 2.20, with fewer failure messages. No IOC3 DQM writes around the mode loop, and each mode write is followed by a wait of 400 processor count ticks instead of `nop`s (2.15: `0xbfc00938` to `0xbfc00948`). No `0x84000` is built anywhere in the image, so `MEM_REF` is left at its reset value (the last part **inferred**). |

The `MODE` change in step 5 and the size table are the same in all of them. **established**.

## Unknown

- Reset values of `SDRAM_MODE`, `MEM_REF` and the bank words. The IRIX HEART header gives `MEM_REF`'s power-on default as 2 lines, period `0x1000`.
- What a read of an unfitted bank or chip select returns. The PROM needs only that it differs from the data stored, and takes no bus error.
- HEART's mapping of physical address bits to chip selects, rows and columns, beyond the bits probed.
- Whether the DIMMs have an identification device.
