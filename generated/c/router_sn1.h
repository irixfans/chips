/* generated from devices/router_sn1/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 8fff081a5929348a3241d9f5d52dfbe7b6e26d4eef01273a6b75c10ffe717bc4 */
/* SN1 network router: port block, local routing table and remote reset mask
 * (public header positions) */
#ifndef ROUTER_SN1_GEN_H
#define ROUTER_SN1_GEN_H

#include <stdint.h>


/*
 * Port parameters (RR_PORT_PARMS). Field positions as SGI's router dump utility
 * decodes them; the diagnostic requires 0x0f001bf0 after a local reset.
 */
/* port_parms: rw64, reset unknown */
#define ROUTER_SN1_PORT_PARMS_OFFSET                 0x0u /* established */
#define ROUTER_SN1_PORT_PARMS_MIP_RESET_ENABLE_SHIFT 29 /* established */
#define ROUTER_SN1_PORT_PARMS_MIP_RESET_ENABLE_MASK  0x1ull
#define ROUTER_SN1_PORT_PARMS_MIP_RESET_ENABLE_INPLACE (ROUTER_SN1_PORT_PARMS_MIP_RESET_ENABLE_MASK << ROUTER_SN1_PORT_PARMS_MIP_RESET_ENABLE_SHIFT)
#define ROUTER_SN1_PORT_PARMS_BARRIER_ENABLE_SHIFT   28 /* established */
#define ROUTER_SN1_PORT_PARMS_BARRIER_ENABLE_MASK    0x1ull
#define ROUTER_SN1_PORT_PARMS_BARRIER_ENABLE_INPLACE (ROUTER_SN1_PORT_PARMS_BARRIER_ENABLE_MASK << ROUTER_SN1_PORT_PARMS_BARRIER_ENABLE_SHIFT)
#define ROUTER_SN1_PORT_PARMS_DEADLOCK_TIMEOUT_SHIFT 24 /* established */
#define ROUTER_SN1_PORT_PARMS_DEADLOCK_TIMEOUT_MASK  0xfull
#define ROUTER_SN1_PORT_PARMS_DEADLOCK_TIMEOUT_INPLACE (ROUTER_SN1_PORT_PARMS_DEADLOCK_TIMEOUT_MASK << ROUTER_SN1_PORT_PARMS_DEADLOCK_TIMEOUT_SHIFT)
#define ROUTER_SN1_PORT_PARMS_PORT_MATE_SHIFT        21 /* established */
#define ROUTER_SN1_PORT_PARMS_PORT_MATE_MASK         0x7ull
#define ROUTER_SN1_PORT_PARMS_PORT_MATE_INPLACE (ROUTER_SN1_PORT_PARMS_PORT_MATE_MASK << ROUTER_SN1_PORT_PARMS_PORT_MATE_SHIFT)
#define ROUTER_SN1_PORT_PARMS_HIST_ENABLE_SHIFT      20 /* established */
#define ROUTER_SN1_PORT_PARMS_HIST_ENABLE_MASK       0x1ull
#define ROUTER_SN1_PORT_PARMS_HIST_ENABLE_INPLACE (ROUTER_SN1_PORT_PARMS_HIST_ENABLE_MASK << ROUTER_SN1_PORT_PARMS_HIST_ENABLE_SHIFT)
#define ROUTER_SN1_PORT_PARMS_HIST_SELECT_SHIFT      18 /* established */
#define ROUTER_SN1_PORT_PARMS_HIST_SELECT_MASK       0x3ull
#define ROUTER_SN1_PORT_PARMS_HIST_SELECT_INPLACE (ROUTER_SN1_PORT_PARMS_HIST_SELECT_MASK << ROUTER_SN1_PORT_PARMS_HIST_SELECT_SHIFT)
#define ROUTER_SN1_PORT_PARMS_DAMQ_VC_SELECT_SHIFT   16 /* established */
#define ROUTER_SN1_PORT_PARMS_DAMQ_VC_SELECT_MASK    0x3ull
#define ROUTER_SN1_PORT_PARMS_DAMQ_VC_SELECT_INPLACE (ROUTER_SN1_PORT_PARMS_DAMQ_VC_SELECT_MASK << ROUTER_SN1_PORT_PARMS_DAMQ_VC_SELECT_SHIFT)
#define ROUTER_SN1_PORT_PARMS_NULL_TIMEOUT_SHIFT     10 /* established */
#define ROUTER_SN1_PORT_PARMS_NULL_TIMEOUT_MASK      0x3full
#define ROUTER_SN1_PORT_PARMS_NULL_TIMEOUT_INPLACE (ROUTER_SN1_PORT_PARMS_NULL_TIMEOUT_MASK << ROUTER_SN1_PORT_PARMS_NULL_TIMEOUT_SHIFT)
#define ROUTER_SN1_PORT_PARMS_MAX_BURST_SHIFT        0 /* established */
#define ROUTER_SN1_PORT_PARMS_MAX_BURST_MASK         0x3ffull
#define ROUTER_SN1_PORT_PARMS_MAX_BURST_INPLACE (ROUTER_SN1_PORT_PARMS_MAX_BURST_MASK << ROUTER_SN1_PORT_PARMS_MAX_BURST_SHIFT)

