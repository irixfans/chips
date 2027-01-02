/* generated from devices/xthd/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d3b8e3987e3782df3b809fe1f085fea2cdc2ec3558db8b8384958d10475cab8c */
/* SGI HD I/O board (XT-HDIO) XIO video board: widget window, XG block, FPGA
 * load, GIF register file and FPGA registers */
#ifndef XTHD_GEN_H
#define XTHD_GEN_H

#include <stdint.h>


/* enum fpga_select: One-hot select the library writes to the programming
 * control register, bits 6:0. */
#define XTHD_FPGA_SELECT_PACKER                      1 /* established */
#define XTHD_FPGA_SELECT_UNPACKER                    2 /* established */
#define XTHD_FPGA_SELECT_VIF                         4 /* established */
#define XTHD_FPGA_SELECT_HDOC                        8 /* established */
#define XTHD_FPGA_SELECT_IXCC                        16 /* established */
#define XTHD_FPGA_SELECT_OXCC                        32 /* established */
#define XTHD_FPGA_SELECT_HINT                        64 /* established */

/*
 * Widget status. Attach reads it once and tests bit 5 only: when set it prints
 * that the XIO slot is the slower 400 MB/s kind. What the bit encodes is
 * unknown.
 */
/* widget_status: r32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x93c */
#define XTHD_WIDGET_STATUS_OFFSET                    0xcu /* established */
#define XTHD_WIDGET_STATUS_LINK_SLOW_SHIFT           5 /* established */
#define XTHD_WIDGET_STATUS_LINK_SLOW_MASK            0x1u
#define XTHD_WIDGET_STATUS_LINK_SLOW_INPLACE (XTHD_WIDGET_STATUS_LINK_SLOW_MASK << XTHD_WIDGET_STATUS_LINK_SLOW_SHIFT)

/*
 * Widget control. XG initialisation stores the board's widget number, the
 * interrupt target widget and the constant 0x3200; graphics initialisation then
 * ORs bit 17, the XG error interrupt enable. The error handler re-runs XG
 * initialisation and sets bit 17 again; detach clears it.
 */
/* widget_control: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3a84 */
#define XTHD_WIDGET_CONTROL_OFFSET                   0x24u /* established */
#define XTHD_WIDGET_CONTROL_INT_TARGET_SHIFT         22 /* inferred */
#define XTHD_WIDGET_CONTROL_INT_TARGET_MASK          0xfu
#define XTHD_WIDGET_CONTROL_INT_TARGET_INPLACE (XTHD_WIDGET_CONTROL_INT_TARGET_MASK << XTHD_WIDGET_CONTROL_INT_TARGET_SHIFT)
#define XTHD_WIDGET_CONTROL_XG_ERROR_INT_ENABLE_SHIFT 17 /* established */
#define XTHD_WIDGET_CONTROL_XG_ERROR_INT_ENABLE_MASK 0x1u
#define XTHD_WIDGET_CONTROL_XG_ERROR_INT_ENABLE_INPLACE (XTHD_WIDGET_CONTROL_XG_ERROR_INT_ENABLE_MASK << XTHD_WIDGET_CONTROL_XG_ERROR_INT_ENABLE_SHIFT)
#define XTHD_WIDGET_CONTROL_LINK_CREDIT_SHIFT        12 /* inferred */
#define XTHD_WIDGET_CONTROL_LINK_CREDIT_MASK         0xfu
#define XTHD_WIDGET_CONTROL_LINK_CREDIT_INPLACE (XTHD_WIDGET_CONTROL_LINK_CREDIT_MASK << XTHD_WIDGET_CONTROL_LINK_CREDIT_SHIFT)
#define XTHD_WIDGET_CONTROL_CONST_BIT9_SHIFT         9 /* unknown */
#define XTHD_WIDGET_CONTROL_CONST_BIT9_MASK          0x1u
#define XTHD_WIDGET_CONTROL_CONST_BIT9_INPLACE (XTHD_WIDGET_CONTROL_CONST_BIT9_MASK << XTHD_WIDGET_CONTROL_CONST_BIT9_SHIFT)
#define XTHD_WIDGET_CONTROL_WIDGET_NUMBER_SHIFT      0 /* inferred */
#define XTHD_WIDGET_CONTROL_WIDGET_NUMBER_MASK       0xfu
#define XTHD_WIDGET_CONTROL_WIDGET_NUMBER_INPLACE (XTHD_WIDGET_CONTROL_WIDGET_NUMBER_MASK << XTHD_WIDGET_CONTROL_WIDGET_NUMBER_SHIFT)

/*
 * Request timeout slot of the common widget block. GIF initialisation stores 0
 * just before it enables the XG error interrupt, and nothing reads it. Attach
 * and the error handler do not write it. The role is inferred from the slot.
 */
/* xg_req_timeout: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3a00 */
#define XTHD_XG_REQ_TIMEOUT_OFFSET                   0x2cu /* established */

/*
 * Interrupt destination, upper: address bits 47:32 with the target widget above
 * them. One destination serves all three interrupts.
 */
/* int_dest_hi: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3a84 */
#define XTHD_INT_DEST_HI_OFFSET                      0x34u /* established */
#define XTHD_INT_DEST_HI_TARGET_ID_SHIFT             16 /* inferred */
#define XTHD_INT_DEST_HI_TARGET_ID_MASK              0xfu
#define XTHD_INT_DEST_HI_TARGET_ID_INPLACE (XTHD_INT_DEST_HI_TARGET_ID_MASK << XTHD_INT_DEST_HI_TARGET_ID_SHIFT)
#define XTHD_INT_DEST_HI_ADDR_HI_SHIFT               0 /* inferred */
#define XTHD_INT_DEST_HI_ADDR_HI_MASK                0xffffu
#define XTHD_INT_DEST_HI_ADDR_HI_INPLACE (XTHD_INT_DEST_HI_ADDR_HI_MASK << XTHD_INT_DEST_HI_ADDR_HI_SHIFT)

/*
 * Interrupt destination, lower: low 32 bits of the interrupt address.
 */
/* int_dest_lo: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3a84 */
#define XTHD_INT_DEST_LO_OFFSET                      0x3cu /* established */
#define XTHD_INT_DEST_LO_ADDR_LO_SHIFT               0 /* established */
#define XTHD_INT_DEST_LO_ADDR_LO_MASK                0xffffffffu
#define XTHD_INT_DEST_LO_ADDR_LO_INPLACE (XTHD_INT_DEST_LO_ADDR_LO_MASK << XTHD_INT_DEST_LO_ADDR_LO_SHIFT)

/*
 * Interrupt vectors of the three sources, with the constant 0x20100 ORed in.
 * The two constant bits are inferred to be per-source enables.
 */
/* xg_int_vectors: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3a84 */
#define XTHD_XG_INT_VECTORS_OFFSET                   0x5cu /* established */
#define XTHD_XG_INT_VECTORS_ERROR_VECTOR_SHIFT       18 /* established */
#define XTHD_XG_INT_VECTORS_ERROR_VECTOR_MASK        0xffu
#define XTHD_XG_INT_VECTORS_ERROR_VECTOR_INPLACE (XTHD_XG_INT_VECTORS_ERROR_VECTOR_MASK << XTHD_XG_INT_VECTORS_ERROR_VECTOR_SHIFT)
#define XTHD_XG_INT_VECTORS_CONST_BIT17_SHIFT        17 /* inferred */
#define XTHD_XG_INT_VECTORS_CONST_BIT17_MASK         0x1u
#define XTHD_XG_INT_VECTORS_CONST_BIT17_INPLACE (XTHD_XG_INT_VECTORS_CONST_BIT17_MASK << XTHD_XG_INT_VECTORS_CONST_BIT17_SHIFT)
#define XTHD_XG_INT_VECTORS_GV1_VECTOR_SHIFT         9 /* established */
#define XTHD_XG_INT_VECTORS_GV1_VECTOR_MASK          0xffu
#define XTHD_XG_INT_VECTORS_GV1_VECTOR_INPLACE (XTHD_XG_INT_VECTORS_GV1_VECTOR_MASK << XTHD_XG_INT_VECTORS_GV1_VECTOR_SHIFT)
#define XTHD_XG_INT_VECTORS_CONST_BIT8_SHIFT         8 /* inferred */
#define XTHD_XG_INT_VECTORS_CONST_BIT8_MASK          0x1u
#define XTHD_XG_INT_VECTORS_CONST_BIT8_INPLACE (XTHD_XG_INT_VECTORS_CONST_BIT8_MASK << XTHD_XG_INT_VECTORS_CONST_BIT8_SHIFT)
#define XTHD_XG_INT_VECTORS_GV0_VECTOR_SHIFT         0 /* established */
#define XTHD_XG_INT_VECTORS_GV0_VECTOR_MASK          0xffu
#define XTHD_XG_INT_VECTORS_GV0_VECTOR_INPLACE (XTHD_XG_INT_VECTORS_GV0_VECTOR_MASK << XTHD_XG_INT_VECTORS_GV0_VECTOR_SHIFT)

