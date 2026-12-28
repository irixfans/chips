/* generated from devices/mace_uart/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 1076fde432b9bfabf396c6c66d485fb601d8978845eaac8ab6f687d7d4d4668e */
/* O2 MACE external 16550-compatible serial port (TI TL16PIR552 UART) */
#ifndef MACE_UART_GEN_H
#define MACE_UART_GEN_H

#include <stdint.h>


/*
 * Read: receiver buffer (the receive FIFO). Write: transmitter holding register
 * (the transmit FIFO).
 */
/* data: rw8, reset unknown; TI TL16PIR552PH data sheet, SLLS222A, p. 25 to 27
 */
#define MACE_UART_DATA_OFFSET                        0x0u /* established */

/*
 * Interrupt enable.
 */
/* ier: rw8, reset 0x0; TI TL16PIR552PH data sheet, SLLS222A, p. 27 */
#define MACE_UART_IER_OFFSET                         0x100u /* established */
#define MACE_UART_IER_MODEM_STATUS_SHIFT             3 /* established */
#define MACE_UART_IER_MODEM_STATUS_MASK              0x1u
#define MACE_UART_IER_MODEM_STATUS_INPLACE (MACE_UART_IER_MODEM_STATUS_MASK << MACE_UART_IER_MODEM_STATUS_SHIFT)
#define MACE_UART_IER_LINE_STATUS_SHIFT              2 /* established */
#define MACE_UART_IER_LINE_STATUS_MASK               0x1u
#define MACE_UART_IER_LINE_STATUS_INPLACE (MACE_UART_IER_LINE_STATUS_MASK << MACE_UART_IER_LINE_STATUS_SHIFT)
#define MACE_UART_IER_TX_EMPTY_SHIFT                 1 /* established */
#define MACE_UART_IER_TX_EMPTY_MASK                  0x1u
#define MACE_UART_IER_TX_EMPTY_INPLACE (MACE_UART_IER_TX_EMPTY_MASK << MACE_UART_IER_TX_EMPTY_SHIFT)
#define MACE_UART_IER_RX_DATA_SHIFT                  0 /* established */
#define MACE_UART_IER_RX_DATA_MASK                   0x1u
#define MACE_UART_IER_RX_DATA_INPLACE (MACE_UART_IER_RX_DATA_MASK << MACE_UART_IER_RX_DATA_SHIFT)

/*
 * Interrupt identification, read only. Priority: line status (0x06), received
 * data (0x04) or character time-out (0x0c, no FIFO activity for four character
 * times with data waiting), transmitter empty (0x02), modem status (0x00). Bit
 * 0 set means nothing is pending.
 */
/* iir: r8, reset 0x1; TI TL16PIR552PH data sheet, SLLS222A, p. 27 to 28 */
#define MACE_UART_IIR_OFFSET                         0x200u /* established */
#define MACE_UART_IIR_FIFOS_ENABLED_SHIFT            6 /* established */
#define MACE_UART_IIR_FIFOS_ENABLED_MASK             0x3u
#define MACE_UART_IIR_FIFOS_ENABLED_INPLACE (MACE_UART_IIR_FIFOS_ENABLED_MASK << MACE_UART_IIR_FIFOS_ENABLED_SHIFT)
#define MACE_UART_IIR_ID_SHIFT                       1 /* established */
#define MACE_UART_IIR_ID_MASK                        0x7u
#define MACE_UART_IIR_ID_INPLACE (MACE_UART_IIR_ID_MASK << MACE_UART_IIR_ID_SHIFT)
#define MACE_UART_IIR_NO_INTERRUPT_SHIFT             0 /* established */
#define MACE_UART_IIR_NO_INTERRUPT_MASK              0x1u
#define MACE_UART_IIR_NO_INTERRUPT_INPLACE (MACE_UART_IIR_NO_INTERRUPT_MASK << MACE_UART_IIR_NO_INTERRUPT_SHIFT)

/*
 * Line control.
 */
