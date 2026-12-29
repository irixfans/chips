# Synergy (Itanium processor-bus ASIC, SN1 IA-64 node)

Also called: Synergy, the Synergy ASIC (SGI's manual), the processor bridge logic or bridge ASIC (SGI's patents), the
"synergy bridge chip" (Bedrock patent), the Itanium bus bridge, the SN1 (SNIA) IA-64 node's front-side-bus controller with
its 64 MB L4 ("Synergy cache", "bridge cache"). Its Linux register prefix is `SYN`.

SGI's preliminary configuration manual for this machine (*SGI SNIA 3000 Series Internal Technical Configuration Manual*,
108-0312-001, May 2001) names the chip: the Synergy ASIC is the interface between the Itanium processors and the Bedrock
(chapter 2). Its C-brick block diagram (figure 3-10) draws two Synergies, each with up to two Itaniums on its bus, its own
64 MB cache and a 1.6 GB/s link to the Bedrock, and its text puts the ASICs and the L4 caches on the IP37 board
(established, as a preliminary manual states it). The processors are first-generation Itaniums at 733 or 800 MHz with 2 or
4 MB of L3. The Linux flush routine, the simulator script (`syn_cac_64m_8w`) and the patent agree on 64 MB in 8 ways.

Mode: **no-spec**. No Synergy specification is held. Register facts are from SGI's own Linux platform code for the SN1 IA-64
node; the chip's structure comes from SGI patents that describe the bridge logic (cited where used). Offsets and access sequences are `established` as software expectations and meanings are graded where each is
stated. The patent cited throughout, US 6,751,705 B1 ("Cache line converter", Solomon et al., filed 2000-08-25), describes
a bridge between Itaniums and an SN1 node and does not use the name Synergy, so what rests on it is inferred. The chip's role, placement and the platform around it are in
[platforms/sn1-ia64/synergy.md](../../platforms/sn1-ia64/synergy.md); the register table is
[registers.md](registers.md), generated from `registers.toml`.

## What is known in one place

