/* generated from devices/mace_uart/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 1076fde432b9bfabf396c6c66d485fb601d8978845eaac8ab6f687d7d4d4668e */
/* O2 MACE external 16550-compatible serial port (TI TL16PIR552 UART) */
/* Names are MACE_UART_*; name source: ours (A register carries name_source
 * public when its own name is the spelling a public document prints: the NetBSD
 * sgimips MACE headers, the Linux ip32 mace.h, the Linux rtc-ds1685 header or a
 * specification register name. Field, enum and constant names are our
 * descriptive spellings, from the specification text unless an item says
 * otherwise.). */
#ifndef HW_MACE_UART_REGS_H
#define HW_MACE_UART_REGS_H

#include "hw/core/registerfields.h"

REG8(MACE_UART_DATA, 0x0) /* established */

REG8(MACE_UART_IER, 0x100) /* established */
#define MACE_UART_IER_RESET 0x0u /* established */
FIELD(MACE_UART_IER, MODEM_STATUS, 3, 1) /* established */
FIELD(MACE_UART_IER, LINE_STATUS, 2, 1) /* established */
FIELD(MACE_UART_IER, TX_EMPTY, 1, 1) /* established */
FIELD(MACE_UART_IER, RX_DATA, 0, 1) /* established */

REG8(MACE_UART_IIR, 0x200) /* established */
#define MACE_UART_IIR_RESET 0x1u /* established */
FIELD(MACE_UART_IIR, FIFOS_ENABLED, 6, 2) /* established */
FIELD(MACE_UART_IIR, ID, 1, 3) /* established */
FIELD(MACE_UART_IIR, NO_INTERRUPT, 0, 1) /* established */

REG8(MACE_UART_LCR, 0x300) /* established */
#define MACE_UART_LCR_RESET 0x0u /* established */
FIELD(MACE_UART_LCR, DLAB, 7, 1) /* established */
FIELD(MACE_UART_LCR, SET_BREAK, 6, 1) /* established */
FIELD(MACE_UART_LCR, STICK_PARITY, 5, 1) /* established */
FIELD(MACE_UART_LCR, EVEN_PARITY, 4, 1) /* established */
FIELD(MACE_UART_LCR, PARITY_ENABLE, 3, 1) /* established */
FIELD(MACE_UART_LCR, STOP_BITS, 2, 1) /* established */
FIELD(MACE_UART_LCR, WORD_LENGTH, 0, 2) /* established */

REG8(MACE_UART_MCR, 0x400) /* established */
#define MACE_UART_MCR_RESET 0x0u /* established */
FIELD(MACE_UART_MCR, AUTOFLOW, 5, 1) /* established */
FIELD(MACE_UART_MCR, LOOPBACK, 4, 1) /* established */
FIELD(MACE_UART_MCR, EXT_INT_ENABLE, 3, 1) /* established */
FIELD(MACE_UART_MCR, OUT1, 2, 1) /* established */
FIELD(MACE_UART_MCR, RTS, 1, 1) /* established */
FIELD(MACE_UART_MCR, DTR, 0, 1) /* established */

REG8(MACE_UART_LSR, 0x500) /* established */
#define MACE_UART_LSR_RESET 0x60u /* established */
FIELD(MACE_UART_LSR, FIFO_ERROR, 7, 1) /* established */
FIELD(MACE_UART_LSR, TX_EMPTY, 6, 1) /* established */
FIELD(MACE_UART_LSR, TX_HOLDING_EMPTY, 5, 1) /* established */
FIELD(MACE_UART_LSR, BREAK_RECEIVED, 4, 1) /* established */
FIELD(MACE_UART_LSR, FRAMING_ERROR, 3, 1) /* established */
FIELD(MACE_UART_LSR, PARITY_ERROR, 2, 1) /* established */
FIELD(MACE_UART_LSR, OVERRUN, 1, 1) /* established */
FIELD(MACE_UART_LSR, DATA_READY, 0, 1) /* established */

REG8(MACE_UART_MSR, 0x600) /* established */
FIELD(MACE_UART_MSR, DCD, 7, 1) /* established */
FIELD(MACE_UART_MSR, RI, 6, 1) /* established */
FIELD(MACE_UART_MSR, DSR, 5, 1) /* established */
FIELD(MACE_UART_MSR, CTS, 4, 1) /* established */
FIELD(MACE_UART_MSR, DELTA_DCD, 3, 1) /* established */
FIELD(MACE_UART_MSR, RING_TRAILING_EDGE, 2, 1) /* established */
FIELD(MACE_UART_MSR, DELTA_DSR, 1, 1) /* established */
FIELD(MACE_UART_MSR, DELTA_CTS, 0, 1) /* established */

REG8(MACE_UART_SCRATCH, 0x700) /* established */

REG8(MACE_UART_DLL, 0x0) /* established */

REG8(MACE_UART_DLM, 0x100) /* established */

REG8(MACE_UART_PRESCALER, 0x700) /* established */
FIELD(MACE_UART_PRESCALER, DIVIDE, 0, 6) /* established */

REG8(MACE_UART_FCR, 0x200) /* established */
#define MACE_UART_FCR_RESET 0x0u /* established */
FIELD(MACE_UART_FCR, RX_TRIGGER, 6, 2) /* established */
FIELD(MACE_UART_FCR, DMA_MODE, 3, 1) /* established */
FIELD(MACE_UART_FCR, TX_RESET, 2, 1) /* established */
FIELD(MACE_UART_FCR, RX_RESET, 1, 1) /* established */
FIELD(MACE_UART_FCR, ENABLE, 0, 1) /* established */

#define MACE_UART_FIFO_DEPTH 0x10u /* established */
#define MACE_UART_REG_STRIDE 0x100u /* established */
#define MACE_UART_SERIAL_A_BASE 0x1f390000u /* established */
#define MACE_UART_SERIAL_B_BASE 0x1f398000u /* established */

#endif /* HW_MACE_UART_REGS_H */
