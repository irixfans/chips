# L3 system controller (a console host, not a controller)

Mode: no-spec. The "L3" is the third level of SGI's system-controller naming. In the shipped Origin 3000 and Altix
products it is a PC that runs SGI's controller software, so it has no firmware, registers or boards of its own. This
page records that and how the L3 reaches the controllers. Grades follow [AGENTS.md](../../AGENTS.md).

Also called and searched as: L3, L3 controller, SGIconsole, system console, console host, `snxsc_l3`, `libsnxsc`, `l2cmd`, `l2term`,
`l2find`, software L2, L2 emulator, `sgil1`.

Sources: SGI, *SGIconsole Hardware Connectivity Guide*, 007-4340-003, printed pp. 1 to 7 (cited as read); *SGI L1 and
L2 Controller Software User's Guide* 007-3938-005 p. 8; *SGI Altix 3000 User's Guide* 007-4579-001 p. 71; Linux v2.5.0 `include/asm-ia64/sn/ksys/l1.h`; Linux v5.3 single files listed in [../l1/host-link.md](../l1/host-link.md); sysco
[`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md) and [`references/irix-files.md`](https://github.com/jamesbraid/sysco/blob/main/references/irix-files.md) for the held software. The wire format is read from SGI's Altix ICE 3.23 i386 Linux `l2cmd` (package `snxsc_firmware` 1.60.4, unstripped; addresses below are in `l2cmd` unless marked), the `l2cmd` man page and the `l2` program of `snxsc_l3` 1.62.0 (`snxsc_l3-1.62.0-1.i386.rpm` of SGI's Internal Support Tools 3.24 disc, SHA-256 `5c2f1a6e1e38...`). The `l2cmd` of `snxsc_l3` 1.62.0 has the same code and data as the ICE 3.23 one (12 bytes differ, all outside the loaded sections).

## What the sources say

| Fact | Grade and source |
|---|---|
| The address field in every controller message has a type nibble: 0 L1, 1 L2, 2 L3, 3 attached C-brick, 4 attached I/O brick. The header's comment says the target "could actually be L2, L3, not just L1". | established that the field and its type values exist (public Linux `l1.h`); established that IRIX sends to types 0 and 4 from the kernel ([L1 request codes](../l1/README.md#request-codes-sent-to-the-brick-controller-ip35-l1_commando)) and to type 1 from `l2cmd` (sysco [`host-tool-options.md`](https://github.com/jamesbraid/sysco/blob/main/software/userland/host-tool-options.md)); no code in the header, in `l1.c` or in the Linux v5.3 files sends to type 2. SGI's host tools use type 2 as their own sender address, `0x2ffff000` (see [addresses](#sender-addresses)) |
| SGI calls the host that runs `l2`, `l2term` and `l2find` "the L3": the `l2term` and `l2find` man pages speak of "the L3 controller" and of "a software L2 running on the L3". | established (`snxsc_l3` 1.62.0 man pages) |
| The product that plays the L3 is the SGIconsole (007-4340-003 never says "L3"; the pairing is sysco's): a host system that manages servers with MSCs, MMSCs, L1s and L2s. With an L2 present it connects to the L2's dedicated Ethernet subnet by one cable and reaches every L2 and, through them, every L1. With only L1s it uses one serial cable to the L1 (Origin 300 and 350 without a NUMAlink module, Altix 350, Onyx 300 and 350 without a NUMAlink module, Origin 3200 without L2). | established for what the SGIconsole connects to (007-4340-003 pp. 3 to 5); inferred for calling it the L3 |
| The guides use "system console" for the same role: an SGIconsole or a dumb terminal on an L2 or L1 console port. The firmware is updated from the console (`flashsc --l2 <ip>`, run on the SGIconsole). | established (007-3938-005 p. 8; 007-4579-001 p. 71) |
| SGIconsole 2.1 manages up to 64 serial-connected systems and 19 Ethernet-connected ones, and is advised for at most 64 partitions. Serial port servers and Ethernet hubs expand the connections. | established (007-4340-003 p. 7) |
| The software is a set of host programs: `l2` (the software L2), `l2cmd`, `l2term`, `l2find`, `l2gui`, `l2part`, `cfg_dump` and others under `/stand/sysco/bin`, and `libsnxsc` (package `snxsc_l3` 1.62.0), plus the `sgil1` USB driver source on the same disc and `flashsc`, which reflashes the controllers. | established (the package's file list; sysco [`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md)) |

