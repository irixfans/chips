# mace_ethernet

The MACE Fast-Ethernet block: MAC control, interrupt status, transmit and receive DMA control, the transmit ring, the receive cluster FIFO, the PHY bus and the station-address filter. Offsets are from the block base (constant BASE). The incoming message queue (`0x80`, `0x88`, and two more rows printed at `0x98`, one probably meant for `0x90`) has no entry, and the transmit diagnostic words (`0xc0` to `0xf8`) have one array entry of unknown meaning: the specification marks them read-only, diagnostic or reserved.

Also known as: O2 Ethernet, MACE Ethernet, MAC110, `ec0`, `meth` (Linux), `mec` (OpenBSD and NetBSD), the O2 onboard 10/100 NIC.

Source: published MACE 2.0 I/O ASIC specification (printed pages 70 to 81, 173, 175, 179 and 181).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [O2 MACE Ethernet: Fast-Ethernet block registers and DMA formats](mace-ethernet.md)
- [What drivers and diagnostics settle](driver-questions.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset](mace-ethernet.md#reset) |
| bring-up sequence | [Bring-up sequence](mace-ethernet.md#bring-up-sequence) |
| interrupts | [Interrupt status](mace-ethernet.md#interrupt-status), [Interrupt delay](mace-ethernet.md#interrupt-delay), [Diagnostic interrupt request](mace-ethernet.md#diagnostic-interrupt-request-and-transmit-status-vector) |
| DMA and descriptor formats | [Transmit ring](mace-ethernet.md#transmit-ring), [Transmit command and pointers](mace-ethernet.md#transmit-command-and-pointers), [Receive clusters and FIFO](mace-ethernet.md#receive-clusters-and-fifo), [Receive packets, buckets and status](mace-ethernet.md#receive-packets-buckets-and-status) |
| byte order | [Byte order](mace-ethernet.md#byte-order), [Address filter](mace-ethernet.md#address-filter) |
| error behaviour | [Error behaviour](mace-ethernet.md#error-behaviour) |
| timing and ordering | [Interrupt delay](mace-ethernet.md#interrupt-delay), [PHY bus](mace-ethernet.md#phy-bus), [Diagnostic interrupt request](mace-ethernet.md#diagnostic-interrupt-request-and-transmit-status-vector) (packet ordering rules) |
| revision differences | [Revision differences](mace-ethernet.md#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](mace-ethernet.md#software-expectations), [Bring-up sequence](mace-ethernet.md#bring-up-sequence) |
| pixel formats and arithmetic | Not applicable: the block moves Ethernet frames and has no pixel or texel data |
| algorithms | [Address filter](mace-ethernet.md#address-filter) (multicast CRC hash rule, MACE 2.0 printed page 77), [Receive checksum](mace-ethernet.md#receive-checksum) |
| errata and driver workarounds | [Errata and driver workarounds](mace-ethernet.md#errata-and-driver-workarounds) |
| board wiring | [Board wiring](mace-ethernet.md#board-wiring) |

Checklist: complete

## Cold read

Last read at 0271f6f852f9 on 2026-12-28, against QEMU `sgi-origami` 9cdc774dee56 (`hw/net/sgi-mace-eth.c` and the MACE Ethernet manual
page). This page and its two linked pages are enough to implement or review the block, apart from the gaps below.

Where the model differs from what the page supports (the first two fail the shipped standalone diagnostic):

- Reads of 32 bits at `0x0c`, `0x1c`, `0x6c` and the cluster FIFO port at `0x104`, and of single bytes at `0x45`
  and `0x47`, are refused and read 0.
- The transmit status length leaves out the check sequence, so it does not equal the looped frame's receive
  length.
- Short packets are not padded to the minimum length.
- On the `o2` machine a frame arriving with no cluster queued is held back instead of raising underflow at once,
  to pace a host that delivers faster than a wire.
- Receive FIFO overflow (bit 7) is never raised; collisions, deferral, carrier and receive errors are never
  reported, and the backoff seed is ignored.
- Frames above 1514 bytes before the check sequence are dropped, a FIFO push when full is ignored, and a FIFO
  read with receive DMA on returns 0.
- After a fatal stop, restarting needs a sequence of writes the model chose.
- A write to `0x58` with bits 63:32 set is ignored.
- A multicast frame joins a shared cluster only with four or more clusters queued and room for a full-size frame.
- Transmit is held while the link is down.
- MDIO operations take 1 microsecond, and the `o2` machine fits an ICS1890 where the boards carry a DP83840A.

Hardware-only gaps, each settled only by a later specification or erratum:

- Interrupts: what else gates bit 0; whether a clear transmit enable masks bits 0 to 2 or only holds the line;
  when underflow is raised and whether it returns; bit 30 with receive DMA on; whether the core reset stops link
  scanning.
- Reset: whether the core-reset pulse clears DMA control, the delay and the address registers; FIFO contents and
  generation bits; the address registers' reset values.
- Transmit: whether an abort stops DMA with bit 23 clear; the retry count of a forced collision; a malformed
  descriptor; a write pointer past the ring; transmit with no link; a live ring-size change.
- Receive: whether the delay restarts on each packet; the close rules of a gathered cluster; oversize frames; a
  failed write; a full or running FIFO accessed by software; the flags a secondary-address or all-multicast match
  sets.
- Access: bits 63:32 of a write, narrow accesses software does not make, the words at `0x80` to `0x98`, the
  contents of `0xc0` to `0xf8` during transmit, and MDIO duration.