/* lcr: rw8, reset 0x0; TI TL16PIR552PH data sheet, SLLS222A, p. 29 to 30 */
#define MACE_UART_LCR_OFFSET                         0x300u /* established */
#define MACE_UART_LCR_DLAB_SHIFT                     7 /* established */
#define MACE_UART_LCR_DLAB_MASK                      0x1u
#define MACE_UART_LCR_DLAB_INPLACE (MACE_UART_LCR_DLAB_MASK << MACE_UART_LCR_DLAB_SHIFT)
#define MACE_UART_LCR_SET_BREAK_SHIFT                6 /* established */
#define MACE_UART_LCR_SET_BREAK_MASK                 0x1u
#define MACE_UART_LCR_SET_BREAK_INPLACE (MACE_UART_LCR_SET_BREAK_MASK << MACE_UART_LCR_SET_BREAK_SHIFT)
#define MACE_UART_LCR_STICK_PARITY_SHIFT             5 /* established */
#define MACE_UART_LCR_STICK_PARITY_MASK              0x1u
#define MACE_UART_LCR_STICK_PARITY_INPLACE (MACE_UART_LCR_STICK_PARITY_MASK << MACE_UART_LCR_STICK_PARITY_SHIFT)
#define MACE_UART_LCR_EVEN_PARITY_SHIFT              4 /* established */
#define MACE_UART_LCR_EVEN_PARITY_MASK               0x1u
#define MACE_UART_LCR_EVEN_PARITY_INPLACE (MACE_UART_LCR_EVEN_PARITY_MASK << MACE_UART_LCR_EVEN_PARITY_SHIFT)
#define MACE_UART_LCR_PARITY_ENABLE_SHIFT            3 /* established */
#define MACE_UART_LCR_PARITY_ENABLE_MASK             0x1u
#define MACE_UART_LCR_PARITY_ENABLE_INPLACE (MACE_UART_LCR_PARITY_ENABLE_MASK << MACE_UART_LCR_PARITY_ENABLE_SHIFT)
#define MACE_UART_LCR_STOP_BITS_SHIFT                2 /* established */
#define MACE_UART_LCR_STOP_BITS_MASK                 0x1u
#define MACE_UART_LCR_STOP_BITS_INPLACE (MACE_UART_LCR_STOP_BITS_MASK << MACE_UART_LCR_STOP_BITS_SHIFT)
#define MACE_UART_LCR_WORD_LENGTH_SHIFT              0 /* established */
#define MACE_UART_LCR_WORD_LENGTH_MASK               0x3u
#define MACE_UART_LCR_WORD_LENGTH_INPLACE (MACE_UART_LCR_WORD_LENGTH_MASK << MACE_UART_LCR_WORD_LENGTH_SHIFT)

/*
 * Modem control. Master reset clears every bit; bits 6 and 7 read 0.
 */