- One Synergy per Itanium front-side bus, two per node, each between one Bedrock processor interface and two Itanium slots.
- Reached at physical `0xe0000000000` plus the offset by a processor on its bus (one 64-bit store), and from any node through
  the Bedrock's hub special space at the remote register window plus `0x04000000` or `0x05000000` (a write is four 64-bit
  stores at offset times four, the value shifted right by 48, 32, 16 and 0; the chip is inferred to take the low 16 bits of each, see
  [Timing and ordering](#timing-and-ordering); a read is one load at the plain offset).
- Each remote window is 16 MB. The MIPS IP35 PROM's register dictionary (6.210, file offset `0x1652b8`) lists
  `HSPEC_SYNERGY0` and `HSPEC_SYNERGY1` as 2,097,152 64-bit words each, at offsets `0x04000000` and `0x05000000` of the
  Bedrock's remote register window, with one unnamed 64-bit data field (established). It names no register inside them.
- Registers the software touches: eight interrupt vector masks (A and B per 64 vectors), `FSB_CONFIG` (`0x450`), a cache-way
  disable mask for its L4 (`0xae0`), two registers polled as a PIO write barrier (`0x330`, `0x338`), and four performance
  registers (the FSB 0 control and counter pairs; the FSB 1 set is defined but the kernel does not use it).
- Nothing is known of resets or of any register outside those 20 offsets. The questions page lists the routes tried.

## Cache

From the patent (inferred for Synergy): the L4 is tagged on chip in 512-byte blocks of four 128-byte sectors, the Bedrock
system's coherence line; each sector is two 64-byte processor-bus lines with bits recording whether a processor holds them.
The data is external DDR SDRAM. The L4 holds a superset of the two processors' caches for Exclusive and Modified lines;
a Shared line can be replaced without evicting the processors' copies. Block transfers on the processor bus are 64 bytes
and other transfers 8. Each processor can have 16 reads and 8 writes outstanding, and the bridge 8 reads and 16 writebacks
toward the Bedrock, where it presents a subset of the R12000 external (SysAD) interface. An embodiment with a 32 MB cache
is also described; no such machine is documented. Replacement policy and tag access registers are unknown; a Synergy
specification would settle them.

## Bring-up

The only bring-up code held is SGI's simulator fake PROM. Per Synergy it writes all ones to the eight vector-mask
registers, then `FSB_CONFIG` with `(nasid << 16) | (synergy << 9)`; the order and where this sits among the other node
setup is in [fake-prom.md](../../software/firmware/sn1-ia64/fake-prom.md#what-it-initialises-in-order) (established; the fake PROM is not silicon firmware). The kernel then enables a vector for a processor by setting its bit in
the A (slot 0) or B (slot 1) mask register and clearing it in the other, as
[synergy.md](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use) describes. What a real
PROM did, and whether the L4 needed initialising first, is unknown.

## Interrupts

Synergy delivers Bedrock interrupts to the Itanium slots. Software enables vector `v` for slot 0 or slot 1 through the
vector-mask pairs, with vector `irq = Bedrock pending bit + 64`; the clamped top vector is 182. Vectors 65 and 182 stand
for groups of pending bits. The grades, the two kernel numbering disagreements and the handlers are in
[synergy.md](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use) and its 2.4-series
table.

How a Bedrock pending bit reaches a processor (inferred, patent): the bridge watches the processor interface's bus for
interrupt commands and for writes to interrupt bits, and keeps its own 128 one-bit registers, one per level, each
remembering that an interrupt is owed. A priority encoder picks a level, the bridge puts one Itanium interrupt
transaction on its bus, addressed with a per-processor destination ID it holds, and only then issues the next. So the
processor gets a message, not a level held until the Bedrock bit is cleared. The offsets of the destination ID and pending
registers are unknown. Priority order, which slot gets a vector enabled in both masks, and whether a disabled vector stays
owed and fires when enabled are unknown; a Synergy specification, or an SN1 IA-64 machine, would settle them.

The patent also has the bridge turn writes to two register locations, seen on the Bedrock-side bus, into a global TLB
purge (purge TC) on the processor bus; a second pair arriving before the first has finished raises an error interrupt.
The two locations and who writes them are unknown.

## Byte order

The same patent says the bridge logic can swap all bytes of cached transfers by a mode bit chosen at reset, and for uncached
accesses chooses byte order per request from physical address bit 43. That matches the platform page's two views of
uncached space (swizzled and unswizzled, differing in bit 43) and the `r ^ 4` register layout the kernel uses in the
unswizzled view
([synergy.md](../../platforms/sn1-ia64/synergy.md), 2.4-series table, "Uncached space has two views"). Rating: inferred
that Synergy rather than the Bedrock performs the swap; the patent names the bridge logic, and its text names Synergy only
in passing. The cached-transfer swap bit is chosen at reset; its strap or register is unknown. Synergy's registers are 64-bit words: a local write is one 64-bit store and a remote write is four (see [Timing and ordering](#timing-and-ordering)).

## Error behaviour

The patent says each error the bridge detects on its Bedrock-side bus raises an error interrupt, and figure 13 lists them
(inferred for Synergy):

- SysCmd parity error: an interrupt, invalidate or intervention request, or a response whose first data cycle is hit, is
  discarded; later data cycles only interrupt.
- Correctable SysAD error with good SysCmd: corrected, and the transfer continues.
- Uncorrectable SysAD error with good SysCmd: an address cycle discards the request; a data cycle marks the data bad in
  the response buffer.
- SysResp parity error: the response is discarded.

A deferred processor request that ends in error is answered with a hard-error or retry response. On the Bedrock side, the
Bedrock raises its own pending bits for crossbar, local-block, NACK, clock, correctable and system-controller errors,
which the Linux handler for vector 182 reads and panics on
([synergy.md](../../platforms/sn1-ia64/synergy.md), table row "Interrupt vectors 65 and 182"). No Synergy error or status
register offset is known beyond the two polled write-status offsets. Unknown: the Synergy error and ECC registers and
their bits, and the vector its error interrupt uses; would be settled by a Synergy specification or an SN1 IA-64 PROM image.

## Timing and ordering

- A remote read is one 64-bit load at the offset; a remote write is four 64-bit stores at the offset times four, then a
  memory fence (`mf.a`); a local write is one 64-bit store then `mf.a`. Established (Linux
  2.4.18 and v2.5.0 `synergy.h`), described at
  [synergy.md](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use).
- How the four remote stores combine: they go to consecutive 8-byte addresses from offset times four, carrying the value
  shifted right by 48, 32, 16 and 0, unmasked (established, same source). The factor of four is inferred to be the Bedrock
  junk bus, not a defect: it takes 64-bit reads and 16-bit writes, and the Bedrock patent (US 6,751,698 B1) maps eight
  write addresses to one device address for the flash PROM ([boot-flash](../../software/firmware/ip35/boot-flash.md)). With a 16-bit write
  unit, the four stores land on the four halfwords that a 64-bit load at the plain offset returns, most significant first.
  So each store is one junk-bus write of the low 16 bits. Whether the register changes per halfword or only after the
  fourth is unknown; a Synergy specification, or a remote partial write and read-back on hardware, would settle it.
- PIO write barrier: after a read of the Bedrock revision register, the kernel polls `0x330` (Synergy 0) or `0x338`
  (Synergy 1) until it is nonzero, sleeping 5 microseconds per pass. Which register serves which Synergy is stated in the
  kernel code. The loop exits on nonzero (established). The comment's "clear" most likely means the pending-write
  state has cleared, which makes nonzero the done state: the SN2 kernel's identical loop polls a SHub write-status register
  whose top bit is "no pending writes or errors" (inferred, by analogy; SHub is a different chip). The bit layout of
  `0x330` and `0x338` is unknown; a Synergy specification, or a hardware read of the two registers around a write known to
  be outstanding, would settle it.
- The patent says uncached writes to the system are acknowledged on completion, accelerated (write-combining) uncached
  writes at once, and all uncached operations to the network leave in FIFO order; invalidates and interventions arrive in
  FIFO order. Rating: inferred for Synergy (as above).
- Synergy's bus interface runs at 200 MHz and its processor-side logic and the L4 at 133 MHz in the patent's embodiment;
  inferred, and not a shipped-clock claim. SGI's manual gives 1.6 GB/s each way to the Bedrock.

## Reset values

Unknown: no reset value of any Synergy register is stated anywhere held; the fake PROM that writes the only known
power-on state is simulator-only. A Library search for Synergy and for SN1 IA-64 firmware finds only the Linux sources and the patents, which
give no reset values (nor does SGI's configuration manual), and no SN1 IA-64 PROM image is held; would be settled by a Synergy specification, such an image, or a read of an
unconfigured Synergy.

## Revision differences

Unknown: no Synergy revision, part number or ID register is known; the Linux code for v2.5.0 through v2.5.72 uses one
register set, which lacks `0xae0`, `0x330` and `0x338` (the 2.4.16 and 2.4.18 patch series add them); would be settled by a Synergy
specification or a PROM image that reads an ID.

The name also appears on MIPS IP35 nodes: OpenBSD calls local register-space offset `0x04000000` Synergy 0 and reads
register 0 there as a 16-bit identification register, with the board family in bits 15:12 (4 is Fuel). This is the
[board-identification word](../../software/firmware/ip35/ip35-board-word-and-config-block.md#1-the-board-identification-word);
the PROM's own dictionary calls that window `HSPEC_SYNERGY0` (above), so the name is the PROM's for a junk-bus region on
every IP35 node. The word a MIPS node returns there is inferred not to be a register of this chip, which exists only on the
IA-64 node. Unknown: what hardware on a MIPS node decodes it; would be settled by a node board schematic or service manual.

## Errata and driver workarounds

- The kernel's cache flush routine exists because the Synergy's `fc` implementation purges all other caches but not its
  own L4; software walks all eight L4 ways through `0xae0`. Established as the code's behaviour, inferred as the reason;
  see [synergy.md](../../platforms/sn1-ia64/synergy.md#further-facts-from-the-24-series-patches-and-unread-v250-headers).
- The v2.5.0 and 2.4.18 kernels disagree on how a vector above 127 maps back to a pending bit; the v2.5.0 form clears a
  different bit than raised the interrupt (a kernel defect, not a hardware erratum; see [the platform page](../../platforms/sn1-ia64/synergy.md#checked-against-the-linux-25-synergy-code)).
- The Linux header itself says vectors 65 and 182 are "not strictly accurate".

## Not applicable rows

- DMA and descriptor formats: Synergy has no descriptors. Memory and I/O traffic is cache-line transactions between the
  processor bus and the Bedrock; I/O coherence is kept in the Bedrock according to the patent (inferred as above).
- Pixel formats and arithmetic: nothing in Synergy handles pixels.
- Algorithms: the only computation is the L4 way and tag handling, whose software side is in the errata section.

## Unknowns and why

See [questions/sn1-ia64-synergy-registers.md](../../questions/sn1-ia64-synergy-registers.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](registers.md#registers): every offset is established from the Linux SN1 IA-64 code; the table's "established" column is the repository's three-value grade, not a hardware measurement |
| reset values | Unknown: no source states a reset value; would be settled by a Synergy specification, an SN1 IA-64 PROM image (none is held; Library search finds only Linux sources and patents) or a read of an unconfigured Synergy |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: Synergy has no descriptors or DMA engine, it passes cache-line bus transactions between the Itanium bus and the Bedrock (see [Not applicable rows](#not-applicable-rows)) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: no revision or ID register is known; would be settled by a Synergy specification or a PROM image that reads one |
| software expectations | [Platform page](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use); the L4's structure is in [Cache](#cache) |
| pixel formats and arithmetic | Not applicable: Synergy handles no pixel data |
| algorithms | Not applicable: no hash, CRC or filter; the L4 way walk is software and is in [Errata and driver workarounds](#errata-and-driver-workarounds) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Two per node on the IP37 board, one per Itanium bus, each with its own 64 MB cache (SGI 108-0312-001); decode and junk bus in [Where it sits](../../platforms/sn1-ia64/synergy.md#where-it-sits) |

Checklist: complete

## Cold read

Last read at b1f0fdf0d90a on 2026-12-28: 5 gaps fixed, 5 hardware-only, 0 model approximations listed below.

The gaps fixed were the cache structure, interrupt delivery, error cases, remote write assembly and window size. No QEMU model of Synergy exists at sgi-origami b77f03453484, so there are no model
approximations to list. What an implementer still lacks needs a Synergy specification, an SN1 IA-64 PROM image or a
machine:

- reset values, and what unlisted offsets and narrower-than-64-bit accesses return;
- every register beyond the 20 offsets, including interrupt destination ID, pending, error and purge-TC locations;
- interrupt priority, slot choice with both masks set, and delivery of a vector enabled late;
- the bit that means done in the write-status registers, and the other `FSB_CONFIG` and performance-control bits;
- when a remote write takes effect, L4 replacement, and any revision or ID.
