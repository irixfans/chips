# Origin 3000 R-brick router registers outside the census

Router register fields and link addresses that shipped firmware and the kernel use but the census of the router's vector
accesses does not give: the status word's link-state fields, the protection configuration, the position pins, scratch 3
and its set-if-zero alias, and the per-link error and reset-mask registers for links 1 to 8. Each register item is read from shipped code or the public Linux router header and none is measured on hardware; the arrival-port field is graded established and the rest inferred. The constants
at the end of the register unit come from published manuals and carry their own ratings.

Also called: the R-brick router, NUMAlink 3 router, SN1 router, the R-brick router vector space, `RBRICK_ROUTER`
registers, router part `0x3017`.

Router behaviour, not just offsets, is on shared pages: [the Router behaviour page](../router/behaviour.md) for reset
state, routing-table encoding, fences, errors and the PROM's bring-up, and [the Router census](../router/README.md) for
how a vector access reaches each register. This page is the register unit's front page; the rows below send each
question to the page that answers it.

## Open: minimal cabling

Which R-brick port a minimal Origin 3000 set of one C-brick, one R-brick and one I-brick cables the C-brick to is unknown. 007-4311-002 limits a C-brick to R-brick ports 2 to 5 (established, p. 36). The preliminary cabling guide's smallest routed table, 8 processors on an Origin 3400, puts the C-brick at U07 on port 2 and the one at U10 on port 3 of the R-brick at U19 (inferred; 108-xxxx-PR2 p. 2-30); it shows no single-C-brick router system, and its Table 1-4 destination column contradicts the rest. A verbose Origin 3000 PROM boot naming the populated port for a minimal configuration would settle it.

## Routing-table shape