/*
 * Port LLP channel test (RR_CHANNEL_TEST). Field positions as SGI's router dump
 * utility decodes them; SGI's router diagnostic reads back bit 54 and bits
 * 27:0. Write effects are unknown.
 */
/* channel_test: rw64, reset unknown */
#define ROUTER_SN1_CHANNEL_TEST_OFFSET               0x10u /* established */
#define ROUTER_SN1_CHANNEL_TEST_ERR_CAPTURE_SHIFT    54 /* established */
#define ROUTER_SN1_CHANNEL_TEST_ERR_CAPTURE_MASK     0x1ull
#define ROUTER_SN1_CHANNEL_TEST_ERR_CAPTURE_INPLACE (ROUTER_SN1_CHANNEL_TEST_ERR_CAPTURE_MASK << ROUTER_SN1_CHANNEL_TEST_ERR_CAPTURE_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_CLEAR_SHIFT          53 /* established */
#define ROUTER_SN1_CHANNEL_TEST_CLEAR_MASK           0x1ull
#define ROUTER_SN1_CHANNEL_TEST_CLEAR_INPLACE (ROUTER_SN1_CHANNEL_TEST_CLEAR_MASK << ROUTER_SN1_CHANNEL_TEST_CLEAR_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_FLIT_SHIFT           50 /* established */
#define ROUTER_SN1_CHANNEL_TEST_FLIT_MASK            0x7ull
#define ROUTER_SN1_CHANNEL_TEST_FLIT_INPLACE (ROUTER_SN1_CHANNEL_TEST_FLIT_MASK << ROUTER_SN1_CHANNEL_TEST_FLIT_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_CB_ERR_SHIFT         49 /* established */
#define ROUTER_SN1_CHANNEL_TEST_CB_ERR_MASK          0x1ull
#define ROUTER_SN1_CHANNEL_TEST_CB_ERR_INPLACE (ROUTER_SN1_CHANNEL_TEST_CB_ERR_MASK << ROUTER_SN1_CHANNEL_TEST_CB_ERR_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_VALID_SHIFT          48 /* established */
#define ROUTER_SN1_CHANNEL_TEST_VALID_MASK           0x1ull
#define ROUTER_SN1_CHANNEL_TEST_VALID_INPLACE (ROUTER_SN1_CHANNEL_TEST_VALID_MASK << ROUTER_SN1_CHANNEL_TEST_VALID_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_DATA_SHIFT           28 /* established */
#define ROUTER_SN1_CHANNEL_TEST_DATA_MASK            0xfffffull
#define ROUTER_SN1_CHANNEL_TEST_DATA_INPLACE (ROUTER_SN1_CHANNEL_TEST_DATA_MASK << ROUTER_SN1_CHANNEL_TEST_DATA_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_MASK_SHIFT           20 /* established */
#define ROUTER_SN1_CHANNEL_TEST_MASK_MASK            0xffull
#define ROUTER_SN1_CHANNEL_TEST_MASK_INPLACE (ROUTER_SN1_CHANNEL_TEST_MASK_MASK << ROUTER_SN1_CHANNEL_TEST_MASK_SHIFT)
#define ROUTER_SN1_CHANNEL_TEST_SEED_SHIFT           0 /* established */
#define ROUTER_SN1_CHANNEL_TEST_SEED_MASK            0xfffffull
#define ROUTER_SN1_CHANNEL_TEST_SEED_INPLACE (ROUTER_SN1_CHANNEL_TEST_SEED_MASK << ROUTER_SN1_CHANNEL_TEST_SEED_SHIFT)