/* mcr: rw8, reset 0x0; TI TL16PIR552PH data sheet, SLLS222A, p. 25, 30 to 31 */
#define MACE_UART_MCR_OFFSET                         0x400u /* established */
#define MACE_UART_MCR_AUTOFLOW_SHIFT                 5 /* established */
#define MACE_UART_MCR_AUTOFLOW_MASK                  0x1u
#define MACE_UART_MCR_AUTOFLOW_INPLACE (MACE_UART_MCR_AUTOFLOW_MASK << MACE_UART_MCR_AUTOFLOW_SHIFT)
#define MACE_UART_MCR_LOOPBACK_SHIFT                 4 /* established */
#define MACE_UART_MCR_LOOPBACK_MASK                  0x1u
#define MACE_UART_MCR_LOOPBACK_INPLACE (MACE_UART_MCR_LOOPBACK_MASK << MACE_UART_MCR_LOOPBACK_SHIFT)
#define MACE_UART_MCR_EXT_INT_ENABLE_SHIFT           3 /* established */
#define MACE_UART_MCR_EXT_INT_ENABLE_MASK            0x1u
#define MACE_UART_MCR_EXT_INT_ENABLE_INPLACE (MACE_UART_MCR_EXT_INT_ENABLE_MASK << MACE_UART_MCR_EXT_INT_ENABLE_SHIFT)
#define MACE_UART_MCR_OUT1_SHIFT                     2 /* established */
#define MACE_UART_MCR_OUT1_MASK                      0x1u
#define MACE_UART_MCR_OUT1_INPLACE (MACE_UART_MCR_OUT1_MASK << MACE_UART_MCR_OUT1_SHIFT)
#define MACE_UART_MCR_RTS_SHIFT                      1 /* established */
#define MACE_UART_MCR_RTS_MASK                       0x1u
#define MACE_UART_MCR_RTS_INPLACE (MACE_UART_MCR_RTS_MASK << MACE_UART_MCR_RTS_SHIFT)
#define MACE_UART_MCR_DTR_SHIFT                      0 /* established */
#define MACE_UART_MCR_DTR_MASK                       0x1u
#define MACE_UART_MCR_DTR_INPLACE (MACE_UART_MCR_DTR_MASK << MACE_UART_MCR_DTR_SHIFT)

/*
 * Line status, read. Reading clears the overrun, parity, framing and break
 * bits.
 */
/* lsr: r8, reset 0x60; TI TL16PIR552PH data sheet, SLLS222A, p. 31 to 32 */
#define MACE_UART_LSR_OFFSET                         0x500u /* established */
#define MACE_UART_LSR_FIFO_ERROR_SHIFT               7 /* established */
#define MACE_UART_LSR_FIFO_ERROR_MASK                0x1u
#define MACE_UART_LSR_FIFO_ERROR_INPLACE (MACE_UART_LSR_FIFO_ERROR_MASK << MACE_UART_LSR_FIFO_ERROR_SHIFT)
#define MACE_UART_LSR_TX_EMPTY_SHIFT                 6 /* established */
#define MACE_UART_LSR_TX_EMPTY_MASK                  0x1u
#define MACE_UART_LSR_TX_EMPTY_INPLACE (MACE_UART_LSR_TX_EMPTY_MASK << MACE_UART_LSR_TX_EMPTY_SHIFT)
#define MACE_UART_LSR_TX_HOLDING_EMPTY_SHIFT         5 /* established */
#define MACE_UART_LSR_TX_HOLDING_EMPTY_MASK          0x1u
#define MACE_UART_LSR_TX_HOLDING_EMPTY_INPLACE (MACE_UART_LSR_TX_HOLDING_EMPTY_MASK << MACE_UART_LSR_TX_HOLDING_EMPTY_SHIFT)
#define MACE_UART_LSR_BREAK_RECEIVED_SHIFT           4 /* established */
#define MACE_UART_LSR_BREAK_RECEIVED_MASK            0x1u
#define MACE_UART_LSR_BREAK_RECEIVED_INPLACE (MACE_UART_LSR_BREAK_RECEIVED_MASK << MACE_UART_LSR_BREAK_RECEIVED_SHIFT)
#define MACE_UART_LSR_FRAMING_ERROR_SHIFT            3 /* established */
#define MACE_UART_LSR_FRAMING_ERROR_MASK             0x1u
#define MACE_UART_LSR_FRAMING_ERROR_INPLACE (MACE_UART_LSR_FRAMING_ERROR_MASK << MACE_UART_LSR_FRAMING_ERROR_SHIFT)
#define MACE_UART_LSR_PARITY_ERROR_SHIFT             2 /* established */
#define MACE_UART_LSR_PARITY_ERROR_MASK              0x1u
#define MACE_UART_LSR_PARITY_ERROR_INPLACE (MACE_UART_LSR_PARITY_ERROR_MASK << MACE_UART_LSR_PARITY_ERROR_SHIFT)
#define MACE_UART_LSR_OVERRUN_SHIFT                  1 /* established */
#define MACE_UART_LSR_OVERRUN_MASK                   0x1u
#define MACE_UART_LSR_OVERRUN_INPLACE (MACE_UART_LSR_OVERRUN_MASK << MACE_UART_LSR_OVERRUN_SHIFT)
#define MACE_UART_LSR_DATA_READY_SHIFT               0 /* established */
#define MACE_UART_LSR_DATA_READY_MASK                0x1u
#define MACE_UART_LSR_DATA_READY_INPLACE (MACE_UART_LSR_DATA_READY_MASK << MACE_UART_LSR_DATA_READY_SHIFT)