/*
 * Configuration word. Attach requires subsystem 1 and prints the map-RAM size
 * as 32k times the size code.
 */
/* xg_config: r32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x93c */
#define XTHD_XG_CONFIG_OFFSET                        0x64u /* established */
#define XTHD_XG_CONFIG_MAPRAM_TYPE_SHIFT             6 /* established */
#define XTHD_XG_CONFIG_MAPRAM_TYPE_MASK              0x3u
#define XTHD_XG_CONFIG_MAPRAM_TYPE_INPLACE (XTHD_XG_CONFIG_MAPRAM_TYPE_MASK << XTHD_XG_CONFIG_MAPRAM_TYPE_SHIFT)
#define XTHD_XG_CONFIG_MAPRAM_SIZE_CODE_SHIFT        3 /* established */
#define XTHD_XG_CONFIG_MAPRAM_SIZE_CODE_MASK         0x7u
#define XTHD_XG_CONFIG_MAPRAM_SIZE_CODE_INPLACE (XTHD_XG_CONFIG_MAPRAM_SIZE_CODE_MASK << XTHD_XG_CONFIG_MAPRAM_SIZE_CODE_SHIFT)
#define XTHD_XG_CONFIG_SUBSYSTEM_SHIFT               0 /* established */
#define XTHD_XG_CONFIG_SUBSYSTEM_MASK                0x7u
#define XTHD_XG_CONFIG_SUBSYSTEM_INPLACE (XTHD_XG_CONFIG_SUBSYSTEM_MASK << XTHD_XG_CONFIG_SUBSYSTEM_SHIFT)

/*
 * Error cause. GIF initialisation reads it (a non-zero value is reported) and
 * writes it back. The error handler reads it after a widget reset, writes the
 * value back and expects 0. Write-one-to-clear is inferred. The user library
 * also stores 0 here repeatedly as a bus delay between FPGA programming steps.
 */
/* xg_error_cause: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x1945c; L 0x53f0a18 */
#define XTHD_XG_ERROR_CAUSE_OFFSET                   0x6cu /* established */
#define XTHD_XG_ERROR_CAUSE_BIT31_UNTESTED_SHIFT     31 /* unknown */
#define XTHD_XG_ERROR_CAUSE_BIT31_UNTESTED_MASK      0x1u
#define XTHD_XG_ERROR_CAUSE_BIT31_UNTESTED_INPLACE (XTHD_XG_ERROR_CAUSE_BIT31_UNTESTED_MASK << XTHD_XG_ERROR_CAUSE_BIT31_UNTESTED_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_WRITE_FULL_FIFO_SHIFT 30 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_WRITE_FULL_FIFO_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_WRITE_FULL_FIFO_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_WRITE_FULL_FIFO_MASK << XTHD_XG_ERROR_CAUSE_XTALK_WRITE_FULL_FIFO_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_WRITE_TOO_FEW_SHIFT 29 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_WRITE_TOO_FEW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_WRITE_TOO_FEW_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_WRITE_TOO_FEW_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_WRITE_TOO_FEW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_IDMA_RESP_INVALID_TAG_SHIFT 28 /* established */
#define XTHD_XG_ERROR_CAUSE_IDMA_RESP_INVALID_TAG_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_IDMA_RESP_INVALID_TAG_INPLACE (XTHD_XG_ERROR_CAUSE_IDMA_RESP_INVALID_TAG_MASK << XTHD_XG_ERROR_CAUSE_IDMA_RESP_INVALID_TAG_SHIFT)
#define XTHD_XG_ERROR_CAUSE_IDMA_RESP_SIZE_SHIFT     27 /* established */
#define XTHD_XG_ERROR_CAUSE_IDMA_RESP_SIZE_MASK      0x1u
#define XTHD_XG_ERROR_CAUSE_IDMA_RESP_SIZE_INPLACE (XTHD_XG_ERROR_CAUSE_IDMA_RESP_SIZE_MASK << XTHD_XG_ERROR_CAUSE_IDMA_RESP_SIZE_SHIFT)
#define XTHD_XG_ERROR_CAUSE_ODMA_FIFO_OVERFLOW_SHIFT 26 /* established */
#define XTHD_XG_ERROR_CAUSE_ODMA_FIFO_OVERFLOW_MASK  0x1u
#define XTHD_XG_ERROR_CAUSE_ODMA_FIFO_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_ODMA_FIFO_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_ODMA_FIFO_OVERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_CMD_FIFO_OVERFLOW_SHIFT  25 /* established */
#define XTHD_XG_ERROR_CAUSE_CMD_FIFO_OVERFLOW_MASK   0x1u
#define XTHD_XG_ERROR_CAUSE_CMD_FIFO_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_CMD_FIFO_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_CMD_FIFO_OVERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_UNDERFLOW_SHIFT 24 /* inferred */
#define XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_UNDERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_UNDERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_UNDERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_UNDERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_OVERFLOW_SHIFT 23 /* established */
#define XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_OVERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GFX_DWORD_CREDIT_OVERFLOW_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_UNDERFLOW_SHIFT 22
#define XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_UNDERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_UNDERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_UNDERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_UNDERFLOW_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_OVERFLOW_SHIFT 21
#define XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_OVERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GFX_CACHELINE_CREDIT_OVERFLOW_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_UNDERFLOW_SHIFT 20
#define XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_UNDERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_UNDERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_UNDERFLOW_MASK << XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_UNDERFLOW_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_OVERFLOW_SHIFT 19
#define XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_OVERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_XTALK_RESP_CREDIT_OVERFLOW_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_UNDERFLOW_SHIFT 18
#define XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_UNDERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_UNDERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_UNDERFLOW_MASK << XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_UNDERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_OVERFLOW_SHIFT 17 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_OVERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_XTALK_REQ_CREDIT_OVERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_PARITY_SHIFT   16 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_PARITY_MASK    0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_PARITY_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_BUS_PARITY_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_BUS_PARITY_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_DATA_PARITY_SHIFT 15 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_DATA_PARITY_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_DATA_PARITY_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_BUS_DATA_PARITY_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_BUS_DATA_PARITY_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_CMD_PARITY_SHIFT 14 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_CMD_PARITY_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_BUS_CMD_PARITY_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_BUS_CMD_PARITY_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_BUS_CMD_PARITY_SHIFT)
#define XTHD_XG_ERROR_CAUSE_MAPRAM_INVALID_SHIFT     13 /* established */
#define XTHD_XG_ERROR_CAUSE_MAPRAM_INVALID_MASK      0x1u
#define XTHD_XG_ERROR_CAUSE_MAPRAM_INVALID_INPLACE (XTHD_XG_ERROR_CAUSE_MAPRAM_INVALID_MASK << XTHD_XG_ERROR_CAUSE_MAPRAM_INVALID_SHIFT)
#define XTHD_XG_ERROR_CAUSE_MAPRAM_PARITY_SHIFT      12 /* established */
#define XTHD_XG_ERROR_CAUSE_MAPRAM_PARITY_MASK       0x1u
#define XTHD_XG_ERROR_CAUSE_MAPRAM_PARITY_INPLACE (XTHD_XG_ERROR_CAUSE_MAPRAM_PARITY_MASK << XTHD_XG_ERROR_CAUSE_MAPRAM_PARITY_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GFX_FIFO_OVERFLOW_SHIFT  11 /* established */
#define XTHD_XG_ERROR_CAUSE_GFX_FIFO_OVERFLOW_MASK   0x1u
#define XTHD_XG_ERROR_CAUSE_GFX_FIFO_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GFX_FIFO_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GFX_FIFO_OVERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_REQUEST_SHIFT      10 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_REQUEST_MASK       0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_REQUEST_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_REQUEST_MASK << XTHD_XG_ERROR_CAUSE_XTALK_REQUEST_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_RESPONSE_SHIFT     9 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_RESPONSE_MASK      0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_RESPONSE_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_RESPONSE_MASK << XTHD_XG_ERROR_CAUSE_XTALK_RESPONSE_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_READ_REQ_TIMEOUT_SHIFT 8 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_READ_REQ_TIMEOUT_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_READ_REQ_TIMEOUT_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_READ_REQ_TIMEOUT_MASK << XTHD_XG_ERROR_CAUSE_XTALK_READ_REQ_TIMEOUT_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_BAD_COMMAND_SHIFT  7 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_BAD_COMMAND_MASK   0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_BAD_COMMAND_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_BAD_COMMAND_MASK << XTHD_XG_ERROR_CAUSE_XTALK_BAD_COMMAND_SHIFT)
#define XTHD_XG_ERROR_CAUSE_XTALK_ADDRESS_SHIFT      6 /* established */
#define XTHD_XG_ERROR_CAUSE_XTALK_ADDRESS_MASK       0x1u
#define XTHD_XG_ERROR_CAUSE_XTALK_ADDRESS_INPLACE (XTHD_XG_ERROR_CAUSE_XTALK_ADDRESS_MASK << XTHD_XG_ERROR_CAUSE_XTALK_ADDRESS_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_BAD_INTERRUPT_SHIFT 5 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_BAD_INTERRUPT_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_BAD_INTERRUPT_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_BAD_INTERRUPT_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_BAD_INTERRUPT_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_BAD_COMMAND_SHIFT  4 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_BAD_COMMAND_MASK   0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_BAD_COMMAND_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_BAD_COMMAND_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_BAD_COMMAND_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_VALID_WHEN_IDLE_SHIFT 3 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_VALID_WHEN_IDLE_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_VALID_WHEN_IDLE_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_VALID_WHEN_IDLE_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_VALID_WHEN_IDLE_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_PIO_CMD_RESP_OVERFLOW_SHIFT 2
#define XTHD_XG_ERROR_CAUSE_GUAVA_PIO_CMD_RESP_OVERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_PIO_CMD_RESP_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_PIO_CMD_RESP_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_PIO_CMD_RESP_OVERFLOW_SHIFT)
/* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_PIO_DATA_RESP_OVERFLOW_SHIFT 1
#define XTHD_XG_ERROR_CAUSE_GUAVA_PIO_DATA_RESP_OVERFLOW_MASK 0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_PIO_DATA_RESP_OVERFLOW_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_PIO_DATA_RESP_OVERFLOW_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_PIO_DATA_RESP_OVERFLOW_SHIFT)
#define XTHD_XG_ERROR_CAUSE_GUAVA_OVERLAP_SHIFT      0 /* established */
#define XTHD_XG_ERROR_CAUSE_GUAVA_OVERLAP_MASK       0x1u
#define XTHD_XG_ERROR_CAUSE_GUAVA_OVERLAP_INPLACE (XTHD_XG_ERROR_CAUSE_GUAVA_OVERLAP_MASK << XTHD_XG_ERROR_CAUSE_GUAVA_OVERLAP_SHIFT)

