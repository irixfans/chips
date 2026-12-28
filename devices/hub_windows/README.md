# Hub register arrays (window views)

Not a chip: this unit lists runs of consecutive Hub registers as one array each, so that the end of a run is data. The Hub's own
units name the first entries of each run one by one, and an array here starts at the first entry they leave out, so every offset has
one name. It holds the memory performance counters 1 to 5 (`md_perf_cnt1`), microcontroller and UART 0 registers 2 to 7
(`md_ureg0_2`), I/O partial-request buffer entries 8 to f (`iio_ioprb_8`) and PIO read address table entries 1 to 7
(`iio_prte_1`). The graphics window, the microcontroller and UART 1 block and the network age registers are named entry by entry in
the Hub's own units, and so are the meta and local routing tables (entry 0 from the census, the rest as arrays there), so none of
them is an array here. Every behaviour belongs to the unit named below. The generated reference is [registers.md](registers.md).
The names "microcontroller" and "UART" come from the IRIX table and the public header. The Hub memory page reports that the UART
header calls this block a simulator debugging port ([Hub memory and directory](../hub_md/README.md)), so they are names, not findings.

Also called: Hub register windows, PRB and PRTE arrays, `MD_UREG`, `MD_PERF_CNT1` to `MD_PERF_CNT5`, `IIO_IOPRB_8` to
`IIO_IOPRB_F` (`II_IPRB8` to `II_IPRBF`, PIO request buffers), `IIO_PRTE_1` to `_7` (`II_IPRTE1` to `7`, PIO read table).