## How the L3 reaches the controllers

- **To an L2:** Ethernet, to the daemon's TCP ports (sysco [`software/firmware/l2/daemon.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/daemon.md) lists 9001, 9002, 9004, 8000
  and 8002 plus a per-copy bias); established there for the L2 side. The sockets carry [the messages below](#messages-between-a-console-host-and-an-l2), with the L2's own
  router packet, sysco [`router-packet.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/router-packet.md). The same daemon accepts L1s over the network, so the packet layout is the
  one the L1 firmware uses for its `RouteIRouter` task; inferred.
- **To an L1 with no L2:** the L3 runs the software L2, `/stand/sysco/bin/l2`, and `l2cmd` and `l2term` connect to it (established, `l2term` man page). The L1 is reached by USB through the `sgil1` driver (the L1's USB-B port) or an RS-232 console cable (the manual names only the serial cable; the USB route is from sysco). The L1's USB
  side delivers router packets (sysco [`usb-descriptors-routing.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/usb-descriptors-routing.md)); established on the L1 side.
- **Through the node:** not at all. A node's kernel and PROM never talk to an L3; they talk to the L1 over the UART
  ([../l1/host-link.md](../l1/host-link.md)).

## Messages between a console host and an L2

Read from `l2cmd` (ICE 3.23 and `snxsc_l3` 1.62.0); that other releases match is inferred.

**Ports.** `sn1SCInit` (`0x804a624`) connects to 8000, or 8002 after `sn1SCUseQuiet`; `sn1SCInitL2App` (`0x804a668`) to 9002 or 9004. A port bias is added to each. Established.

**Frame** (`RouterLoadOutput` `0x805729c`, `RouterInput` `0x8056218`). Every message is an 8-byte header and then the payload. Established.

| Bytes | Content |
|---|---|
| 0 to 1 | code, big-endian |
| 2 | message type: `0x10` request, `0x20` reliable request, `0x40` response, `0x80` event, `0x11` and `0x12` disconnect and its reply, `0x14`, `0x18` and `0x21` configuration exchange, `0x24` ping; before the connection is accepted, `0x01`, `0x02`, `0x04`, `0x08` and `0x22` (below) |
| 3 | sequence number on requests and responses |
| 4 | bit 7: the payload is compressed |
| 5 to 7 | payload length, big-endian |

**Payload** (`RouterPack` `0x80577a8`). A list of arguments, each a big-endian word `(type << 24) | length` followed by its bytes. Type 1 is data, padded to 4 bytes; type 0 is a 4-byte integer, copied without byte swapping. Established.

**Compression** (`BuffUncompress` `0x805a010`). The compressed payload starts with the original length, 4 bytes big-endian. In the stream that follows, `0xfe n b` means `n` copies of `b`, `0xfd hi lo b` means a 16-bit count of `b`, and any other byte is itself. `RouterPack` compresses only when bit 31 of the second configuration word (below) is set and the result is smaller; `RouterUnpack` decompresses only when that bit and header byte 4 bit 7 are both set. Established.

**Configuration** (`RouterProcessConfigInit` `0x8056bf8`, `...Request` `0x8056d7c`, `...Response` `0x8056f28`). Each of the three messages carries one data argument of two words. The server starts: `l2` sends `0x14` to a client with bit `0x4000` set in its connection flags (`RouterConfigure` `0x807af28` in `l2`), with the words 2 and `0x80000000`. The receiver of `0x14` answers `0x18` and the receiver of `0x18` answers `0x21`, each sending the data back unchanged; `l2cmd` never sends `0x14` itself. The handlers in both `l2` and `l2cmd` build each word from its bytes 1 to 3 and drop byte 0, and these handlers are the only writers of the stored record, so bit 31 is never set and compression never turns on between these two programs. The first word is compared as part of the record and not otherwise used. Established for both programs; what an L2's own firmware sends is not read here.

The connect call does not return without this exchange. After the accept, `IRouterConnectL3` (`0x804e7f0`) waits in 500 ms slices until it holds both the record from `0x14` and the one from `0x21`, so a server has to send `0x14` and then answer the client's `0x18` with `0x21`. Established for the test; that socket input is processed during the slices is inferred.