/*
 * Water marks (the diagnostic's name). XG initialisation keeps bits 27:16 of
 * the current value, forces bits 15:0 to 0x3f40 and bits 31:28 to 0. The
 * diagnostic treats bits 27:0 as storage.
 */
/* xg_water_mark: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3a84; HT */
#define XTHD_XG_WATER_MARK_OFFSET                    0x74u /* established */
#define XTHD_XG_WATER_MARK_FORCED_ZERO_SHIFT         28 /* established */
#define XTHD_XG_WATER_MARK_FORCED_ZERO_MASK          0xfu
#define XTHD_XG_WATER_MARK_FORCED_ZERO_INPLACE (XTHD_XG_WATER_MARK_FORCED_ZERO_MASK << XTHD_XG_WATER_MARK_FORCED_ZERO_SHIFT)
#define XTHD_XG_WATER_MARK_MARK_B_SHIFT              22 /* inferred */
#define XTHD_XG_WATER_MARK_MARK_B_MASK               0x3fu
#define XTHD_XG_WATER_MARK_MARK_B_INPLACE (XTHD_XG_WATER_MARK_MARK_B_MASK << XTHD_XG_WATER_MARK_MARK_B_SHIFT)
#define XTHD_XG_WATER_MARK_MARK_A_SHIFT              16 /* inferred */
#define XTHD_XG_WATER_MARK_MARK_A_MASK               0x3fu
#define XTHD_XG_WATER_MARK_MARK_A_INPLACE (XTHD_XG_WATER_MARK_MARK_A_MASK << XTHD_XG_WATER_MARK_MARK_A_SHIFT)
#define XTHD_XG_WATER_MARK_FIXED_LOW_SHIFT           0 /* established */
#define XTHD_XG_WATER_MARK_FIXED_LOW_MASK            0xffffu
#define XTHD_XG_WATER_MARK_FIXED_LOW_INPLACE (XTHD_XG_WATER_MARK_FIXED_LOW_MASK << XTHD_XG_WATER_MARK_FIXED_LOW_SHIFT)

/*
 * Map-RAM entry address printed by the error handler for error bits 12 and 13.
 */
/* xg_mapram_err_addr: r32, reset unknown; shipped kernel driver and video
 * library readings; K35X .text 0x1945c */
#define XTHD_XG_MAPRAM_ERR_ADDR_OFFSET               0x94u /* established */
#define XTHD_XG_MAPRAM_ERR_ADDR_ENTRY_ADDR_SHIFT     0 /* inferred */
#define XTHD_XG_MAPRAM_ERR_ADDR_ENTRY_ADDR_MASK      0xfffffu
#define XTHD_XG_MAPRAM_ERR_ADDR_ENTRY_ADDR_INPLACE (XTHD_XG_MAPRAM_ERR_ADDR_ENTRY_ADDR_MASK << XTHD_XG_MAPRAM_ERR_ADDR_ENTRY_ADDR_SHIFT)

/*
 * One-wire port of the board's identity memory. The driver passes this address
 * to the kernel's one-wire routine, so the bit layout is that routine's, which
 * this unit did not disassemble. It is inferred from the DM3 reading of the
 * Octane2 kernel's copy: a pulse value stored from bit 10 up, a sample value
 * from bit 2 up, done in bit 1, data in bit 0. Bits 2 and 10 are the low bits
 * of the two values; their widths are unknown.
 */
/* xg_nic: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x93c */
#define XTHD_XG_NIC_OFFSET                           0x9cu /* established */
#define XTHD_XG_NIC_PULSE_SHIFT                      10 /* inferred */
#define XTHD_XG_NIC_PULSE_MASK                       0x1u
#define XTHD_XG_NIC_PULSE_INPLACE (XTHD_XG_NIC_PULSE_MASK << XTHD_XG_NIC_PULSE_SHIFT)
#define XTHD_XG_NIC_SAMPLE_SHIFT                     2 /* inferred */
#define XTHD_XG_NIC_SAMPLE_MASK                      0x1u
#define XTHD_XG_NIC_SAMPLE_INPLACE (XTHD_XG_NIC_SAMPLE_MASK << XTHD_XG_NIC_SAMPLE_SHIFT)
#define XTHD_XG_NIC_DONE_SHIFT                       1 /* inferred */
#define XTHD_XG_NIC_DONE_MASK                        0x1u
#define XTHD_XG_NIC_DONE_INPLACE (XTHD_XG_NIC_DONE_MASK << XTHD_XG_NIC_DONE_SHIFT)
#define XTHD_XG_NIC_DATA_SHIFT                       0 /* inferred */
#define XTHD_XG_NIC_DATA_MASK                        0x1u
#define XTHD_XG_NIC_DATA_INPLACE (XTHD_XG_NIC_DATA_MASK << XTHD_XG_NIC_DATA_SHIFT)

/*
 * One entry per 16 KiB page of board DMA address, indexed by the address
 * shifted right 14. Valid: bit 29 set and the page number in bits 27:2.
 * Invalid: bit 28 set, with a down count in the low bits.
 */
/* map_ram: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x14eb0 and 0x15458 */
#define XTHD_MAP_RAM_OFFSET                          0x100000u /* established */
#define XTHD_MAP_RAM_COUNT                           32768
#define XTHD_MAP_RAM_STRIDE                          4
#define XTHD_MAP_RAM_VALID_SHIFT                     29 /* established */
#define XTHD_MAP_RAM_VALID_MASK                      0x1u
#define XTHD_MAP_RAM_VALID_INPLACE (XTHD_MAP_RAM_VALID_MASK << XTHD_MAP_RAM_VALID_SHIFT)
#define XTHD_MAP_RAM_INVALID_SHIFT                   28 /* established */
#define XTHD_MAP_RAM_INVALID_MASK                    0x1u
#define XTHD_MAP_RAM_INVALID_INPLACE (XTHD_MAP_RAM_INVALID_MASK << XTHD_MAP_RAM_INVALID_SHIFT)
#define XTHD_MAP_RAM_PAGE_SHIFT                      2 /* established */
#define XTHD_MAP_RAM_PAGE_MASK                       0x3ffffffu
#define XTHD_MAP_RAM_PAGE_INPLACE (XTHD_MAP_RAM_PAGE_MASK << XTHD_MAP_RAM_PAGE_SHIFT)

/*
 * FPGA programming and status word. Bit 0 set means the GIF FPGA is configured;
 * the kernel reads it before touching any GIF register and clocks GIF bytes in
 * for the library, with the byte in bits 7:0, the clock in bit 8 and bit 9
 * high. The library starts a GIF load by storing 0x300, 0x100, 0x300, so bit 9
 * pulsed low is inferred to be the programming pin. Every other FPGA has a DONE
 * and an INIT bit.
 */