Each link block holds 128 local entries of 12 bits and 16 global entries of 4 bits (inferred). The architecture manual
instead describes a 16-entry local and a 32-entry remote table (`ROUTER_LOCAL_TABLE_ENTRIES`,
`ROUTER_REMOTE_TABLE_ENTRIES`), but SGI's router diagnostic writes a different value to each of the 8 x 128 local
entries and reads all of them back ([below](#what-sgis-router-diagnostic-requires)), and the public header and the IP35
PROM use the same 128 and 16 ([the PROM's table fill](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established)).
A readback from a real R-brick router would make it established.

Which table a destination indexes, and the turn arithmetic, are under [Routing](../router_origin3000/README.md#routing)
(inferred). A vector route is different: it lists exit ports, four bits each, first router in bits 3:0 (established,
[the PROM's vector routes](../../platforms/ip35/metarouter-route-and-roles.md#how-the-vector-route-is-found-established-code-re-read)).

## What SGI's router diagnostic requires

`rtrb`, the router test in the sMDK field diagnostics (sha256 `3dced17f...`, addresses below are its virtual
addresses), runs on a system with R-bricks. These are what it accepts, so they are software expectations: inferred for
the silicon, and none read from a real router.

Status (compared at `0x10003ba8`, value built at `0x100037d4`): `0x13017049` with the arrival port in bits 55:52, and for each link bit
`35+2L` set when the topology has a neighbour there or bit `34+2L` (reset failed) when it has none. So revision is 1,
bits 11:0 are `0x049` (manufacturer `0x024`, bit 0 set), the local error bits are 0, and an uncabled port reads link
code 1.

Writable bits, from 150 patterns written and read back (`0x10003b84` to `0x10003f68`, ports from `0x100040d4`):

| Offset | Reads back |
|---|---|
| `0x8` port reset, `0x30` diagnostic parameters (never written) | 0 |
| `0x10` protection configuration | pattern & `0x3fff` |
| `0x18` global port definition | pattern & `0xffff` |
| `0x38`, `0x40`, `0x48` | low 10 bits of (pattern or `0x24`), pattern & `0x1ffffffff`, pattern & `0x3ffffffff` |
| `0x100` to `0x110` scratch 0 to 2 | all 64 bits |
| `0x118`, `0x120` scratch 3 and 4 | bit 0 |
| `P(L)+0x10` channel test | pattern & `0x004000000fffffff` |
| `P(L)+0x18` remote reset mask | pattern & `0xff` |
| `P(L)+0x200+8e` local table | pattern & `0xfff` |
| `P(L)+0x100+8i` global table | pattern & `0xf` |

After it clears the reset masks, writes `0x10` and then 1 (local reset) to `0x8` and waits, it requires (`0x10004bf4` to `0x10005180`):

| Offset | Value after local reset |
|---|---|
| `0x18`, `0x30`, `0x40`, `0x48` | 0 |
| `0x20` global parameters 0 | `0x01d7ff3ff01ff7e1` |
| `0x28` global parameters 1 | `0x00000000ffffe000` (tail timeout wrap `0xffffe`) |
| `0x100`, `0x118`, `0x120` | 0 |
| `P(L)+0x0` port parameters | `0x0f001bf0` (maximum burst `0x3f0`, null timeout 6, output port deadlock timeout `0xf`) |
| `P(L)+0x8` on a cabled port | bits 37:24 zero |

It does not check protection configuration, scratch 1 and 2, the tables or the masks after the reset.

## Repeat-router position flags

If the L1 type nibble reaches position bits 23:20 in order (inferred), a repeat router (`0xc`) reads bits 21:20 as `00`,
and discovery, which inverts them, sets both its MetaRouter and repeat-router flags. The PROM expects both on a repeat
router (established by replay, [the MetaRouter page](../../platforms/ip35/metarouter-route-and-roles.md#repeat-routers-at-416-to-512-processors)).
The pin order is unknown; a read of `0x50` on a real repeat router would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [Reset values](../router_origin3000/README.md#reset-values) from the PROM's register description (power-up), and [the diagnostic's values](#what-sgis-router-diagnostic-requires) after a local reset (inferred); the two differ in `0x20` bits 39:38. Bits 23:20 of `0x50` are not a chip reset value: the brick controller (L1 1.44.0) writes the stored router type (`0xf` ordinary, the default; `0xe` metarouter; `0xc` repeat router) to the router control expander at every reset release, before releasing the chip (established, disassembly; [R-brick page](../../platforms/bricks/rbrick.md#power-and-reset-in-the-stock-l1-firmware-reading)); that the nibble reaches bits 23:20 in order is inferred |
| bring-up sequence | [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| interrupts | None (inferred): no register enables, masks or addresses an interrupt, the designer's paper for the earlier router has software examine the error state, and IRIX polls ([Link state](../router/behaviour.md#link-state)); an SGI router specification would settle it |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Errors and counters](../router/behaviour.md#errors-and-counters) |
| timing and ordering | [Reset fences](../router/behaviour.md#reset-fences) |
| revision differences | Only revision 1 is known (inferred): the router diagnostic requires exactly 1 in status bits 31:28, and `hinv` on the related Origin 300 module prints Revision 1. Bits 7:4 carry the revision on the Origin 2000 router only. The port-block build difference is in [Port block addressing](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ) |
| software expectations | [Router diagnostic](#what-sgis-router-diagnostic-requires), [IP35 PROM and kernel](../router_sn1/README.md#what-the-prom-and-the-kernel-do-with-this-router) and [Bring-up as the PROM performs it](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Routing-table shape](#routing-table-shape); [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) is the Origin 2000 modulo-6 rule |
| errata and driver workarounds | [Parameters](../router/behaviour.md#parameters) |
| board wiring | Register link 1 to 8 is rear port A to H (inferred from the diagnostic's own labels); ports 2 to 5 take C-bricks and a six-port brick leaves 7 and 8 off (inferred), see [the R-brick ports](../../platforms/bricks/rbrick.md#numalink-3-ports) |

Checklist: complete

## Cold read

Last read at 368040b4bba4 on 2026-12-28, with the QEMU `sgi-origami` model at 723f3c0df35a. The nine model
approximations of the previous read are answered here or on [the register census page](../router_origin3000/README.md),
whose [cold read](../router_origin3000/README.md#cold-read) lists where the model differs. For this page's registers,
an uncabled port should read reset failed and a local table entry should keep 12 bits, and `0x50` should drive all four
position bits, not only 21:20.

Hardware-only:

- Scratch 1 and 2 and routing-table contents at power-up, and whether a local reset restores bits 39:38 of `0x20`.
- Whether the position nibble reaches bits 23:20 in order, and whether a repeat router reads both flags.
- Whether a real empty port reads reset failed, as the diagnostic expects, or went down.
- Which events set the error flags, and whether writing zero clears a histogram.
- What a turn above 7 does, and when a local entry's other two slots are used.
- Which way a reset-mask bit points, and what a link reset, a warm reset bit and an accepted warm reset clear.
- Which port a minimal one-C-brick system cables to.