**Opening a connection** (`RouterGetConRequest` `0x805950c`). The L2 speaks first, with code 2. Established for what the client accepts and sends.

1. If the L2 wants a password it sends type `0x01`. The client answers type `0x02` with one data argument, the password as a NUL-terminated string (`RouterGetPassword` `0x8059c10`).
2. The L2 accepts with type `0x04`: one data argument holding three NUL-terminated strings and optionally 4 more bytes. The client copies them into its connection record and compares none of them. Type `0x22` is a refusal.
3. The client answers type `0x08` (`RouterProcessAccept` `0x8059648`): a data argument with a flags word and a group count, then one with its program name, user name, full name and 4-byte IP address, then a group bitmap if it has one.

**Router packets** (`IRouterForwardPacket` `0x8052000`, `IRouterPacketFromRouter` `0x8052288`) travel as type `0x80`, code 0. The first argument is the data string `IR`; each further argument is one whole packet segment, its 16-byte in-memory record followed by the wire bytes, with the header fields big-endian. The receiver rebuilds the list and ignores other events. Established. The 16-byte record and the packet header after it are laid out in sysco [`router-packet.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/router-packet.md) (read there from the L2's own library).

### Requests, replies, errors and time-outs

Offsets are from the start of a segment (wire bytes start at `+0x10`). All established from `l2cmd`.

- **Matching.** A reply is a packet with class byte `+0x16` = 1. Its sequence number (`+0x14`, with `+0x21` as the high byte when byte `+0x12` is not 0) must equal the request's; a reply that does not match is logged and dropped, and the client keeps waiting (`sn1SCCmd` `0x804b34c`). Replies that arrive before the client is waiting are queued, up to 100 (`rtr_event` `0x804f568`).
- **Reply text.** `sn1SCTextCmd` (`0x804b7e0`) prints the reply's string arguments in order, adding a newline to any that lacks one.
- **Status.** Byte `+0x13` of the reply is the status. 0 is success. A value `n` becomes the library error `-(600 + n)`, printed as `Command response ERROR:` and the library's text for that number: 1 bad packet type, 2 bad task ID, 8 no receiver for packet, 9 no device to read/write, 10 attempt to send to full queue. These are the router error numbers the L1 puts in the same byte (sysco [`power-reset-cbrick.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/power-reset-cbrick.md)).
- **Local errors** are printed as `Command ERROR:`. -620 is "timeout waiting for packet" and -303 "Connection lost".
- **Exit status.** `l2cmd` returns the library code of its last command from `main`, so the shell sees its low byte; 0 is success.
- **Time-outs.** A reply is awaited for 30 seconds by default; `--timeout <seconds>` changes it (value at `0x8060bf8`). Each dropped mismatched reply restarts the wait. `l2find` waits 1 second for discovery answers (its man page).
- **`reboot`.** A command whose text contains `reboot` is sent and not waited for.
- **Order.** One command is outstanding at a time in `l2cmd`'s single-target path; several commands separated by `;` are sent one after another (`main` `0x8049608`).

### Sender addresses

A packet's wire header carries the destination address word and then the sender's (segment offsets `+0x18` and `+0x1c`). `sn1SCInit` sets the sender to `0x2ffff000`, type 2; `sn1SCInitL2App` sets `0x1ffff000` plus a 5-bit number, type 1. IRIX 6.5.30 `l1cmd` and `l2cmd` load `0x2ffff000` too (at `0x100079f8`). So type 2 names the command-line program on a console host or node, not a controller box. Established for these programs.

The L1 1.44.0 receivers for a destination that is not local agree. The compute-brick one (`0xffe2eb60`) sends types 1 and 2 down the same path (sysco [`power-reset-cbrick.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/power-reset-cbrick.md)). The I/O-brick one (`0xffe2edfc`, first package of the image) singles out types 1, 3 and 6 and passes 2, like the rest, to the general forwarding routines (`0xffe2ea3c` for requests, `0xffe2eadc` otherwise). Established; neither takes type 2 as its own address. Other controller firmware releases were not read for this.

### Direct serial line to an L1

With no L2, `l1d_open` (`0x804db48`) writes `0x0d`, waits 2 seconds, writes `0x18` and reads until `0x18` comes back, then exchanges PPP-framed router packets. Reading `0xff 0xfb` (telnet negotiation) instead is reported as a wrong terminal-server port. Established.

## What a model needs

Nothing, to boot a guest: no model of an L3 exists or is needed. An L3 matters only when a modelled L1 or L2 must answer software from a console host. A modelled L2 then has to speak [the frame](#messages-between-a-console-host-and-an-l2), open the connection, complete the configuration exchange and put class, sequence number and status in its replies as above. The `l2cmd` program is not only console-host software: IRIX ships it as `/usr/sbin/l2cmd`, so it can also run on a modelled node (sysco [`host-tool-options.md`](https://github.com/jamesbraid/sysco/blob/main/software/userland/host-tool-options.md)). The reading in the sysco repository ([`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md), the L3 row: a PC that runs controller software, no firmware) stands.

