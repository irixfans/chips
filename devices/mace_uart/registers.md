<!-- generated from devices/mace_uart/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 1076fde432b9bfabf396c6c66d485fb601d8978845eaac8ab6f687d7d4d4668e -->

# O2 MACE external 16550-compatible serial port (TI TL16PIR552 UART)

One external serial port of the MACE chip, a 16550-compatible UART. Offsets are from each port's base (the SERIAL_A_BASE and SERIAL_B_BASE constants here). The registers are those of the UART channels of the TI TL16PIR552PH. Each is one byte; DLAB (line control bit 7) swaps in the divisor latches and the prescaler, and the identification register shares its slot with the write-only FIFO control register.

Unit `mace_uart`, macro prefix `MACE_UART`.
Default source: TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| fcr | byte | Write side of the identification register's slot. |
| dlab | byte | Registers selected while line control bit 7 (DLAB) is set. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `data` | 0x0 | rw | 8 |  |  | unknown | established | TI TL16PIR552PH data sheet, SLLS222A, p. 25 to 27 |
| `ier` | 0x100 | rw | 8 |  |  | 0x0 (TI TL16PIR552PH data sheet, SLLS222A, p. 25, table 2) | established | TI TL16PIR552PH data sheet, SLLS222A, p. 27 |
| `iir` | 0x200 | r | 8 |  |  | 0x1 (TI TL16PIR552PH data sheet, SLLS222A, p. 25, table 2) | established | TI TL16PIR552PH data sheet, SLLS222A, p. 27 to 28 |
| `lcr` | 0x300 | rw | 8 |  |  | 0x0 (TI TL16PIR552PH data sheet, SLLS222A, p. 25, table 2) | established | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 |
| `mcr` | 0x400 | rw | 8 |  |  | 0x0 (TI TL16PIR552PH data sheet, SLLS222A, p. 25, table 2) | established | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 |
| `lsr` | 0x500 | r | 8 |  |  | 0x60 (TI TL16PIR552PH data sheet, SLLS222A, p. 25, table 2) | established | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 |
| `msr` | 0x600 | r | 8 |  |  | unknown | established | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 |
| `scratch` | 0x700 | rw | 8 |  |  | unknown | established | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 33 |
| `dll` | 0x0 | rw | 8 |  | dlab | unknown | established | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 34 |
| `dlm` | 0x100 | rw | 8 |  | dlab | unknown | established | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 34 |
| `prescaler` | 0x700 | unknown | 8 |  | dlab | unknown | established | TI TL16PIR552PH data sheet, SLLS222A, p. 33 to 34; MACE 2.0 specification table 55, p. 126 |
| `fcr` | 0x200 | w | 8 |  | fcr | 0x0 (TI TL16PIR552PH data sheet, SLLS222A, p. 25, table 2) | established | TI TL16PIR552PH data sheet, SLLS222A, p. 28 to 29 |

### Register `data`

Read: receiver buffer (the receive FIFO). Write: transmitter holding register (the transmit FIFO).

### Register `ier`

Interrupt enable.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `modem_status` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 | modem status |
| 2 | `line_status` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 | receiver line status |
| 1 | `tx_empty` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 | transmitter holding register empty |
| 0 | `rx_data` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 | received data available, and FIFO character time-out |

### Register `iir`

Interrupt identification, read only. Priority: line status (0x06), received data (0x04) or character time-out (0x0c, no FIFO activity for four character times with data waiting), transmitter empty (0x02), modem status (0x00). Bit 0 set means nothing is pending.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `fifos_enabled` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 to 28 | both set while FCR bit 0 is set |
| 3:1 | `id` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 to 28 | interrupt identification code |
| 0 | `no_interrupt` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 27 to 28 | 0 while an interrupt is pending |

### Register `lcr`

Line control.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `dlab` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | selects the divisor latches and prescaler |
| 6 | `set_break` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | holds the output at spacing |
| 5 | `stick_parity` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | with parity enabled, forces the parity bit to the inverse of even_parity |
| 4 | `even_parity` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | even parity |
| 3 | `parity_enable` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | generate and check parity |
| 2 | `stop_bits` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | 1 selects two stop bits, one and a half for 5-bit characters |
| 1:0 | `word_length` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 | 0 to 3 for 5 to 8 data bits |