/* fpga_prog: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3dc0; L 0x53f0ef0 and table 0x540fa38 */
#define XTHD_FPGA_PROG_OFFSET                        0x120000u /* established */
#define XTHD_FPGA_PROG_HINT_INIT_SHIFT               15 /* established */
#define XTHD_FPGA_PROG_HINT_INIT_MASK                0x1u
#define XTHD_FPGA_PROG_HINT_INIT_INPLACE (XTHD_FPGA_PROG_HINT_INIT_MASK << XTHD_FPGA_PROG_HINT_INIT_SHIFT)
#define XTHD_FPGA_PROG_HINT_DONE_SHIFT               14 /* established */
#define XTHD_FPGA_PROG_HINT_DONE_MASK                0x1u
#define XTHD_FPGA_PROG_HINT_DONE_INPLACE (XTHD_FPGA_PROG_HINT_DONE_MASK << XTHD_FPGA_PROG_HINT_DONE_SHIFT)
#define XTHD_FPGA_PROG_HDOC_INIT_SHIFT               13 /* established */
#define XTHD_FPGA_PROG_HDOC_INIT_MASK                0x1u
#define XTHD_FPGA_PROG_HDOC_INIT_INPLACE (XTHD_FPGA_PROG_HDOC_INIT_MASK << XTHD_FPGA_PROG_HDOC_INIT_SHIFT)
#define XTHD_FPGA_PROG_HDOC_DONE_SHIFT               12 /* established */
#define XTHD_FPGA_PROG_HDOC_DONE_MASK                0x1u
#define XTHD_FPGA_PROG_HDOC_DONE_INPLACE (XTHD_FPGA_PROG_HDOC_DONE_MASK << XTHD_FPGA_PROG_HDOC_DONE_SHIFT)
#define XTHD_FPGA_PROG_VIF_INIT_SHIFT                11 /* established */
#define XTHD_FPGA_PROG_VIF_INIT_MASK                 0x1u
#define XTHD_FPGA_PROG_VIF_INIT_INPLACE (XTHD_FPGA_PROG_VIF_INIT_MASK << XTHD_FPGA_PROG_VIF_INIT_SHIFT)
#define XTHD_FPGA_PROG_VIF_DONE_SHIFT                10 /* established */
#define XTHD_FPGA_PROG_VIF_DONE_MASK                 0x1u
#define XTHD_FPGA_PROG_VIF_DONE_INPLACE (XTHD_FPGA_PROG_VIF_DONE_MASK << XTHD_FPGA_PROG_VIF_DONE_SHIFT)
#define XTHD_FPGA_PROG_OXCC_INIT_SHIFT               9 /* established */
#define XTHD_FPGA_PROG_OXCC_INIT_MASK                0x1u
#define XTHD_FPGA_PROG_OXCC_INIT_INPLACE (XTHD_FPGA_PROG_OXCC_INIT_MASK << XTHD_FPGA_PROG_OXCC_INIT_SHIFT)
#define XTHD_FPGA_PROG_OXCC_DONE_SHIFT               8 /* established */
#define XTHD_FPGA_PROG_OXCC_DONE_MASK                0x1u
#define XTHD_FPGA_PROG_OXCC_DONE_INPLACE (XTHD_FPGA_PROG_OXCC_DONE_MASK << XTHD_FPGA_PROG_OXCC_DONE_SHIFT)
#define XTHD_FPGA_PROG_IXCC_INIT_SHIFT               7 /* established */
#define XTHD_FPGA_PROG_IXCC_INIT_MASK                0x1u
#define XTHD_FPGA_PROG_IXCC_INIT_INPLACE (XTHD_FPGA_PROG_IXCC_INIT_MASK << XTHD_FPGA_PROG_IXCC_INIT_SHIFT)
#define XTHD_FPGA_PROG_IXCC_DONE_SHIFT               6 /* established */
#define XTHD_FPGA_PROG_IXCC_DONE_MASK                0x1u
#define XTHD_FPGA_PROG_IXCC_DONE_INPLACE (XTHD_FPGA_PROG_IXCC_DONE_MASK << XTHD_FPGA_PROG_IXCC_DONE_SHIFT)
#define XTHD_FPGA_PROG_UNPACKER_INIT_SHIFT           5 /* established */
#define XTHD_FPGA_PROG_UNPACKER_INIT_MASK            0x1u
#define XTHD_FPGA_PROG_UNPACKER_INIT_INPLACE (XTHD_FPGA_PROG_UNPACKER_INIT_MASK << XTHD_FPGA_PROG_UNPACKER_INIT_SHIFT)
#define XTHD_FPGA_PROG_UNPACKER_DONE_SHIFT           4 /* established */
#define XTHD_FPGA_PROG_UNPACKER_DONE_MASK            0x1u
#define XTHD_FPGA_PROG_UNPACKER_DONE_INPLACE (XTHD_FPGA_PROG_UNPACKER_DONE_MASK << XTHD_FPGA_PROG_UNPACKER_DONE_SHIFT)
#define XTHD_FPGA_PROG_PACKER_INIT_SHIFT             3 /* established */
#define XTHD_FPGA_PROG_PACKER_INIT_MASK              0x1u
#define XTHD_FPGA_PROG_PACKER_INIT_INPLACE (XTHD_FPGA_PROG_PACKER_INIT_MASK << XTHD_FPGA_PROG_PACKER_INIT_SHIFT)
#define XTHD_FPGA_PROG_PACKER_DONE_SHIFT             2 /* established */
#define XTHD_FPGA_PROG_PACKER_DONE_MASK              0x1u
#define XTHD_FPGA_PROG_PACKER_DONE_INPLACE (XTHD_FPGA_PROG_PACKER_DONE_MASK << XTHD_FPGA_PROG_PACKER_DONE_SHIFT)
#define XTHD_FPGA_PROG_GIF_INIT_SHIFT                1 /* established */
#define XTHD_FPGA_PROG_GIF_INIT_MASK                 0x1u
#define XTHD_FPGA_PROG_GIF_INIT_INPLACE (XTHD_FPGA_PROG_GIF_INIT_MASK << XTHD_FPGA_PROG_GIF_INIT_SHIFT)
#define XTHD_FPGA_PROG_GIF_DONE_SHIFT                0 /* established */
#define XTHD_FPGA_PROG_GIF_DONE_MASK                 0x1u
#define XTHD_FPGA_PROG_GIF_DONE_INPLACE (XTHD_FPGA_PROG_GIF_DONE_MASK << XTHD_FPGA_PROG_GIF_DONE_SHIFT)

/*
 * GIF reset and enable word. Graphics initialisation stores 0 when asked to
 * reinitialise; the library streams FPGA bytes to it plus a port offset.
 */
/* gif_reset: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3dec; L 0x53f172c */
#define XTHD_GIF_RESET_OFFSET                        0x800004u /* established */

/*
 * Selects one FPGA behind the GIF and strobes its programming pin.
 */
/* gif_prog_control: rw32, reset unknown; shipped kernel driver and video
 * library readings; L 0x53f1720 */
#define XTHD_GIF_PROG_CONTROL_OFFSET                 0x80000cu /* established */
#define XTHD_GIF_PROG_CONTROL_PROG_STROBE_SHIFT      7 /* established */
#define XTHD_GIF_PROG_CONTROL_PROG_STROBE_MASK       0x1u
#define XTHD_GIF_PROG_CONTROL_PROG_STROBE_INPLACE (XTHD_GIF_PROG_CONTROL_PROG_STROBE_MASK << XTHD_GIF_PROG_CONTROL_PROG_STROBE_SHIFT)
#define XTHD_GIF_PROG_CONTROL_FPGA_SELECT_SHIFT      0 /* established */
#define XTHD_GIF_PROG_CONTROL_FPGA_SELECT_MASK       0x7fu
#define XTHD_GIF_PROG_CONTROL_FPGA_SELECT_INPLACE (XTHD_GIF_PROG_CONTROL_FPGA_SELECT_MASK << XTHD_GIF_PROG_CONTROL_FPGA_SELECT_SHIFT)

/*
 * DMA control of pipe 0; pipe 1 follows 0x18 higher. Driver shadow plus slot
 * valid, abort and field-event bits. Initial shadows are 0xea040 (pipe 0) and
 * 0xa040 (pipe 1). Bits 10, 9 and 12 follow the raster configuration.
 */
/* pipe_dma_control: rw32, reset unknown; shipped kernel driver and video
 * library readings; K35X .text 0xa03c; HT */