## Open

- What an SGIconsole disc installs beyond `snxsc_l3` is **unknown**: no SGIconsole product disc is held. The disc would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the page states the L3 is a PC running SGI controller software and "has no firmware, registers or boards of its own" |
| reset values | Not applicable: the L3 is a host PC, not a device with reset state |
| bring-up sequence | [Opening a connection and the configuration exchange](#messages-between-a-console-host-and-an-l2) and [direct serial line](#direct-serial-line-to-an-l1) |
| interrupts | Not applicable: a node never talks to an L3 ([how the L3 reaches the controllers](#how-the-l3-reaches-the-controllers): "through the node: not at all") |
| DMA and descriptor formats | [Messages between a console host and an L2](#messages-between-a-console-host-and-an-l2); the address field's type nibble is in [what the sources say](#what-the-sources-say) |
| byte order | Established: `l2cmd` keeps a two-bit byte-order field in bits 1:0 of byte 6 of each segment's 16-byte record: 1 means network (big-endian) order and 2 little-endian host order (`IRouterInit` `0x8050b48` picks the host's value; `IRouterForwardPacket` converts to 1 before sending), and `IRouterSetFrameByteOrder` converts the header halfword at +0x10, the words at +0x18 and +0x1c and the halfword at +0x22. The L1 packet fields are big-endian, see [L1 message body](../l1/host-link.md#message-body). The configuration words lose their top byte ([messages](#messages-between-a-console-host-and-an-l2)) |
| error behaviour | [Requests, replies, errors and time-outs](#requests-replies-errors-and-time-outs); type `0x22` refuses a connection |
| timing and ordering | [Requests, replies, errors and time-outs](#requests-replies-errors-and-time-outs) (30 s reply wait, sequence matching, early-reply queue); the L2 speaks first on a new connection |
| revision differences | [What the sources say](#what-the-sources-say) (SGIconsole 2.1 limits); `l2cmd` is the same code in ICE 3.23 (`snxsc_firmware` 1.60.4) and `snxsc_l3` 1.62.0 ([sources](#l3-system-controller-a-console-host-not-a-controller)) |
| software expectations | [What a model needs](#what-a-model-needs) and [requests, replies, errors and time-outs](#requests-replies-errors-and-time-outs) |
| pixel formats and arithmetic | Not applicable: a console host with no pixel data |
| algorithms | [Payload compression](#messages-between-a-console-host-and-an-l2) (run-length); serial lines use PPP framing ([direct serial line](#direct-serial-line-to-an-l1)) |
| errata and driver workarounds | The top byte of each configuration word is lost, which disables compression ([messages](#messages-between-a-console-host-and-an-l2)); `l2cmd` does not wait after a `reboot` command and drops mismatched replies ([replies](#requests-replies-errors-and-time-outs)); the direct serial path reports a telnet-mode terminal server ([direct serial line](#direct-serial-line-to-an-l1)). No erratum list or release note for the L3 software is held |
| board wiring | [How the L3 reaches the controllers](#how-the-l3-reaches-the-controllers) (Ethernet to the L2 subnet, USB or RS-232 to an L1) |

Checklist: complete

## Cold read

Last read at 54d3e83268d9 on 2026-12-28, with no QEMU model to compare (none exists for an L3). Read as an implementer of a modelled L2 that a
console host talks to. Closed in this pass: the configuration exchange and why the connect waits for it, reply matching, status codes, time-outs,
client workarounds, the `snxsc_l3` 1.62.0 programs, and the L1's handling of address type 2. No hardware-only gap and no model approximation.
One gap remains that needs media, not hardware: what an SGIconsole product disc installs beyond `snxsc_l3` ([open](#open)).