/*
 * Modem status. Bits 4 to 7 are the inverted input pins; bits 0 to 3 record
 * changes and clear on read.
 */
/* msr: r8, reset unknown; TI TL16PIR552PH data sheet, SLLS222A, p. 32 to 33 */
#define MACE_UART_MSR_OFFSET                         0x600u /* established */
#define MACE_UART_MSR_DCD_SHIFT                      7 /* established */
#define MACE_UART_MSR_DCD_MASK                       0x1u
#define MACE_UART_MSR_DCD_INPLACE (MACE_UART_MSR_DCD_MASK << MACE_UART_MSR_DCD_SHIFT)
#define MACE_UART_MSR_RI_SHIFT                       6 /* established */
#define MACE_UART_MSR_RI_MASK                        0x1u
#define MACE_UART_MSR_RI_INPLACE (MACE_UART_MSR_RI_MASK << MACE_UART_MSR_RI_SHIFT)
#define MACE_UART_MSR_DSR_SHIFT                      5 /* established */
#define MACE_UART_MSR_DSR_MASK                       0x1u
#define MACE_UART_MSR_DSR_INPLACE (MACE_UART_MSR_DSR_MASK << MACE_UART_MSR_DSR_SHIFT)
#define MACE_UART_MSR_CTS_SHIFT                      4 /* established */
#define MACE_UART_MSR_CTS_MASK                       0x1u
#define MACE_UART_MSR_CTS_INPLACE (MACE_UART_MSR_CTS_MASK << MACE_UART_MSR_CTS_SHIFT)
#define MACE_UART_MSR_DELTA_DCD_SHIFT                3 /* established */
#define MACE_UART_MSR_DELTA_DCD_MASK                 0x1u
#define MACE_UART_MSR_DELTA_DCD_INPLACE (MACE_UART_MSR_DELTA_DCD_MASK << MACE_UART_MSR_DELTA_DCD_SHIFT)
#define MACE_UART_MSR_RING_TRAILING_EDGE_SHIFT       2 /* established */
#define MACE_UART_MSR_RING_TRAILING_EDGE_MASK        0x1u
#define MACE_UART_MSR_RING_TRAILING_EDGE_INPLACE (MACE_UART_MSR_RING_TRAILING_EDGE_MASK << MACE_UART_MSR_RING_TRAILING_EDGE_SHIFT)
#define MACE_UART_MSR_DELTA_DSR_SHIFT                1 /* established */
#define MACE_UART_MSR_DELTA_DSR_MASK                 0x1u
#define MACE_UART_MSR_DELTA_DSR_INPLACE (MACE_UART_MSR_DELTA_DSR_MASK << MACE_UART_MSR_DELTA_DSR_SHIFT)
#define MACE_UART_MSR_DELTA_CTS_SHIFT                0 /* established */
#define MACE_UART_MSR_DELTA_CTS_MASK                 0x1u
#define MACE_UART_MSR_DELTA_CTS_INPLACE (MACE_UART_MSR_DELTA_CTS_MASK << MACE_UART_MSR_DELTA_CTS_SHIFT)

/*
 * Scratch byte while DLAB is clear. Master reset does not change it.
 */
/* scratch: rw8, reset unknown; TI TL16PIR552PH data sheet, SLLS222A, p. 25, 33
 */
#define MACE_UART_SCRATCH_OFFSET                     0x700u /* established */