#define XTHD_PIPE_DMA_CONTROL_OFFSET                 0x800014u /* established */
#define XTHD_PIPE_DMA_CONTROL_COUNT                  2
#define XTHD_PIPE_DMA_CONTROL_STRIDE                 24
#define XTHD_PIPE_DMA_CONTROL_FIELD_EVENTS_SHIFT     16 /* inferred */
#define XTHD_PIPE_DMA_CONTROL_FIELD_EVENTS_MASK      0x1u
#define XTHD_PIPE_DMA_CONTROL_FIELD_EVENTS_INPLACE (XTHD_PIPE_DMA_CONTROL_FIELD_EVENTS_MASK << XTHD_PIPE_DMA_CONTROL_FIELD_EVENTS_SHIFT)
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT12_SHIFT        12 /* inferred */
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT12_MASK         0x1u
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT12_INPLACE (XTHD_PIPE_DMA_CONTROL_CFG_BIT12_MASK << XTHD_PIPE_DMA_CONTROL_CFG_BIT12_SHIFT)
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT10_SHIFT        10 /* established */
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT10_MASK         0x1u
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT10_INPLACE (XTHD_PIPE_DMA_CONTROL_CFG_BIT10_MASK << XTHD_PIPE_DMA_CONTROL_CFG_BIT10_SHIFT)
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT9_SHIFT         9 /* established */
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT9_MASK          0x1u
#define XTHD_PIPE_DMA_CONTROL_CFG_BIT9_INPLACE (XTHD_PIPE_DMA_CONTROL_CFG_BIT9_MASK << XTHD_PIPE_DMA_CONTROL_CFG_BIT9_SHIFT)
#define XTHD_PIPE_DMA_CONTROL_ABORT_SHIFT            4 /* established */
#define XTHD_PIPE_DMA_CONTROL_ABORT_MASK             0x1u
#define XTHD_PIPE_DMA_CONTROL_ABORT_INPLACE (XTHD_PIPE_DMA_CONTROL_ABORT_MASK << XTHD_PIPE_DMA_CONTROL_ABORT_SHIFT)
#define XTHD_PIPE_DMA_CONTROL_SLOT_VALID_SHIFT       0 /* established */
#define XTHD_PIPE_DMA_CONTROL_SLOT_VALID_MASK        0xfu
#define XTHD_PIPE_DMA_CONTROL_SLOT_VALID_INPLACE (XTHD_PIPE_DMA_CONTROL_SLOT_VALID_MASK << XTHD_PIPE_DMA_CONTROL_SLOT_VALID_SHIFT)

/*
 * Byte offset of the first line inside the active slot's 16 MiB window: 0, or
 * the last line for a vertical flip. The driver rejects values of 16 MiB or
 * more.
 */
/* pipe_start_addr: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x4834 */
#define XTHD_PIPE_START_ADDR_OFFSET                  0x80001cu /* established */
#define XTHD_PIPE_START_ADDR_COUNT                   2
#define XTHD_PIPE_START_ADDR_STRIDE                  24
#define XTHD_PIPE_START_ADDR_START_ADDR_SHIFT        0 /* established */
#define XTHD_PIPE_START_ADDR_START_ADDR_MASK         0xffffffu
#define XTHD_PIPE_START_ADDR_START_ADDR_INPLACE (XTHD_PIPE_START_ADDR_START_ADDR_MASK << XTHD_PIPE_START_ADDR_START_ADDR_SHIFT)

/*
 * Raster shape of the transfer.
 */
/* pipe_raster: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x4834 */
#define XTHD_PIPE_RASTER_OFFSET                      0x800024u /* established */
#define XTHD_PIPE_RASTER_COUNT                       2
#define XTHD_PIPE_RASTER_STRIDE                      24
#define XTHD_PIPE_RASTER_FLAG26_SHIFT                26 /* established */
#define XTHD_PIPE_RASTER_FLAG26_MASK                 0x1u
#define XTHD_PIPE_RASTER_FLAG26_INPLACE (XTHD_PIPE_RASTER_FLAG26_MASK << XTHD_PIPE_RASTER_FLAG26_SHIFT)
#define XTHD_PIPE_RASTER_PROGRESSIVE_SHIFT           25 /* established */
#define XTHD_PIPE_RASTER_PROGRESSIVE_MASK            0x1u
#define XTHD_PIPE_RASTER_PROGRESSIVE_INPLACE (XTHD_PIPE_RASTER_PROGRESSIVE_MASK << XTHD_PIPE_RASTER_PROGRESSIVE_SHIFT)
#define XTHD_PIPE_RASTER_FLAG24_SHIFT                24 /* established */
#define XTHD_PIPE_RASTER_FLAG24_MASK                 0x1u
#define XTHD_PIPE_RASTER_FLAG24_INPLACE (XTHD_PIPE_RASTER_FLAG24_MASK << XTHD_PIPE_RASTER_FLAG24_SHIFT)
#define XTHD_PIPE_RASTER_FIELD_LINES_SHIFT           12 /* established */
#define XTHD_PIPE_RASTER_FIELD_LINES_MASK            0xfffu
#define XTHD_PIPE_RASTER_FIELD_LINES_INPLACE (XTHD_PIPE_RASTER_FIELD_LINES_MASK << XTHD_PIPE_RASTER_FIELD_LINES_SHIFT)
#define XTHD_PIPE_RASTER_LINE_WORDS_SHIFT            0 /* established */
#define XTHD_PIPE_RASTER_LINE_WORDS_MASK             0xfffu
#define XTHD_PIPE_RASTER_LINE_WORDS_INPLACE (XTHD_PIPE_RASTER_LINE_WORDS_MASK << XTHD_PIPE_RASTER_LINE_WORDS_SHIFT)

/*
 * Stored 0 when pipe 1's status ring is set up; inferred to reset the board's
 * write index.
 */
/* pipe1_ring_ptr_reset: w32, reset unknown; shipped kernel driver and video
 * library readings; K35X .text 0x3dec */
#define XTHD_PIPE1_RING_PTR_RESET_OFFSET             0x800044u /* established */

/*
 * Stored 0 at the start of a pipe 1 transfer.
 */
/* pipe1_reset_word: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0xa03c */
#define XTHD_PIPE1_RESET_WORD_OFFSET                 0x80004cu /* established */

/*
 * Stored 0 when pipe 0's status ring is set up; inferred to reset the board's
 * write index.
 */
/* pipe0_ring_ptr_reset: w32, reset unknown; shipped kernel driver and video
 * library readings; K35X .text 0x3dec */
#define XTHD_PIPE0_RING_PTR_RESET_OFFSET             0x800054u /* established */

/*
 * Stored 0 at the start of a pipe 0 transfer.
 */
/* pipe0_reset_word: w32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0xa03c */
#define XTHD_PIPE0_RESET_WORD_OFFSET                 0x80005cu /* established */

/*
 * Identity of the loaded GIF image: the upper 24 bits spell GIF, the low byte
 * is a version.
 */
/* gif_ident: r32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x3dec */
#define XTHD_GIF_IDENT_OFFSET                        0x800064u /* established */
#define XTHD_GIF_IDENT_MAGIC_SHIFT                   8 /* established */
#define XTHD_GIF_IDENT_MAGIC_MASK                    0xffffffu
#define XTHD_GIF_IDENT_MAGIC_INPLACE (XTHD_GIF_IDENT_MAGIC_MASK << XTHD_GIF_IDENT_MAGIC_SHIFT)
#define XTHD_GIF_IDENT_VERSION_SHIFT                 0 /* established */
#define XTHD_GIF_IDENT_VERSION_MASK                  0xffu
#define XTHD_GIF_IDENT_VERSION_INPLACE (XTHD_GIF_IDENT_VERSION_MASK << XTHD_GIF_IDENT_VERSION_SHIFT)

/*
 * Stored 0 when the board's time counter is synchronised with the host's.
 */
/* ust_msc_counter: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0x56e0 */
#define XTHD_UST_MSC_COUNTER_OFFSET                  0x80006cu /* established */

/*
 * Packer word; the library stores 0x1f001f.
 */
/* pack_r0800: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_PACK_R0800_OFFSET                       0x800804u /* established */

/*
 * Input transfer size: the library stores (count - 1) | 0x1f0000 before each
 * input transfer.
 */
/* pack_r0808: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e7f80 */
#define XTHD_PACK_R0808_OFFSET                       0x80080cu /* established */

/*
 * Packer word; the library stores 0x1f0008.
 */
/* pack_r0810: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_PACK_R0810_OFFSET                       0x800814u /* established */

/*
 * Packer miscellaneous select; the library stores 1.
 */
/* pack_misc_sel: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_PACK_MISC_SEL_OFFSET                    0x800824u /* established */

/*
 * Packer word; 0xd00 for a main board suffix below 2, or suffix 2 with a
 * revision below D, otherwise 0x1000.
 */
/* pack_r0840: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_PACK_R0840_OFFSET                       0x800844u /* established */

/*
 * Packer word; the same value as 0x800844.
 */
/* pack_r0848: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_PACK_R0848_OFFSET                       0x80084cu /* established */

/*
 * Packer word; the library stores 0xd00.
 */
/* pack_r0850: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_PACK_R0850_OFFSET                       0x800854u /* established */

/*
 * Unpacker word; the library stores 0x1600008.
 */
/* unpack_r1000: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_UNPACK_R1000_OFFSET                     0x801004u /* established */

/*
 * Unpacker word; the library stores 0x32001f.
 */
/* unpack_r1008: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_UNPACK_R1008_OFFSET                     0x80100cu /* established */

/*
 * Unpacker miscellaneous select; the library stores 0x0fffe0f9.
 */
/* unpack_misc_sel: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_UNPACK_MISC_SEL_OFFSET                  0x80101cu /* established */

/*
 * Unpacker word; 0xd00 for a main board suffix below 2, or suffix 2 with a
 * revision below D, otherwise 0x1000.
 */
/* unpack_r1040: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_UNPACK_R1040_OFFSET                     0x801044u /* established */