| Array | Behaviour lives in |
|---|---|
| `md_perf_cnt1`, `md_ureg0_2` | [Hub memory and directory](../hub_md/README.md) |
| `iio_ioprb_8`, `iio_prte_1` | [Hub I/O interface registers](../hub/README.md#ii-io-interface) |

## Reset by array

Established: the IRIX 6.5.7 Hub register description table, whose compiled copy is in the IP27 PROM 6.156 image (rules and caveats:
[Hub reset expectations](../hub/README.md#reset-expectations)). Each array takes the value of the registers the table lists at its offsets; the
table marks a register as "see" another register, that register takes the other's fields and therefore its reset values. No value below is a read from a Hub. `registers.toml` grades these resets established in the retools sense (the table states them); as a prose rating they are established, as the linked section explains.

| Array | Table value per entry | Basis in the table |
|---|---|---|
| `md_perf_cnt1` | unknown | the table gives no reset for the 20-bit count (bits 19:0); software writes each counter before it relies on it |
| `md_ureg0_2` | 0 for register 7; unknown for 2 to 6 | of these six the table lists only `MD_UREG0_7`, whose 8-bit data field (7:0) is flagged 0 |
| `iio_ioprb_8` | 1 | credits (7:0; `xtalkctr` in the public header's field list) reset 1, every other field 0, for each of the nine entries (entry 0 and entries 8 to 15; the array has no entries 1 to 7, and the table lists only these nine) |
| `iio_prte_1` | 0 | all eight table entries (0 to 7), every field 0 |

Unknown on hardware, for every row: the table is a vendor software description, not a measurement. A Hub specification would settle it. Until one is held, the model's values stay approximations (listed at the end of this page).

## Performance counters

- Established (IRIX 6.5.7 source): each counter holds a 20-bit count in bits 19:0, and `md_perf_sel` at `0x210000` holds the
  enable in bit 3 and the set number in bits 2:0. To start a set the kernel writes 0 to all six counters, then the enable
  and set; to stop it writes 0 to `md_perf_sel`; then it reads all six with 64-bit loads
  ([`MD_PERF_SEL`](../hub/README.md#register-inventory)).
- Inferred: a counter stops at `0xfffff`, because the kernel marks a read of that value as overflowed.
- Established (IRIX 6.5.7 source): what SGI's software takes each counter to count. No capture shows a count.

| Set | `CNT0` | `CNT1` | `CNT2` | `CNT3` | `CNT4` | `CNT5` |
|---|---|---|---|---|---|---|
| 0, memory cycles | idle | blocked (no output queue space) | refresh | directory-only busy | memory and directory busy | other busy |
| 1, outgoing messages | intervention and invalidate | backoff intervention and invalidate | writeback acknowledge | exclusive, shared or uncached response | NACK | other replies |
| 2, outgoing interventions | invalidate | intervention remove | intervention read-exclusive uncached | intervention read-shared uncached | intervention read-exclusive | intervention read-shared |
| 3, incoming messages | other requests | read requests | write replies | revision replies | fetch-and-op cache hits | fetch-and-op cache misses |
| 4, directory state of reads | unowned | poisoned | shared | exclusive to requester | exclusive to another | busy |
| 5, local requests | processor 0 reads | processor 0 writebacks | processor 1 reads | processor 1 writebacks | I/O reads | I/O write invalidates |

- The IP27 PROM also uses the counters as scratch storage and needs them to hold what it writes: it zeroes all six before the
  two processors of a node arbitrate, and passes boot status from processor A to B in counters 2 to 5 (established, IRIX
  6.5.7 PROM source;
  [PROM multiprocessor start](../../software/firmware/ip27/prom-multiprocessor-start.md),
  [boot status](../../software/firmware/ip27/prom-boot-status-and-cache-as-ram.md)).

## PIO request buffers and read table

- `IIO_IOPRB` has one entry per widget: widget 0 is `iio_ioprb_0` and widgets 8 to f are `iio_ioprb_8` to `_f`. Established:
  at start-up the IRIX kernel (`hub_setup_prb`) and Linux (`ip27-hubio.c`, 4.19-rc1) read, modify and write all nine entries,
  so software takes them as read-write storage that keeps the fields it does not set. Both replace the credit count, so
  neither depends on its reset value ([`hub_setup_prb`](../hub/README.md#further-routines-of-the-ip27-kernel-ip27unix)).
- The IRIX PIO error handler reads `ERROR` (bit 48) of entry 0 and entries 8 to f (established,
  [Hub unit](../hub/README.md#register-inventory)).
- The read table has eight entries, and widget `w` (8 to f) owns entry `w - 8`: after a PIO read error `hub_error_devenable`
  reads that entry and, if bit 56 is set, frees it through `IIO_IPDR` (established, `IP27/unix` `0xc000000000027b24`). The
  IRIX source describes such an entry as left sticky by the failed read.
- `hub_widget_reset` instead searches all eight entries for bit 56 and a widget number in bits 31:24 (inside `addr`) that
  matches, stores 0 to each match and then frees it (established,
  [Hub unit](../hub/README.md#further-routines-of-the-ip27-kernel-ip27unix)). Zero is the only value any shipped routine
  read here stores to an entry.

## Unknown fields and access

The IRIX 6.5.7 kernel dump routine reads every offset from `0x220000` to `0x2200f8`, from `0x210000` to `0x210038` and the
read table with 64-bit loads (established, `dump_hub_registers`, `IP27/unix` `0xc00000000021a300`), so software expects all
of these, and the request buffers, to answer a read.

- Unknown: what the reserved bits do. The IRIX 6.5.7 register table marks `iio_ioprb_8` bits 63:49, 39:38 and 23:22 reserved,
  reset 0. For `iio_prte_1` the public header reserves bits 63:57, 55, 43:41 and 2:0, but that table differs: it names bit 60
  `VALID` and bit 56 `TO`, and runs the address down to bit 0. The kernel tests bit 56 as the in-use bit. A Hub specification
  would settle it.
- Unknown: what `md_ureg0_2` to `md_ureg0_7` reach (copies of the two I2C controller registers at `0x220000` and `0x220008`,
  another device or nothing), what their 8-bit data field (bits 7:0) does, and whether they take writes. The vendor table
  lists only register 7. No shipped software writes them or acts on a value from them: the IRIX 6.5.7 console and I2C
  code use registers 0 and 1, and the Hub census of `IP27/unix` and the IP27 CPU PROM and a scan of the 6.156 I/O-board
  PROM find no other access. A Hub specification would settle it.
- Unknown: which initiator code is which in `iio_prte_1` bits 45:44 (T5A, T5B or I/O). The IRIX and public headers and the
  vendor table give no values, and the kernel routines above do not read the field. A Hub specification would settle it.
- Unknown: whether the counters count on silicon, and their value out of reset. No software depends on the reset value. A
  Hub specification or a counter capture would settle it.
- Unknown: what the Hub does with a nonzero store to a read table entry, and what a held entry refuses. A Hub specification
  would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [Reset by array](#reset-by-array): the vendor register table states a value for three of the four arrays (for `md_ureg0_2`, register 7 only) and none for `md_perf_cnt1`; no value is a hardware read |
| bring-up sequence | [Hub bring-up](../hub/README.md#bring-up-and-software-expectations) |
| interrupts | [Hub interrupts](../hub/README.md#interrupts-to-the-processor) |
| DMA and descriptor formats | Not applicable: these are views of registers; the engines are in [bte.md](../hub/bte.md#dma-interrupts-and-byte-order) |
| byte order | [Hub DMA and byte order](../hub/README.md#dma-and-byte-order) |
| error behaviour | [Hub error handling](../hub/README.md#error-and-interrupt-handling-established-unless-marked) |
| timing and ordering | [Hub timing and ordering](../hub/README.md#timing-and-ordering) |
| revision differences | [Hub revision differences](../hub/README.md#revision-differences) |
| software expectations | [Performance counters](#performance-counters), [PIO request buffers and read table](#pio-request-buffers-and-read-table), [Hub software expectations](../hub/README.md#routines-of-the-ip27-kernel-that-touch-the-node-controller) |
| pixel formats and arithmetic | Not applicable: the registers are counters, buffers and routing tables, not pixel data |
| algorithms | Not applicable: views of registers, no computation of their own |
| errata and driver workarounds | [Hub errata](../hub/README.md#errata-and-driver-workarounds) |
| board wiring | [Hub board wiring](../hub/README.md#board-wiring) |

Checklist: complete

## Cold read

Last read at 5065c680 on 2026-12-28, against this page and QEMU `sgi-origami` 470ea4fa985a: 6 gaps fixed, 5 hardware-only, 4
model approximations listed below.

Settled in this read: the counter layout, start and stop order and the meaning of each counter in each set; that both kernels
write request buffer entries 8 to f; which read table entry a widget owns and how software frees it; which of these offsets
software reads; and that no shipped software uses `md_ureg0_2` to `_7`.

Hardware-only gaps:

- Reserved bits of `iio_ioprb_8` and `iio_prte_1`.
- What `md_ureg0_2` to `_7` reach and whether they take writes.
- The initiator code values.
- Whether the counters count on silicon, and their reset value.
- What a nonzero store to a read table entry does, and what a held entry refuses.

Model approximations:

- `md_ureg0_2` to `_7` have no model row: they read 0 and writes are dropped with a log message.
- `iio_ioprb_8` to `_f` have no model row: they read 0 where the table gives 1, and the start-up writes of IRIX and Linux are
  dropped.
- `iio_prte_1` to `_7` have no model row: they read 0, which matches the reset, and writes are dropped. No PIO read error
  holds an entry.
- `md_perf_cnt1` to `_5` are stored as 20-bit values and never count, `MD_PERF_SEL` is not decoded, and they reset to 0.