/*
 * Divisor latch, low byte. Baud rate is the prescaled clock / (16 x divisor).
 * Master reset does not change it.
 */
/* dll: rw8, space dlab, reset unknown; TI TL16PIR552PH data sheet, SLLS222A, p.
 * 25, 34 */
#define MACE_UART_DLL_OFFSET                         0x0u /* established */

/*
 * Divisor latch, high byte.
 */
/* dlm: rw8, space dlab, reset unknown; TI TL16PIR552PH data sheet, SLLS222A, p.
 * 25, 34 */
#define MACE_UART_DLM_OFFSET                         0x100u /* established */

/*
 * Clock prescaler and infrared select, at the scratch offset while DLAB is set.
 * Software writes it; no shipped software reads it, and the MACE table types it
 * read only, so read-back is unknown.
 */
/* prescaler: unknown8, space dlab, reset unknown; TI TL16PIR552PH data sheet,
 * SLLS222A, p. 33 to 34; MACE 2.0 specification table 55, p. 126 */
#define MACE_UART_PRESCALER_OFFSET                   0x700u /* established */
#define MACE_UART_PRESCALER_DIVIDE_SHIFT             0 /* established */
#define MACE_UART_PRESCALER_DIVIDE_MASK              0x3fu
#define MACE_UART_PRESCALER_DIVIDE_INPLACE (MACE_UART_PRESCALER_DIVIDE_MASK << MACE_UART_PRESCALER_DIVIDE_SHIFT)

/*
 * FIFO control, write only. The other bits are not programmed unless bit 0 is
 * written as 1; changing bit 0 clears the FIFOs.
 */
/* fcr: w8, space fcr, reset 0x0; TI TL16PIR552PH data sheet, SLLS222A, p. 28 to
 * 29 */
#define MACE_UART_FCR_OFFSET                         0x200u /* established */
#define MACE_UART_FCR_RX_TRIGGER_SHIFT               6 /* established */
#define MACE_UART_FCR_RX_TRIGGER_MASK                0x3u
#define MACE_UART_FCR_RX_TRIGGER_INPLACE (MACE_UART_FCR_RX_TRIGGER_MASK << MACE_UART_FCR_RX_TRIGGER_SHIFT)
#define MACE_UART_FCR_DMA_MODE_SHIFT                 3 /* established */
#define MACE_UART_FCR_DMA_MODE_MASK                  0x1u
#define MACE_UART_FCR_DMA_MODE_INPLACE (MACE_UART_FCR_DMA_MODE_MASK << MACE_UART_FCR_DMA_MODE_SHIFT)
#define MACE_UART_FCR_TX_RESET_SHIFT                 2 /* established */
#define MACE_UART_FCR_TX_RESET_MASK                  0x1u
#define MACE_UART_FCR_TX_RESET_INPLACE (MACE_UART_FCR_TX_RESET_MASK << MACE_UART_FCR_TX_RESET_SHIFT)
#define MACE_UART_FCR_RX_RESET_SHIFT                 1 /* established */
#define MACE_UART_FCR_RX_RESET_MASK                  0x1u
#define MACE_UART_FCR_RX_RESET_INPLACE (MACE_UART_FCR_RX_RESET_MASK << MACE_UART_FCR_RX_RESET_SHIFT)
#define MACE_UART_FCR_ENABLE_SHIFT                   0 /* established */
#define MACE_UART_FCR_ENABLE_MASK                    0x1u
#define MACE_UART_FCR_ENABLE_INPLACE (MACE_UART_FCR_ENABLE_MASK << MACE_UART_FCR_ENABLE_SHIFT)

#define MACE_UART_FIFO_DEPTH                         0x10u /* established */
#define MACE_UART_REG_STRIDE                         0x100u /* established */
/* established */
#define MACE_UART_SERIAL_A_BASE                      0x1f390000u
/* established */
#define MACE_UART_SERIAL_B_BASE                      0x1f398000u

#endif /* MACE_UART_GEN_H */