/*
 * Unpacker word; the library stores 0xd00.
 */
/* unpack_r1048: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53e4ce0 */
#define XTHD_UNPACK_R1048_OFFSET                     0x80104cu /* established */

/*
 * Video input control. Initialised to 0x380 and then bit 7 cleared.
 */
/* vif_control: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ea430 and 0x53ea6d0 */
#define XTHD_VIF_CONTROL_OFFSET                      0x801804u /* established */
#define XTHD_VIF_CONTROL_TIMING_FLAG_SHIFT           10 /* inferred */
#define XTHD_VIF_CONTROL_TIMING_FLAG_MASK            0x1u
#define XTHD_VIF_CONTROL_TIMING_FLAG_INPLACE (XTHD_VIF_CONTROL_TIMING_FLAG_MASK << XTHD_VIF_CONTROL_TIMING_FLAG_SHIFT)
#define XTHD_VIF_CONTROL_CONST_8_9_SHIFT             8 /* unknown */
#define XTHD_VIF_CONTROL_CONST_8_9_MASK              0x3u
#define XTHD_VIF_CONTROL_CONST_8_9_INPLACE (XTHD_VIF_CONTROL_CONST_8_9_MASK << XTHD_VIF_CONTROL_CONST_8_9_SHIFT)
#define XTHD_VIF_CONTROL_BIT7_SHIFT                  7 /* established */
#define XTHD_VIF_CONTROL_BIT7_MASK                   0x1u
#define XTHD_VIF_CONTROL_BIT7_INPLACE (XTHD_VIF_CONTROL_BIT7_MASK << XTHD_VIF_CONTROL_BIT7_SHIFT)
#define XTHD_VIF_CONTROL_SYNC_SOURCE_SHIFT           4 /* inferred */
#define XTHD_VIF_CONTROL_SYNC_SOURCE_MASK            0x3u
#define XTHD_VIF_CONTROL_SYNC_SOURCE_INPLACE (XTHD_VIF_CONTROL_SYNC_SOURCE_MASK << XTHD_VIF_CONTROL_SYNC_SOURCE_SHIFT)
#define XTHD_VIF_CONTROL_BIT1_SHIFT                  1 /* inferred */
#define XTHD_VIF_CONTROL_BIT1_MASK                   0x1u
#define XTHD_VIF_CONTROL_BIT1_INPLACE (XTHD_VIF_CONTROL_BIT1_MASK << XTHD_VIF_CONTROL_BIT1_SHIFT)
#define XTHD_VIF_CONTROL_BIT0_SHIFT                  0 /* unknown */
#define XTHD_VIF_CONTROL_BIT0_MASK                   0x1u
#define XTHD_VIF_CONTROL_BIT0_INPLACE (XTHD_VIF_CONTROL_BIT0_MASK << XTHD_VIF_CONTROL_BIT0_SHIFT)

/*
 * Bit 0 enables video input; the kernel shadows it.
 */
/* vif_enable: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0xa03c */
#define XTHD_VIF_ENABLE_OFFSET                       0x80180cu /* established */
#define XTHD_VIF_ENABLE_ENABLE_SHIFT                 0 /* established */
#define XTHD_VIF_ENABLE_ENABLE_MASK                  0x1u
#define XTHD_VIF_ENABLE_ENABLE_INPLACE (XTHD_VIF_ENABLE_ENABLE_MASK << XTHD_VIF_ENABLE_ENABLE_SHIFT)

/*
 * Input demultiplexer; initialised to 0x28.
 */
/* vif_dmux: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ea430 and 0x53ea6d0 */
#define XTHD_VIF_DMUX_OFFSET                         0x80182cu /* established */
#define XTHD_VIF_DMUX_BIT7_SHIFT                     7 /* unknown */
#define XTHD_VIF_DMUX_BIT7_MASK                      0x1u
#define XTHD_VIF_DMUX_BIT7_INPLACE (XTHD_VIF_DMUX_BIT7_MASK << XTHD_VIF_DMUX_BIT7_SHIFT)
#define XTHD_VIF_DMUX_BIT5_SHIFT                     5 /* unknown */
#define XTHD_VIF_DMUX_BIT5_MASK                      0x1u
#define XTHD_VIF_DMUX_BIT5_INPLACE (XTHD_VIF_DMUX_BIT5_MASK << XTHD_VIF_DMUX_BIT5_SHIFT)
#define XTHD_VIF_DMUX_MODE_SHIFT                     3 /* established */
#define XTHD_VIF_DMUX_MODE_MASK                      0x3u
#define XTHD_VIF_DMUX_MODE_INPLACE (XTHD_VIF_DMUX_MODE_MASK << XTHD_VIF_DMUX_MODE_SHIFT)
#define XTHD_VIF_DMUX_SELECTOR_SHIFT                 0 /* inferred */
#define XTHD_VIF_DMUX_SELECTOR_MASK                  0x7u
#define XTHD_VIF_DMUX_SELECTOR_INPLACE (XTHD_VIF_DMUX_SELECTOR_MASK << XTHD_VIF_DMUX_SELECTOR_SHIFT)

/*
 * Output control. The library initialises it to 0xd800b without a genlock
 * daughtercard and 0xc0000 with one, and holds bit 24 set while it reprograms.
 */
/* hdoc_status: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ec7d0 and 0x53ece50 */
#define XTHD_HDOC_STATUS_OFFSET                      0x802004u /* established */
#define XTHD_HDOC_STATUS_HOLD_OFF_SHIFT              24 /* established */
#define XTHD_HDOC_STATUS_HOLD_OFF_MASK               0x1u
#define XTHD_HDOC_STATUS_HOLD_OFF_INPLACE (XTHD_HDOC_STATUS_HOLD_OFF_MASK << XTHD_HDOC_STATUS_HOLD_OFF_SHIFT)
#define XTHD_HDOC_STATUS_E_TO_E_SHIFT                23 /* inferred */
#define XTHD_HDOC_STATUS_E_TO_E_MASK                 0x1u
#define XTHD_HDOC_STATUS_E_TO_E_INPLACE (XTHD_HDOC_STATUS_E_TO_E_MASK << XTHD_HDOC_STATUS_E_TO_E_SHIFT)
#define XTHD_HDOC_STATUS_BIT22_SHIFT                 22 /* unknown */
#define XTHD_HDOC_STATUS_BIT22_MASK                  0x1u
#define XTHD_HDOC_STATUS_BIT22_INPLACE (XTHD_HDOC_STATUS_BIT22_MASK << XTHD_HDOC_STATUS_BIT22_SHIFT)
#define XTHD_HDOC_STATUS_SYNC_SEL_17_SHIFT           17 /* inferred */
#define XTHD_HDOC_STATUS_SYNC_SEL_17_MASK            0x1u
#define XTHD_HDOC_STATUS_SYNC_SEL_17_INPLACE (XTHD_HDOC_STATUS_SYNC_SEL_17_MASK << XTHD_HDOC_STATUS_SYNC_SEL_17_SHIFT)
#define XTHD_HDOC_STATUS_CLOCK_SEL_16_15_SHIFT       15 /* inferred */
#define XTHD_HDOC_STATUS_CLOCK_SEL_16_15_MASK        0x3u
#define XTHD_HDOC_STATUS_CLOCK_SEL_16_15_INPLACE (XTHD_HDOC_STATUS_CLOCK_SEL_16_15_MASK << XTHD_HDOC_STATUS_CLOCK_SEL_16_15_SHIFT)
#define XTHD_HDOC_STATUS_TIMING_FLAG_SHIFT           12 /* inferred */
#define XTHD_HDOC_STATUS_TIMING_FLAG_MASK            0x1u
#define XTHD_HDOC_STATUS_TIMING_FLAG_INPLACE (XTHD_HDOC_STATUS_TIMING_FLAG_MASK << XTHD_HDOC_STATUS_TIMING_FLAG_SHIFT)
#define XTHD_HDOC_STATUS_FLAG11_SHIFT                11 /* unknown */
#define XTHD_HDOC_STATUS_FLAG11_MASK                 0x1u
#define XTHD_HDOC_STATUS_FLAG11_INPLACE (XTHD_HDOC_STATUS_FLAG11_MASK << XTHD_HDOC_STATUS_FLAG11_SHIFT)
#define XTHD_HDOC_STATUS_FLAG10_SHIFT                10 /* unknown */
#define XTHD_HDOC_STATUS_FLAG10_MASK                 0x1u
#define XTHD_HDOC_STATUS_FLAG10_INPLACE (XTHD_HDOC_STATUS_FLAG10_MASK << XTHD_HDOC_STATUS_FLAG10_SHIFT)
#define XTHD_HDOC_STATUS_FORMAT_SEL_SHIFT            7 /* established */
#define XTHD_HDOC_STATUS_FORMAT_SEL_MASK             0x7u
#define XTHD_HDOC_STATUS_FORMAT_SEL_INPLACE (XTHD_HDOC_STATUS_FORMAT_SEL_MASK << XTHD_HDOC_STATUS_FORMAT_SEL_SHIFT)
#define XTHD_HDOC_STATUS_SEL_6_5_SHIFT               5 /* established */
#define XTHD_HDOC_STATUS_SEL_6_5_MASK                0x3u
#define XTHD_HDOC_STATUS_SEL_6_5_INPLACE (XTHD_HDOC_STATUS_SEL_6_5_MASK << XTHD_HDOC_STATUS_SEL_6_5_SHIFT)
#define XTHD_HDOC_STATUS_SYNC_SEL_4_SHIFT            4 /* inferred */
#define XTHD_HDOC_STATUS_SYNC_SEL_4_MASK             0x1u
#define XTHD_HDOC_STATUS_SYNC_SEL_4_INPLACE (XTHD_HDOC_STATUS_SYNC_SEL_4_MASK << XTHD_HDOC_STATUS_SYNC_SEL_4_SHIFT)
#define XTHD_HDOC_STATUS_SYNC_SEL_3_SHIFT            3 /* inferred */
#define XTHD_HDOC_STATUS_SYNC_SEL_3_MASK             0x1u
#define XTHD_HDOC_STATUS_SYNC_SEL_3_INPLACE (XTHD_HDOC_STATUS_SYNC_SEL_3_MASK << XTHD_HDOC_STATUS_SYNC_SEL_3_SHIFT)
#define XTHD_HDOC_STATUS_CLOCK_SEL_1_0_SHIFT         0 /* inferred */
#define XTHD_HDOC_STATUS_CLOCK_SEL_1_0_MASK          0x3u
#define XTHD_HDOC_STATUS_CLOCK_SEL_1_0_INPLACE (XTHD_HDOC_STATUS_CLOCK_SEL_1_0_MASK << XTHD_HDOC_STATUS_CLOCK_SEL_1_0_SHIFT)

