/* generated from devices/heart/registers-extra.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 b088b84eb6c08ced5866997aaf51898f426246d12f48feebab8869c0e472cc03 */
/* HEART registers outside the census */
#ifndef HEART_GEN_H
#define HEART_GEN_H

#include <stdint.h>


/* sdram_mode: w64, reset unknown */
#define HEART_SDRAM_MODE                             0x000008 /* established */
#define HEART_SDRAM_MODE_PHYS_BANK_SHIFT             16 /* established */
#define HEART_SDRAM_MODE_PHYS_BANK_MASK              0x7ull
#define HEART_SDRAM_MODE_PHYS_BANK_INPLACE (HEART_SDRAM_MODE_PHYS_BANK_MASK << HEART_SDRAM_MODE_PHYS_BANK_SHIFT)
#define HEART_SDRAM_MODE_CAS_LATENCY_SHIFT           4 /* inferred */
#define HEART_SDRAM_MODE_CAS_LATENCY_MASK            0x7ull
#define HEART_SDRAM_MODE_CAS_LATENCY_INPLACE (HEART_SDRAM_MODE_CAS_LATENCY_MASK << HEART_SDRAM_MODE_CAS_LATENCY_SHIFT)
#define HEART_SDRAM_MODE_WRAP_TYPE_SHIFT             3 /* inferred */
#define HEART_SDRAM_MODE_WRAP_TYPE_MASK              0x1ull
#define HEART_SDRAM_MODE_WRAP_TYPE_INPLACE (HEART_SDRAM_MODE_WRAP_TYPE_MASK << HEART_SDRAM_MODE_WRAP_TYPE_SHIFT)
#define HEART_SDRAM_MODE_BURST_LENGTH_SHIFT          0 /* inferred */
#define HEART_SDRAM_MODE_BURST_LENGTH_MASK           0x7ull
#define HEART_SDRAM_MODE_BURST_LENGTH_INPLACE (HEART_SDRAM_MODE_BURST_LENGTH_MASK << HEART_SDRAM_MODE_BURST_LENGTH_SHIFT)

/* mem_ref: w64, reset unknown */
#define HEART_MEM_REF                                0x000010 /* established */
#define HEART_MEM_REF_LINES_SHIFT                    16 /* established */
#define HEART_MEM_REF_LINES_MASK                     0xfull
#define HEART_MEM_REF_LINES_INPLACE (HEART_MEM_REF_LINES_MASK << HEART_MEM_REF_LINES_SHIFT)
#define HEART_MEM_REF_PERIOD_SHIFT                   0 /* established */
#define HEART_MEM_REF_PERIOD_MASK                    0xffffull
#define HEART_MEM_REF_PERIOD_INPLACE (HEART_MEM_REF_PERIOD_MASK << HEART_MEM_REF_PERIOD_SHIFT)

/* mlan_ctl: rw64, reset unknown; OpenBSD SGI Crossbow HEART driver at
 * 7011342f6a72: one 64-bit uncached access per pulse, no other user */
#define HEART_MLAN_CTL                               0x0000b8 /* inferred */

/*
 * One bank configuration word, 32 bits, one for each bank.
 */
/* word BANK_CFG: 32 bits */
#define HEART_BANK_CFG_WIDTH                         32 /* established */
#define HEART_BANK_CFG_VALID_SHIFT                   31 /* established */
#define HEART_BANK_CFG_VALID_MASK                    0x1u
#define HEART_BANK_CFG_VALID_INPLACE (HEART_BANK_CFG_VALID_MASK << HEART_BANK_CFG_VALID_SHIFT)
#define HEART_BANK_CFG_DENSITY_SHIFT                 22 /* established */
#define HEART_BANK_CFG_DENSITY_MASK                  0x7u
#define HEART_BANK_CFG_DENSITY_INPLACE (HEART_BANK_CFG_DENSITY_MASK << HEART_BANK_CFG_DENSITY_SHIFT)
#define HEART_BANK_CFG_SIZE_SHIFT                    16 /* established */
#define HEART_BANK_CFG_SIZE_MASK                     0x3fu
#define HEART_BANK_CFG_SIZE_INPLACE (HEART_BANK_CFG_SIZE_MASK << HEART_BANK_CFG_SIZE_SHIFT)
#define HEART_BANK_CFG_BASE_SHIFT                    0 /* established */
#define HEART_BANK_CFG_BASE_MASK                     0x1ffu
#define HEART_BANK_CFG_BASE_INPLACE (HEART_BANK_CFG_BASE_MASK << HEART_BANK_CFG_BASE_SHIFT)

#define HEART_MEMCFG_ADDR_MASK                       0x1ffu /* established */
#define HEART_MEMCFG_SIZE_MASK                       0x3f0000u /* established */
#define HEART_MEMCFG_SIZE_SHIFT                      0x10u /* established */
#define HEART_MEMCFG_UNIT_SHIFT                      0x19u /* established */
/* established */
#define HEART_MEMCFG_VALID                           0x80000000u
#define HEART_MLAN_DATA_SHIFT                        0x2u /* inferred */
#define HEART_MLAN_DONE                              0x2u /* inferred */
#define HEART_MLAN_PULSE_SHIFT                       0xau /* inferred */
#define HEART_MLAN_SAMPLE                            0x1u /* inferred */
#define HEART_WIDGET_ERR_LOWER                       0x78u /* established */
#define HEART_WIDGET_ERR_TYPE                        0x60u /* established */
#define HEART_WIDGET_ERR_UPPER                       0x70u /* established */
#define HEART_WIDGET_RD_TIMEOUT_LATCH                0x90u /* established */
#define HEART_WIDGET_REQ_TIMEOUT                     0x28u /* established */

#endif /* HEART_GEN_H */
