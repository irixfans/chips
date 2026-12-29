# Origin 2000 network router (CrayLink)

Also called: the Origin 2000 CrayLink router, Spider, the SN0 or IP27 router, `ROUTER-IR1`, the Origin 2000 and
Onyx2 module router, the R1 and R2 routers, router board `030-0841`. The Origin 3000 router is a different chip.

The router chip is a six-port CrayLink switch (the part SGI's paper calls Spider) that joins the Hubs of an Origin 2000 or
Onyx2 module and, through cables, other modules. Its register offsets and widths are
in [devices/router_origin2000/registers.md](registers.md), generated from
[devices/router_origin2000/registers.toml](registers.toml). Field layouts and reset
values are not in any public source. The reset values the IRIX PROM's register table gives (a firmware table, established, not a hardware read) are in [register-map.md](register-map.md); `registers.md` lists none because its census has no reset source. The three names in `registers.toml`'s alias list (port histogram, port parameters, port reset mask) are per-port registers at `+0x10`, `+0x0` and `+0x18` of each port block; the census table keys them by the same offsets as the global registers, so it carries no separate per-port rows, and the one-wire master is the `0x38` row. The layouts the IRIX software uses are in
[register-map.md](register-map.md), which also has the routing-table encoding, the fences, the PROM's access
sequence and the one-wire register that reads the board record. The link layer is
in [the crosstalk link page](../crosstalk/README.md), which covers the 128-bit micropacket and its
LLP rows for the router network.

This page keeps the public facts about the router that the register contract does not
carry: how it is built, what a message looks like, what the histogram selectors count,
and which boards carry it. Each fact has a grade and a source. Grades follow the
chips vocabulary: established, inferred, unknown. **Established** are as in [AGENTS.md](../../AGENTS.md).

## Ports, routing and messages

| Fact | Grade | Source |
|---|---|---|
| Six ports. Each port has a source-synchronous physical interface, link protocol logic, a receiver and a sender. The receiver can present a message straight to the crossbar when its queue is empty and the output is free. | established | 007-3439-002 Router sections, printed pp. 80-83 (Figure 3-3); Galles 1997 |
| A message is one header micropacket, then zero or more data micropackets. A tail bit marks the last one. | established | Galles 1997 |
| A micropacket is 128 data bits plus 8 sideband bits. The sideband carries the virtual-channel tag and link credits. | established | Galles 1997 |
| The header carries a 9-bit destination ID, a 4-bit direction, an 8-bit age and 2 bits of congestion control: 23 bits in all. The paper's prose reserves 23 bits and says the remaining header bits function as data. | established | Galles 1997, printed p. 36 (PDF p. 3), Figure 4 and "Message format" |
| Direction 0 is reserved for the chip's own administration block. Data messages use directions 1 to 6. | established | Galles 1997 |
| The destination ID is the node number. It is placed in address bits 40:32. Its upper 5 bits select the meta domain and its lower 4 bits the local node. | established | public IP27 PROM manual, remote addressing |
| Four virtual channels per port, credit-based flow control per channel, 256-byte receive buffers per channel per port. | established | Galles 1997 |
| Each port keeps linked lists, one per output port per virtual channel, so a blocked head does not hold up traffic for other outputs. | established | Galles 1997 |
| Ordinary age runs 0 to 239. Ages 240 to 255 are sixteen high-priority levels. Age advances at a programmable rate and the arbiter favours the oldest traffic. | established | Galles 1997 |
| A tail-timeout timer fabricates a tail and flags an error when a channel stalls mid-message. A deadlock timer resets a port that stays full with no progress. | established | Galles 1997 |
| Routes are fixed by the tables that software programs, and software may reprogram them. An entry holds one direction per exit port, so the tables offer no alternative path. | inferred | Galles 1997, printed p. 36 (PDF p. 3); 007-3439-002, printed p. 83 (PDF p. 97), "Routing Table"; the entry format in [register-map.md](register-map.md#routing-tables-block-7) |
| A header whose congestion-control low bit is set may adapt between two virtual channels, taking the least-used one at each port, so such messages can arrive out of order. | established | Galles 1997, printed p. 36 |
| A table entry is looked up one hop ahead, and an exit can depend on the port a message came in on as well as on its destination. | established | Galles 1997, printed pp. 36, 38 and 39 |
| The paper says the direction names the exit port. The IRIX PROM and kernel write a turn count relative to the entry port (exit port minus entry port, modulo 6), which resolves to the exit port the paper names ([register-map.md](register-map.md#routing-table-entry-encoding-and-lookup)). That the chip applies it this way is read from what firmware writes. | inferred for the chip; established for what firmware writes | Galles 1997; IRIX PROM and kernel |
| A vector-routed message names each exit port in turn, and the response follows the reverse path. | established | IP27 PROM manual section 6.1, p. 6-2 |

007-3439-002 also lists "adaptive routing", different paths for messages to one destination (printed p. 80, PDF p. 94).
Its own routing-table section and the designer's paper both say the tables are static. The bullet fits the
virtual-channel adaptation above or software reloading the tables; which was meant is not stated.

The paper's header figure (Figure 4) labels a 42-bit data field beside the 23 routing and control bits, and the prose
says all the header's other bits are data. The prose is taken: 105 data bits of the 128 (inferred by subtraction; the
figure's first row adds to 65, so its 42 is not a count of one 64-bit half). No software here reads or writes them.

## Links, errors and administration

| Fact | Grade | Source |
|---|---|---|
| At reset the two ends of a link negotiate, on a narrow width, the widest port width they share. A damaged 20-bit link can run on its lower 10 bits at half rate. | established | Galles 1997, printed p. 35 |
| A port that retries one packet several times without success is shut down and takes no more data until software has read the error state and reset the link. | established | Galles 1997, printed p. 38 |
| The administration block holds the aging and cut-through controls, table access, error and performance state, port protection and shutdown, and scratch registers with a value exchange. | established | Galles 1997, printed p. 38 |
| The exchange stores the new value only if the register holds zero, and returns the old value either way. | established | IRIX 6.5.7 PROM vector library |
| Two extra wires per port distribute a clock through the network; a control register picks the source port. This is the global clock select field of the global parameters. | established for the clock network, inferred for the field | Galles 1997, printed p. 38; [register-map.md](register-map.md#chip-wide-registers-block-0) |
| The Router has no interrupt to a processor: its register table has no interrupt enable, mask or pending field, and IRIX finds its errors by polling every 2 seconds. A Hub's network-interface error interrupt covers only the Hub's end of a link. | inferred | IRIX 6.5.7 router register table and kernel |

Driver workarounds, all from IRIX 6.5.7: routers can drop vector requests or responses under heavy vector traffic, so
software retries; the kernel turns crossbar bypass off while it polls a router, to avoid a router bug that link errors
make worse, leaves it off when it sees excessive errors, when a MetaRouter is present or when a tunable says so; and a
non-debug kernel lets `linkstat` select only the utilisation histogram. The PROM's power-fail link-width workaround is
in [Router parameters](../router/behaviour.md#parameters).

## Sources

| Short name | Full reference |
|---|---|
| Galles 1997 | M. Galles, *Spider: A High-Speed Network Interconnect*, IEEE Micro 17(1), January/February 1997, DOI 10.1109/40.566196. Spider is the SN0 router chip. Page numbers are printed pages (printed p. 36 is PDF p. 3). |
| Prestor's thesis | U. Prestor, *Evaluating the Memory Performance of a ccNUMA System*, thesis, 5 September 2001. |
| 007-3439-002 | SGI, *Origin and Onyx2 Theory of Operations*, 007-3439-002. |
| HMM-408-B | SGI parts catalogue, document HMM-408-B, p. 29 for the Router boards. |
| IP27 PROM manual | SGI, *Origin200/2000 IP27 PROM Technical Reference*, 108-0170-001. |

## Histogram selectors

Each port has a histogram of four buckets. A port selector picks what the buckets count. Prestor's thesis gives these definitions (printed p. 81, PDF p. 82, Table 5.4), in the order link utilisation, DAMQ, age, without selector numbers. The selector numbers come from the public Linux SN header `router.h` (linux-2.5.40, lines 352 to 354: `RPPARM_HISTSEL_AGE` 0, `_UTIL` 1, `_DAMQ` 2).

| Selector | Bucket 0 | Bucket 1 | Bucket 2 | Bucket 3 |
|---|---|---|---|---|
| 0, message age | age 0 to 63 | age 64 to 127 | age 128 to 191 | age 192 to 255 |
| 1, link utilisation | a received micropacket bypassed queued arbitration | a micropacket was received | a micropacket was sent | one tick of a 50 MHz timebase |
| 2, DAMQ virtual channel | no entries occupied | 1 to 7 entries | 8 to 14 entries | 15 entries |

The thesis defines a bypass as a received micropacket that finds its queue empty and
its crossbar output uncontended. These definitions are established by the thesis.

The thesis does not say which event samples message age or DAMQ occupancy, and no other held source does: the IRIX
kernel header marks selectors 0 and 2 as experimental, the kernel selects 1, and only a debug kernel accepts the others.
Those two selectors have defined buckets but an unknown sampling event. A Router register document, or a read of a live
router's histogram under each selector with known traffic, would settle it.

The thesis says that when any bucket overflows all four are divided by two. Software only ever writes zero to the
register, and uses the buckets as ratios against bucket 3, so it depends on neither the rounding nor the effect of a
nonzero write; both are unknown.

## Boards

| Fact | Grade | Source |
|---|---|---|
| Part `030-0841-002` is a Router board ("PCA Origin 2000 Router 8P" in the catalogue); IP27 is the machine it is used with by inference from the catalogue's "for use with IP31" note on the next part. The chip has six ports (Galles 1997; the register map has six port blocks), so "8P" is not a port count. The "8P" marks it as the router of the eight-processor module: the same catalogue page lists the MetaRouter board as "Router 128P", the module midplane is "8P12", and a later guide calls `030-0841-003` an "8P12 router" (HMQ-380-C, "IP31 Compatibility with IP27 Boards"). | established for the part and name, inferred for "8P" | SGI parts catalogue HMM-408-B, p. 29 and its midplane entry 013-1547-003; Origin 2000 hardware guide HMQ-380-C |
| Part `030-0841-003` is the later Router board specified for IP31 machines. | established | SGI parts catalogue HMM-408-B, p. 29 |
| The board's one-wire record name is `ROUTER-IR1`. `hinv -m` prints the hyphen on `030-0841-002`. One capture shows revision G. | established | one `hinv -m` capture of an IP31 Origin 2000 with two `030-0841-002` Routers, comp.sys.sgi.hardware, 4 December 2001 |
| On `030-0841-003` the record reads `ROUTER_IR1`, revisions B, C or D, group `0xff`, capability `0xffffffff`, variety `0xff`. | established | three public rack captures: Origin 2400 (posted 2007-11-08 and 2016-11-20) and Onyx2 (posted 2007-12-03) |

The board's one-wire part holds the fixed-offset board record. IRIX lists it at
`/hw/module/M/slot/rN/router`.

## Module wiring

A module has two router slots, R1 and R2, and four node slots, N1 to N4. Ports 1 to 6 carry the labels A to F. Ports
4 to 6 run inside the midplane, ports 1 to 3 are the external cable connectors (established, IP27 PROM manual section
6.2 and p. 6-1). With two routers (established, Table 6-1, p. 6-3, whose routes fix the ports):

| Router | Port 4 | Port 5 | Port 6 |
|---|---|---|---|
| R1 | N2 | N1 | R2 |
| R2 | N4 | N3 | R1 |

Nothing is on either router's ports 1 to 3 in a single module. With one router and a Star Router, which has no router
chip, R1 reaches N1 on port 5, N2 on port 4 and N3 on port 6, and N4 by a cable from port 3 to the Star Router
(established, Table 6-2, p. 6-4). Cabling between modules is the installer's choice and software discovers it.

The four chip-input pins in status bits 11:8 give the slot: 15 for R1 and 14 for R2
(inferred, [register-map.md](register-map.md#chip-wide-registers-block-0)).

## What is unknown

None of these is used by the PROM or IRIX paths read, unless the line says so. A Router register specification would
settle any of them; the other route named is a capture on a real module.

- What the chip holds in its routing tables after reset (the PROM writes every entry), and what clearing the
  meta-identifier-valid bit does (the PROM only sets it). A read of both after reset, and a routed access with the bit
  clear.
- The reply-source field of a Router's vector reply. No successful completion reads it. A captured vector status.
- The answer to a vector access at an unmapped register address, and which inputs latch the bad-direction bit (the
  kernel prints it as a bad vector). Captured vector status and Router status after each.
- How long a link reset and self-test take to report ready. Software waits 100 microseconds and budgets 1250 for a
  link reset, and polls the self-test ready bit without limit. Timing on a real router.
- Whether an unconnected port reads reset-failed set after a link reset (inferred that it does; the kernel masks its
  checks to ports that were up). A status read with an empty connector.
- Whether reset permits and per-port masks apply to a software link reset, which way round a per-port mask reads (the
  firmware writes are symmetric; [fences](register-map.md#reset-fences-protection-configuration-and-the-per-port-reset-masks)),
  and whether a link reset or a neighbour's self-test disturbs the error counters. A partition reset observed from both
  sides.
- What samples the age and DAMQ histograms, how halving rounds, what a nonzero histogram write does, and whether the
  utilisation timebase runs on a down link. Histogram reads under known traffic.
- The self-test's expected signature. The PROM prints it and compares nothing. A run on a good router.
- The one-wire master with unequal divider phases (software always writes equal ones), and which add-only memory part
  is fitted (software takes the family from the part). The family code read from a board.

## Behaviour checklist

This page holds board facts and the public message-layer facts. Register behaviour is in
[the Router behaviour page](../router/behaviour.md); the register offsets are in [registers.md](registers.md).

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) and [register-map.md](register-map.md#register-map) |
| reset values | [Router reset state](../router/behaviour.md#reset-state) |
| bring-up sequence | [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| interrupts | None toward a processor (inferred, [Links, errors and administration](#links-errors-and-administration)); errors are polled |
| DMA and descriptor formats | Not applicable: messages are one header micropacket and zero or more data micropackets ([Ports, routing and messages](#ports-routing-and-messages)); there are no descriptors or DMA engine |
| byte order | [Router revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Links, errors and administration](#links-errors-and-administration), [Router errors and counters](../router/behaviour.md#errors-and-counters) and the tail-timeout and deadlock timers in [Ports, routing and messages](#ports-routing-and-messages) |
| timing and ordering | [Ports, routing and messages](#ports-routing-and-messages) (ages, virtual channels, credits) and [Histogram selectors](#histogram-selectors) |
| revision differences | [Boards](#boards) (the 002 and 003 board records) and [the production chip revision](register-map.md#register-map) |
| software expectations | [Programming sequence as the PROM performs it](register-map.md#programming-sequence-as-the-prom-performs-it) and [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Histogram selectors](#histogram-selectors) and [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) |
| errata and driver workarounds | [Links, errors and administration](#links-errors-and-administration) and [Router parameters](../router/behaviour.md#parameters) |
| board wiring | [Module wiring](#module-wiring) and [Boards](#boards) |

Checklist: complete

## Cold read

Last read at f8f2591004f0 on 2026-12-28, against this page, the pages it links and QEMU `sgi-origami` 0530deaf1b40
(`hw/misc/sgi-router.c` and the Router manual page). Closed in this pass: static against adaptive routing, the
header's data bits, the exchange condition, the interrupt question, the module's port wiring, what "8P" means and the
IRIX workarounds. Nothing an implementer needs is left to read out of software.

Where the model differs from what is known here, the page is the reference: the status register's revision field reads 1
in the model and 2 on production Routers, and the model has no virtual channels, age, credits or queues. Where the model
had to choose without an answer (a clear meta-identifier-valid bit, unwritten tables, the reply-source field, link reset
and self-test timing, unconnected ports, fences on a link reset, error counters, histogram corners, refused vectors and
the one-wire master's unused settings), no shipped software read here depends on the choice.

Hardware-only gaps are the list in [What is unknown](#what-is-unknown).
