# Origin 3000 network router registers as the kernel reaches them

The eight registers the IP35 kernel's router accessors reach by a constant register number: status and revision, port
status and error, protection configuration, port reset mask, global parameters 0 and 1, port error clear and the LED
(`jbus`) register: [registers.md](registers.md). The six UART-register slots at `0x240` to `0x268` that the brick
controller's console routines use are in [registers-extra.md](registers-extra.md) (`jbus1_0` to `jbus1_5`, role inferred
from the routines' names). Offsets are established as accesses made by the shipped routines; names are the public Linux
SN router header's (`include/asm-ia64/sn/router.h`), matched by offset; meanings are inferred. The two generated tables
are census output and carry no reset values; those are [below](#reset-values). Every register and field of part `0x3017`,
with access modes, is on [the NUMAlink 3 router page](../router_nl3/README.md).

Also called: the Origin 3000 router, R-brick router, NUMAlink 3 (NL3) router, SN1 router, part `0x3017`, the IP35 router
vector registers, the R-brick router census, `RR_` register numbers.

Router behaviour, not just offsets, is on shared pages: [the Router behaviour page](../router/behaviour.md) for reset
state, routing-table encoding, fences, errors and the PROM's bring-up, and [the Router census](../router/README.md) for
how a vector access reaches each register. This page is the register unit's front page; the rows below send each
question to the page that answers it.

## Port blocks

The census table in [registers.md](registers.md#registers) lists offsets flat, but three of its eight rows are per-port
registers, and the IP35 kernel reaches each one at a port base. The register number for port `p` (1 to 8) is
`((p+1) & 0xe) << 15 | ((p+1) & 1) << 11`, OR-ed with the offset (`router_port_init`, read in full, established;
[router/README.md](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ)).
Per port, the kernel reaches:

- `+0x0`: port parameters, read and written (not in `registers.md`).
- `+0x8`: status and error, read (the flat `port_status_error` row at `0x8` is this register, not a chip-wide one).
- `+0x18`: reset mask, read and written (the flat `port_reset_mask` row).
- `+0x20` and `+0x28`: histogram 0 and 1, written with zero. The flat `global_parms0` and `global_parms1` rows are the
  same offsets without a port base, which the kernel also reaches.
- `+0x88`: error clear, read once.

Chip-wide `0x8` is not the status register: it is port reset, with bit 0 the local block, bit `L` link `L` (1 to 8)
and bit 9 a warm reset of the chip's ports (field names from the [NUMAlink 3 table](../router_nl3/registers.md#register-port_reset),
matching the public SN1 header). No routine read accesses it, and its effect on this chip is unknown.

Chip-wide `0x10` holds a reset permit for link `L` at bit `L-1` (bits 7:0), the meta identifier in bits 11:8,
force-local in bit 12 and directory-compare disable in bit 13
([fields](../router_nl3/registers.md#register-protection_config), established for the positions, inferred for the roles).

A local routing-table entry reads back bits 11:0 and a global entry bits 3:0
([table entry width](../router_sn1/README.md#width-of-a-routing-table-entry)).

## Status word

The IP35 kernel's global status read (`router_init`, read in full) gives these fields, established as the offsets and
field positions the code uses; their meanings are inferred from the header names:

- Chip id in bits 27:12, compared with `0x3017` (`12311`).
- Input port in bits 55:52, which the kernel stores. The IP35 PROM 6.210 takes the arrival port from the same bits
  (`0x1fc25144`).
- Link-working bit for port `p` at bit `35 + 2p` and reset-failed bit at `34 + 2p`.
- Revision in bits 31:28: the inventory builder (`get_router_invent_info`, `kernel.o` `0x24c8`) copies them into the
  router's inventory record. The name comes from the public header and the printed `Revision 1`
  ([router_sn1](../router_sn1/README.md#error-and-status-registers-as-the-code-needs-them)).

The Origin 2000 router's PROM takes the arrival port from bits 48:46 and the revision from bits 7:4
([behaviour.md](../router/behaviour.md#bring-up-as-the-prom-performs-it)). Neither position applies to this chip.

The rest of the word is manufacturer `0x24` in bits 11:1, a hardwired 1 in bit 0 and four local error flags, write one
to clear, in bits 35:32. An idle revision 1 router with no link up reads `0x13017049` plus the arrival port, 1 to 8
(inferred; the router diagnostic requires that word, [chip ID](../router_sn1/README.md#chip-id)). The same word answers
at `0x600000`: PROM and kernel probe a neighbour there and take part `0x3017` as a router, `0x3012` as a node
([vector I/O](../bedrock_lb/README.md#vector-read-and-write-as-the-prom-uses-them), established).

The two link bits of a port read 0 went down, 1 reset failed, 2 up, 3 not used. PROM discovery tests only the
link-working bit, so a port with no cable must read it clear or the PROM probes it (inferred from
[the discovery test](../../platforms/bricks/rbrick.md#partition-fences-and-reset)). Which of 0 and 1 real silicon reads
there is unknown; a status read from a router with an empty port would settle it.

## Reset values

From the register description in IP35 PROM 6.210 (established as SGI's description of the part, not a measurement;
table layout on [the NUMAlink 3 page](../router_nl3/README.md#the-tables-and-how-to-read-them-again)). Registers not
listed reset to 0.

| Register | Reset |
|---|---|
| `0x0` status | `0x13017049` |
| `0x10` protection configuration | `0xff`: every link may reset the chip, meta id 0, force-local off |
| `0x20` global parameters 0 | `0x01d7fffff01ff7e1` |
| `0x28` global parameters 1 | `0x00000000ffffe000` |
| `0x50` JBus control | `0x32020`; bits 23:20 come from pins |
| port `+0x0` parameters | `0x0f001bf0` |
| port `+0x10` channel test | `0x0a5fffff` |
| port `+0x18` reset mask | `0xff` |

Scratch 1 and 2 (`0x108`, `0x110` and their aliases `0x508`, `0x510`) and both routing tables have no described reset.
Their contents are unknown; a read of an idle router before firmware writes would settle them. The PROM writes both
tables before anything routes through them. SGI's router diagnostic expects `0x01d7ff3ff01ff7e1` from `0x20` after a
local reset, two bits (39:38) short of the value above; reading `0x20` before and after that reset would settle whether
the two differ.

## What each register must do

Access modes and fields are the PROM table's ([registers](../router_nl3/registers.md#registers)). All registers are
64-bit. Bits no field names are best read as zero (inferred; for `0x10` the diagnostic requires all ones to read back
`0x3fff`).

| Register | Behaviour | What shipped software does |
|---|---|---|
| `0x8` port reset | write only, special action: bit 0 local block, bit `L` link `L`, bit 9 warm reset | the router diagnostic writes 1; no PROM or kernel routine found writes it |
| `0x10` | read/write: bits 7:0 reset permits, 11:8 meta id, 12 force-local, 13 directory-compare disable | PROM and kernel read-modify-write it (established) |
| `0x18` global port definition, `0x38` to `0x48` debug and L2 | read/write fields | none of the routines read needs more than storage |
| `0x30` diagnostic parameters | read/write; send-data-error bits act on access | the PROM writes it |
| `0x20`, `0x28` global parameters | read/write; arbitration and timeouts | the PROM sets the age rate (`0x28` bits 11:8) to 7 and the kernel rewrites fields of both ([R-brick routers](../../platforms/bricks/rbrick.md#shipped-firmware-and-kernel-readings-inferred)); storage with readback is all that is needed (inferred) |
| `0x50` | read/write timing fields; bits 23:20 read-only position pins | PROM reads bits 21:20, inverts them: bit 0 MetaRouter, bit 1 repeat router ([role values](../../platforms/ip35/metarouter-route-and-roles.md#role-values-e-for-the-prom-i-for-the-pins)) |
| `0x100` to `0x120` scratch 0 to 4 | 0 to 2 are 64-bit, 3 and 4 one bit | scratch 0 bit 63 marks the router booted, bits 62:56 hold its number, bits 47:0 its serial |
| `0x500` to `0x510`, `0x518`, `0x520` | write-if-zero aliases of scratch 0 to 2; set-on-read aliases of 3 and 4 (inferred from the `_WZ`, `_SZ` names) | lock: read `0x518` until bit 0 is 0, release by writing 0 to `0x118` (established) |
| `0x240` to `0x278` | byte-wide 16550 to the L1, register `i` at `0x240 + 8 * i` | [router-side UART](../l1/README.md#router-side-uart-ip35-rtr_uart_-in-l1o) |
| `0x8000` barrier | one register in the table, 32 contexts in the public header | none found |
| port `+0x8` status and error | every flag and count write one to clear | read; reading must not clear it |
| port `+0x88` error clear | same positions, clear on read; bit 38 is write one to clear | read once per port at kernel start; `rstat` reads it; the PROM also writes it, so accept writes |
| port `+0x20`, `+0x28` histograms | write one to clear; `+0x30`, `+0x38` are read-clear aliases | written with zero; a model that counts nothing reads zero (inferred) |

Port flag positions are on [the NUMAlink 3 page](../router_nl3/README.md#status-port-errors-and-routing-tables). Which
events set them, what each port-reset bit clears and whether a zero write clears a histogram are unknown; a real router
with an injected link error, read around each operation, would settle all three.

## Vector access

Software reaches the router only by vector read (type 0) and write (type 1) from a node; the IP35 does not use exchange.
The route is one 4-bit exit port per hop, first hop in bits 3:0, and the router where it ends answers. The reply's
status must echo the type, ids and address; no shipped software reads the return route
([vector I/O](../bedrock_lb/README.md#vector-read-and-write-as-the-prom-uses-them), established). Error replies are
codes 4 address, 5 command and 6 protection. Which one the router returns for a register number it does not have is
unknown; a vector read of such a number on a real router would settle it.

## Routing

An entry is a turn count: a message entering port `p` with turn `t` leaves port `((p - 1 + t) mod 8) + 1`. The router
looks up the next router's turn in the tables of the port the message entered by: local entry `D & 0x7f` when
destination node `D >> 7` equals the meta id (`0x10` bits 11:8) or force-local is set, else global entry `D >> 7`
(inferred: it is how [the PROM fills the tables](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established)).
A local entry keeps bits 11:0, three 4-bit slots, and a global entry bits 3:0. The PROM writes only bits 3:0, with 0 to
7 or `0xf` for unset. When the silicon uses the other two local slots is unknown; a traced route with the three slots
set differently would settle it.

## Resets

Protection bit `L - 1` clear means a reset arriving on link `L` does not reset this chip. The PROM writes the same value
to `0x10` bits 7:0 and to all eight masks, so which way a mask bit points is not visible in the writes; the working
reading is that mask `n` bit `p - 1` lets a reset arriving on `p` leave by `n`
([arrival permit and mask direction](../../platforms/bricks/rbrick.md#partition-fences-and-reset), inferred). What an
accepted warm reset clears is unknown; reading `0x10`, the masks and scratch around one would settle it. A real chip
reset gives the values under [Reset values](#reset-values) (inferred).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers), [Port blocks](#port-blocks) and [What each register must do](#what-each-register-must-do) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Reads during discovery](../router_sn1/README.md#reads-during-discovery-established) and [writes during router setup](../router_sn1/README.md#writes-during-router-setup-established), both the IP35 PROM; [fences](../../platforms/bricks/rbrick.md#partition-fences-and-reset) |
| interrupts | [What each register must do](#what-each-register-must-do): Inferred: none. The register description has no interrupt enable, pending or destination field, and the software that watches a router polls it |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | Registers are whole 64-bit vector payloads; [Vector access](#vector-access) |
| error behaviour | [Status word](#status-word), [What each register must do](#what-each-register-must-do) and [counter output](../router_sn1/README.md#link-counter-output) |
| timing and ordering | Unknown: packet and register latency. Software only needs a reply within its vector poll, 25.6 ms per try ([vector I/O](../bedrock_lb/README.md#vector-read-and-write-as-the-prom-uses-them)); settled by a timed vector read on a real router |
| revision differences | Inferred: only revision 1 appears (reset value of `0x0`, IRIX inventory). [Port block addressing](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ) differs from the Origin 2000 router |
| software expectations | [What each register must do](#what-each-register-must-do) and [link-down messages](../router_sn1/README.md#messages-when-links-are-down-prom-6210-text-established-triggers-as-noted) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Routing](#routing) |
| errata and driver workarounds | [What each register must do](#what-each-register-must-do): Inferred: none. No revision test or workaround for this part appears in the router accessors, the PROM routines read or the public header |
| board wiring | [R-brick NUMAlink 3 ports](../../platforms/bricks/rbrick.md#numalink-3-ports): rear connectors A to H are numbered 1 to 8, with C-bricks on 2 to 5. Unknown: whether those numbers are the chip's link numbers; settled by a PROM boot or router probe naming the ports of a known cabling |

Checklist: complete

## Cold read

Last read at eecc0776f on 2026-12-28, against this page, the pages it links and the QEMU `sgi-origami` model at
0530deaf1b40 (`hw/misc/sgi-sn1-router.c` and `sn1-router.rst`). Reset values, access modes, the unconnected-port rule,
routing lookup, vector replies and the interrupt question are answered above. What is left needs hardware or a router
specification:

- What each port-reset bit and an accepted warm reset clear, and which way a reset-mask bit points.
- Scratch 1 and 2 and routing-table contents at power-on, and whether a local reset restores bits 39:38 of `0x20`.
- What an empty port reads in its link bits, and what a held or unpowered chip keeps.
- Which events set the error flags, and whether writing zero clears a histogram.
- When a local entry's other two slots are used.
- What the router replies for an unlisted register number, and what `0x50000` (read once by the SHub 1 PROM's UART
  set-up) holds.
- Barrier, timeout and arbitration behaviour, what is wired to the bank at `0x200`, and latency.
- Which R-brick connector is which link number.

Where the model differs from this page:

- A cold reset zeroes every register; `0x10`, `0x20`, `0x28`, `0x50` and port `+0x0`, `+0x10`, `+0x18` reset non-zero.
- Manufacturer id and bit 0 of `0x0` read only with synthetic diagnostics on.
- `0x10` keeps all 64 bits on a plain router; `0x18` reads zero and refuses writes there; `0x30` refuses writes.
- `0x200` to `0x238`, `0x500` to `0x510` and `0x520` are absent; `0x8000` is 32 words.
- `0x8` refuses writes apart from a local reset in diagnostic mode.
- Port `+0x8` has no flags and no write-one-to-clear; `+0x88` reads zero and refuses writes; the `+0x30`, `+0x38`
  aliases are absent.
- A plain router's table entries keep 4 bits. Routing reads only the local table and ignores the meta id and
  force-local.