/*
 * Remote reset mask of one port (RR_RESET_MASK, 0x18 from the port base). Bit L
 * minus 1 is the reset-allowed bit for link L (RRM_RESETOK). The header names
 * the bit but not what a reset does with it. The kernel code that reads it is
 * in the router census.
 */
/* reset_mask: rw64, reset unknown; Linux v2.5.0 ia64 SN router header
 * (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT,
 * RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) */
#define ROUTER_SN1_RESET_MASK_OFFSET                 0x18u /* established */

/*
 * Local routing table of one port: entry x sits at 0x200 plus 8 times x from
 * the port base (RR_LOCAL_TABLE). The header defines eight 3-bit fields, one
 * per link. SGI's router diagnostic requires bits above 11 to read zero
 * (inferred for the silicon), so link4 to link8 are header positions the part
 * does not store. The header gives no meaning for a field value, and the 4-bit
 * stride leaves bits 31 to 63 unnamed. The PROM writes a whole 4-bit value into
 * each field slot, so firmware uses bit 3 of a slot (in the unset marker 0xf)
 * though the header names only three bits. The SHub 1 PROM's table for the same
 * part number names only three slots (devices/router_nl3), so the link1 to
 * link8 reading of the header macro is doubtful. Reset unknown.
 */
/* local_table: rw64, reset unknown; Linux v2.5.0 ia64 SN router header
 * (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT,
 * RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) */
#define ROUTER_SN1_LOCAL_TABLE_OFFSET                0x200u /* established */
#define ROUTER_SN1_LOCAL_TABLE_COUNT                 128
#define ROUTER_SN1_LOCAL_TABLE_STRIDE                8
#define ROUTER_SN1_LOCAL_TABLE_LINK8_SHIFT           28 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK8_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK8_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK8_MASK << ROUTER_SN1_LOCAL_TABLE_LINK8_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK7_SHIFT           24 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK7_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK7_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK7_MASK << ROUTER_SN1_LOCAL_TABLE_LINK7_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK6_SHIFT           20 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK6_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK6_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK6_MASK << ROUTER_SN1_LOCAL_TABLE_LINK6_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK5_SHIFT           16 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK5_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK5_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK5_MASK << ROUTER_SN1_LOCAL_TABLE_LINK5_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK4_SHIFT           12 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK4_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK4_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK4_MASK << ROUTER_SN1_LOCAL_TABLE_LINK4_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK3_SHIFT           8 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK3_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK3_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK3_MASK << ROUTER_SN1_LOCAL_TABLE_LINK3_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK2_SHIFT           4 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK2_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK2_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK2_MASK << ROUTER_SN1_LOCAL_TABLE_LINK2_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK1_SHIFT           0 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK1_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK1_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK1_MASK << ROUTER_SN1_LOCAL_TABLE_LINK1_SHIFT)

#define ROUTER_SN1_LOCAL_ENTRIES                     0x80u /* established */
#define ROUTER_SN1_MAX_PORTS                         0x8u /* established */
#define ROUTER_SN1_META_ENTRIES                      0x10u /* established */
#define ROUTER_SN1_RTABLE_FIELD_BITS                 0x3u /* established */
#define ROUTER_SN1_RTABLE_FIELD_STRIDE_BITS          0x4u /* established */

#endif /* ROUTER_SN1_GEN_H */