/*
 * Bit 0 enables video output; the kernel shadows it.
 */
/* hdoc_enable: rw32, reset unknown; shipped kernel driver and video library
 * readings; K35X .text 0xa03c */
#define XTHD_HDOC_ENABLE_OFFSET                      0x80200cu /* established */
#define XTHD_HDOC_ENABLE_ENABLE_SHIFT                0 /* established */
#define XTHD_HDOC_ENABLE_ENABLE_MASK                 0x1u
#define XTHD_HDOC_ENABLE_ENABLE_INPLACE (XTHD_HDOC_ENABLE_ENABLE_MASK << XTHD_HDOC_ENABLE_ENABLE_SHIFT)

/*
 * Output raster size.
 */
/* hdoc_format: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_FORMAT_OFFSET                      0x802014u /* established */
#define XTHD_HDOC_FORMAT_LINES_MINUS_1_SHIFT         12 /* established */
#define XTHD_HDOC_FORMAT_LINES_MINUS_1_MASK          0x7ffu
#define XTHD_HDOC_FORMAT_LINES_MINUS_1_INPLACE (XTHD_HDOC_FORMAT_LINES_MINUS_1_MASK << XTHD_HDOC_FORMAT_LINES_MINUS_1_SHIFT)
#define XTHD_HDOC_FORMAT_SAMPLES_MINUS_1_SHIFT       0 /* established */
#define XTHD_HDOC_FORMAT_SAMPLES_MINUS_1_MASK        0xfffu
#define XTHD_HDOC_FORMAT_SAMPLES_MINUS_1_INPLACE (XTHD_HDOC_FORMAT_SAMPLES_MINUS_1_MASK << XTHD_HDOC_FORMAT_SAMPLES_MINUS_1_SHIFT)

/*
 * (width + 59) in the low field, ORed with 0x3b000.
 */
/* hdoc_xcc_rden: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_XCC_RDEN_OFFSET                    0x80201cu /* established */

/*
 * (width + 8) << 12 | 4.
 */
/* hdoc_trs_hblank: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_TRS_HBLANK_OFFSET                  0x802024u /* established */
#define XTHD_HDOC_TRS_HBLANK_HBLANK_END_SHIFT        12 /* established */
#define XTHD_HDOC_TRS_HBLANK_HBLANK_END_MASK         0xfffu
#define XTHD_HDOC_TRS_HBLANK_HBLANK_END_INPLACE (XTHD_HDOC_TRS_HBLANK_HBLANK_END_MASK << XTHD_HDOC_TRS_HBLANK_HBLANK_END_SHIFT)
#define XTHD_HDOC_TRS_HBLANK_MODE_SHIFT              0 /* established */
#define XTHD_HDOC_TRS_HBLANK_MODE_MASK               0xfffu
#define XTHD_HDOC_TRS_HBLANK_MODE_INPLACE (XTHD_HDOC_TRS_HBLANK_MODE_MASK << XTHD_HDOC_TRS_HBLANK_MODE_SHIFT)

/*
 * Five words of two 11-bit line numbers: active video and vertical blanking of
 * each field, and the field bit.
 */
/* hdoc_line_regs: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450; HT */
#define XTHD_HDOC_LINE_REGS_OFFSET                   0x80202cu /* established */
#define XTHD_HDOC_LINE_REGS_COUNT                    5
#define XTHD_HDOC_LINE_REGS_STRIDE                   8
#define XTHD_HDOC_LINE_REGS_LINE1_SHIFT              11 /* established */
#define XTHD_HDOC_LINE_REGS_LINE1_MASK               0x7ffu
#define XTHD_HDOC_LINE_REGS_LINE1_INPLACE (XTHD_HDOC_LINE_REGS_LINE1_MASK << XTHD_HDOC_LINE_REGS_LINE1_SHIFT)
#define XTHD_HDOC_LINE_REGS_LINE0_SHIFT              0 /* established */
#define XTHD_HDOC_LINE_REGS_LINE0_MASK               0x7ffu
#define XTHD_HDOC_LINE_REGS_LINE0_INPLACE (XTHD_HDOC_LINE_REGS_LINE0_MASK << XTHD_HDOC_LINE_REGS_LINE0_SHIFT)

/*
 * The same value as 0x80201c.
 */
/* hdoc_xcc_rden2: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_XCC_RDEN2_OFFSET                   0x802054u /* established */

/*
 * Line and sample at which output resynchronises.
 */
/* hdoc_resync: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53f0110 */
#define XTHD_HDOC_RESYNC_OFFSET                      0x802064u /* established */
#define XTHD_HDOC_RESYNC_LINE_SHIFT                  12 /* established */
#define XTHD_HDOC_RESYNC_LINE_MASK                   0x7ffu
#define XTHD_HDOC_RESYNC_LINE_INPLACE (XTHD_HDOC_RESYNC_LINE_MASK << XTHD_HDOC_RESYNC_LINE_SHIFT)
#define XTHD_HDOC_RESYNC_SAMPLE_SHIFT                0 /* established */
#define XTHD_HDOC_RESYNC_SAMPLE_MASK                 0xfffu
#define XTHD_HDOC_RESYNC_SAMPLE_INPLACE (XTHD_HDOC_RESYNC_SAMPLE_MASK << XTHD_HDOC_RESYNC_SAMPLE_SHIFT)

/*
 * Resynchronisation window end, 7 samples after the resync point.
 */
/* hdoc_resync_wndw: rw32, reset unknown; shipped kernel driver and video
 * library readings; L 0x53f0110 */
#define XTHD_HDOC_RESYNC_WNDW_OFFSET                 0x80206cu /* established */
#define XTHD_HDOC_RESYNC_WNDW_LINE_SHIFT             12 /* established */
#define XTHD_HDOC_RESYNC_WNDW_LINE_MASK              0x7ffu
#define XTHD_HDOC_RESYNC_WNDW_LINE_INPLACE (XTHD_HDOC_RESYNC_WNDW_LINE_MASK << XTHD_HDOC_RESYNC_WNDW_LINE_SHIFT)
#define XTHD_HDOC_RESYNC_WNDW_SAMPLE_SHIFT           0 /* established */
#define XTHD_HDOC_RESYNC_WNDW_SAMPLE_MASK            0xfffu
#define XTHD_HDOC_RESYNC_WNDW_SAMPLE_INPLACE (XTHD_HDOC_RESYNC_WNDW_SAMPLE_MASK << XTHD_HDOC_RESYNC_WNDW_SAMPLE_SHIFT)

/*
 * (width + 2) | 0x2000.
 */
/* hdoc_data_rden: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_DATA_RDEN_OFFSET                   0x802074u /* established */
#define XTHD_HDOC_DATA_RDEN_MODE_SHIFT               12 /* established */
#define XTHD_HDOC_DATA_RDEN_MODE_MASK                0x3u
#define XTHD_HDOC_DATA_RDEN_MODE_INPLACE (XTHD_HDOC_DATA_RDEN_MODE_MASK << XTHD_HDOC_DATA_RDEN_MODE_SHIFT)
#define XTHD_HDOC_DATA_RDEN_END_SHIFT                0 /* established */
#define XTHD_HDOC_DATA_RDEN_END_MASK                 0xfffu
#define XTHD_HDOC_DATA_RDEN_END_INPLACE (XTHD_HDOC_DATA_RDEN_END_MASK << XTHD_HDOC_DATA_RDEN_END_SHIFT)