### Register `mcr`

Modem control. Master reset clears every bit; bits 6 and 7 read 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `autoflow` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 | auto-CTS, plus auto-RTS when rts is set |
| 4 | `loopback` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 | local loopback: DTR, RTS, OUT1, OUT2 feed the DSR, CTS, RI, DCD status bits |
| 3 | `ext_int_enable` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 | enables the part's serial interrupt output (OUT2) |
| 2 | `out1` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 | no effect on pins; reads back as ring indicator in loopback |
| 1 | `rts` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 | drives RTS active |
| 0 | `dtr` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 | drives DTR active |

### Register `lsr`

Line status, read. Reading clears the overrun, parity, framing and break bits.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `fifo_error` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | FIFO mode: the receive FIFO holds a byte with a parity, framing or break error |
| 6 | `tx_empty` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | holding and shift registers both empty |
| 5 | `tx_holding_empty` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | transmit holding register or FIFO empty |
| 4 | `break_received` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | line held spacing for a whole character; one zero byte enters the FIFO |
| 3 | `framing_error` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | for the byte at the head of the FIFO |
| 2 | `parity_error` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | for the byte at the head of the FIFO |
| 1 | `overrun` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | a byte was lost |
| 0 | `data_ready` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 | a received byte is waiting |

### Register `msr`

Modem status. Bits 4 to 7 are the inverted input pins; bits 0 to 3 record changes and clear on read.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `dcd` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | carrier detect |
| 6 | `ri` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | ring indicator |
| 5 | `dsr` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | data set ready |
| 4 | `cts` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | clear to send |
| 3 | `delta_dcd` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | DCD changed |
| 2 | `ring_trailing_edge` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | RI went from low to high at the pin |
| 1 | `delta_dsr` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | DSR changed |
| 0 | `delta_cts` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 | CTS changed |

### Register `scratch`

Scratch byte while DLAB is clear. Master reset does not change it.

### Register `dll`

Divisor latch, low byte. Baud rate is the prescaled clock / (16 x divisor). Master reset does not change it.

### Register `dlm`

Divisor latch, high byte.

### Register `prescaler`

Clock prescaler and infrared select, at the scratch offset while DLAB is set. Software writes it; no shipped software reads it, and the MACE table types it read only, so read-back is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `divide` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 33 to 34; MACE 2.0 specification table 55, p. 126 | 22 MHz is divided by value/2; 0 stops the clock, 1 to 3 divide by 1 |

### Register `fcr`

FIFO control, write only. The other bits are not programmed unless bit 0 is written as 1; changing bit 0 clears the FIFOs.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `rx_trigger` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 28 to 29 | receive interrupt level: 0, 1, 2, 3 for 1, 4, 8, 14 bytes |
| 3 | `dma_mode` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 28 to 29 | RXRDY and TXRDY pin signalling mode |
| 2 | `tx_reset` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 28 to 29 | clears the transmit FIFO; self-clearing |
| 1 | `rx_reset` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 28 to 29 | clears the receive FIFO; self-clearing |
| 0 | `enable` | established |  | TI TL16PIR552PH data sheet, SLLS222A, p. 28 to 29 | enables both FIFOs |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `FIFO_DEPTH` | 0x10 | established | published MACE 2.0 I/O ASIC specification, section 1.1 | bytes in each transmit and receive FIFO |
| `REG_STRIDE` | 0x100 | established | published MACE 2.0 I/O ASIC specification, table 68, p. 133 | each external 8-bit register occupies a 256-byte slice |
| `SERIAL_A_BASE` | 0x1f390000 | established | published MACE 2.0 I/O ASIC specification, table 68, p. 133 | serial port COM 1, at the ISA base plus 0x10000 |
| `SERIAL_B_BASE` | 0x1f398000 | established | published MACE 2.0 I/O ASIC specification, table 68, p. 133 | serial port COM 2, at the ISA base plus 0x18000 |