/*
 * FIFO A write enable timing; the library stores 0x44.
 */
/* hdoc_fifoa_wen: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_FIFOA_WEN_OFFSET                   0x80207cu /* established */

/*
 * FIFO B write enable timing; the library stores 0x2046.
 */
/* hdoc_fifob_wen: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53eb450 */
#define XTHD_HDOC_FIFOB_WEN_OFFSET                   0x802084u /* established */

/*
 * Input converter control 0; written by the library after loading the image.
 */
/* ixcc_control0: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ea100; HT */
#define XTHD_IXCC_CONTROL0_OFFSET                    0x802804u /* established */
#define XTHD_IXCC_CONTROL0_STORAGE_SHIFT             0 /* established */
#define XTHD_IXCC_CONTROL0_STORAGE_MASK              0x1ffu
#define XTHD_IXCC_CONTROL0_STORAGE_INPLACE (XTHD_IXCC_CONTROL0_STORAGE_MASK << XTHD_IXCC_CONTROL0_STORAGE_SHIFT)

/*
 * Input converter control 1.
 */
/* ixcc_control1: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ea100; HT */
#define XTHD_IXCC_CONTROL1_OFFSET                    0x80280cu /* established */
#define XTHD_IXCC_CONTROL1_STORAGE_SHIFT             0 /* established */
#define XTHD_IXCC_CONTROL1_STORAGE_MASK              0xffu
#define XTHD_IXCC_CONTROL1_STORAGE_INPLACE (XTHD_IXCC_CONTROL1_STORAGE_MASK << XTHD_IXCC_CONTROL1_STORAGE_SHIFT)

/*
 * Lookup-table load control: 0, 8, component code ORed with 0x10, 8192 data
 * words, then 8 and 0.
 */
/* ixcc_lut_control: rw32, reset unknown; shipped kernel driver and video
 * library readings; L 0x53edaf0; HT */
#define XTHD_IXCC_LUT_CONTROL_OFFSET                 0x802814u /* established */
#define XTHD_IXCC_LUT_CONTROL_STORAGE_SHIFT          0 /* established */
#define XTHD_IXCC_LUT_CONTROL_STORAGE_MASK           0x1fu
#define XTHD_IXCC_LUT_CONTROL_STORAGE_INPLACE (XTHD_IXCC_LUT_CONTROL_STORAGE_MASK << XTHD_IXCC_LUT_CONTROL_STORAGE_SHIFT)

/*
 * Lookup-table data port.
 */
/* ixcc_lut_data: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53edaf0 */
#define XTHD_IXCC_LUT_DATA_OFFSET                    0x80281cu /* established */

/*
 * Output converter control 0; written by the library after loading the image.
 */
/* oxcc_control0: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ea100; HT */
#define XTHD_OXCC_CONTROL0_OFFSET                    0x803004u /* established */
#define XTHD_OXCC_CONTROL0_STORAGE_SHIFT             0 /* established */
#define XTHD_OXCC_CONTROL0_STORAGE_MASK              0x1ffu
#define XTHD_OXCC_CONTROL0_STORAGE_INPLACE (XTHD_OXCC_CONTROL0_STORAGE_MASK << XTHD_OXCC_CONTROL0_STORAGE_SHIFT)

/*
 * Output converter control 1.
 */
/* oxcc_control1: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ea100; HT */
#define XTHD_OXCC_CONTROL1_OFFSET                    0x80300cu /* established */
#define XTHD_OXCC_CONTROL1_STORAGE_SHIFT             0 /* established */
#define XTHD_OXCC_CONTROL1_STORAGE_MASK              0x3ffu
#define XTHD_OXCC_CONTROL1_STORAGE_INPLACE (XTHD_OXCC_CONTROL1_STORAGE_MASK << XTHD_OXCC_CONTROL1_STORAGE_SHIFT)

/*
 * Lookup-table load control: 0, 8, component code ORed with 0x10, 8192 data
 * words, then 8 and 0.
 */
/* oxcc_lut_control: rw32, reset unknown; shipped kernel driver and video
 * library readings; L 0x53edaf0; HT */
#define XTHD_OXCC_LUT_CONTROL_OFFSET                 0x803014u /* established */
#define XTHD_OXCC_LUT_CONTROL_STORAGE_SHIFT          0 /* established */
#define XTHD_OXCC_LUT_CONTROL_STORAGE_MASK           0x1fu
#define XTHD_OXCC_LUT_CONTROL_STORAGE_INPLACE (XTHD_OXCC_LUT_CONTROL_STORAGE_MASK << XTHD_OXCC_LUT_CONTROL_STORAGE_SHIFT)

/*
 * Lookup-table data port.
 */
/* oxcc_lut_data: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53edaf0 */
#define XTHD_OXCC_LUT_DATA_OFFSET                    0x80301cu /* established */

/*
 * Data of the indirect register file on the genlock daughtercard; 8 bits are
 * used, wider values take two indexes.
 */
/* hint_data: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ef840 and 0x53ef8e0 */
#define XTHD_HINT_DATA_OFFSET                        0x803804u /* established */
#define XTHD_HINT_DATA_VALUE_SHIFT                   0 /* established */
#define XTHD_HINT_DATA_VALUE_MASK                    0xffu
#define XTHD_HINT_DATA_VALUE_INPLACE (XTHD_HINT_DATA_VALUE_MASK << XTHD_HINT_DATA_VALUE_SHIFT)

/*
 * Index of the indirect register file when written, stored before each data
 * access. A read is a status word: bit 0 set when a byte from the I2C
 * controller registers (indexes 128 and 129) is ready, bit 1 set when a phase
 * reading (index 13) is ready.
 */
/* hint_addr: rw32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53ef840, 0x53ef8e0, 0x53ee800 and 0x53ef030 */
#define XTHD_HINT_ADDR_OFFSET                        0x80380cu /* established */
#define XTHD_HINT_ADDR_PHASE_READY_SHIFT             1 /* established */
#define XTHD_HINT_ADDR_PHASE_READY_MASK              0x1u
#define XTHD_HINT_ADDR_PHASE_READY_INPLACE (XTHD_HINT_ADDR_PHASE_READY_MASK << XTHD_HINT_ADDR_PHASE_READY_SHIFT)
#define XTHD_HINT_ADDR_I2C_READY_SHIFT               0 /* established */
#define XTHD_HINT_ADDR_I2C_READY_MASK                0x1u
#define XTHD_HINT_ADDR_I2C_READY_INPLACE (XTHD_HINT_ADDR_I2C_READY_MASK << XTHD_HINT_ADDR_I2C_READY_SHIFT)

/*
 * Packer configuration byte port, 0x880004 plus the base of the FPGA's register
 * block, 0x800. Bytes are stored after bit 7 of 0x800804 reads 1, which the
 * library polls up to 10 times. The offset is the library's FPGA table entry.
 */
/* pack_byte_port: w32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53f1bcc, table 0x540fa38 */
#define XTHD_PACK_BYTE_PORT_OFFSET                   0x880804u /* established */

/*
 * Unpacker configuration byte port, 0x880004 plus the base of the FPGA's
 * register block, 0x1000. Bytes are stored after bit 7 of 0x801004 reads 1,
 * which the library polls up to 10 times. The offset is the library's FPGA
 * table entry.
 */
/* unpack_byte_port: w32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53f1bcc, table 0x540fa38 */
#define XTHD_UNPACK_BYTE_PORT_OFFSET                 0x881004u /* established */

/*
 * Video input formatter configuration byte port, 0x880004 plus the base of the
 * FPGA's register block, 0x1800. Bytes are stored after bit 7 of 0x801804 reads
 * 1, which the library polls up to 10 times. The offset is the library's FPGA
 * table entry.
 */
/* vif_byte_port: w32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53f1bcc, table 0x540fa38 */
#define XTHD_VIF_BYTE_PORT_OFFSET                    0x881804u /* established */

/*
 * Output controller configuration byte port, 0x880004 plus the base of the
 * FPGA's register block, 0x2000. Bytes are stored after bit 7 of 0x802004 reads
 * 1, which the library polls up to 10 times. The offset is the library's FPGA
 * table entry.
 */
/* hdoc_byte_port: w32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53f1bcc, table 0x540fa38 */
#define XTHD_HDOC_BYTE_PORT_OFFSET                   0x882004u /* established */

/*
 * Daughtercard bridge FPGA configuration byte port, 0x880004 plus the base of
 * the FPGA's register block, 0x3800. Bytes are stored after bit 7 of 0x803804
 * reads 1, which the library polls up to 10 times. The offset is the library's
 * FPGA table entry.
 */
/* bridge_byte_port: w32, reset unknown; shipped kernel driver and video library
 * readings; L 0x53f1bcc, table 0x540fa38 */
#define XTHD_BRIDGE_BYTE_PORT_OFFSET                 0x883804u /* established */

#endif /* XTHD_GEN_H */
