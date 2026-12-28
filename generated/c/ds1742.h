/* generated from devices/ds1742/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 0d1ed9886aa8b05da30e111120fc15314c7b4a106e7ed80a8228619de109b063 */
/* Dallas DS1742W nonvolatile timekeeping RAM (3.3 V, 2 KiB; fitted on a Fuel
 * board, where its role is disputed) */
#ifndef DS1742_GEN_H
#define DS1742_GEN_H

#include <stdint.h>


/*
 * Battery-backed RAM below the clock bytes. The part defines no layout inside
 * it; the device README gives the layout the Fuel L1 firmware keeps there.
 */
/* ram: rw8, space chip, reset unknown; Maxim DS1742 Y2KC datasheet 19-6715 Rev
 * 6/13, p. 2: a 2k x 8 RAM with the clock in the eight uppermost locations */
#define DS1742_RAM_OFFSET                            0x0u /* established */
#define DS1742_RAM_COUNT                             2040
#define DS1742_RAM_STRIDE                            1

/*
 * The eight clock and calendar bytes at the top of the chip. Table 2 (p. 5)
 * gives their order and bit meanings, which the device README transcribes; this
 * entry names each byte by offset only.
 */
/* clock: rw8, space chip, reset unknown; Maxim DS1742 Y2KC datasheet 19-6715
 * Rev 6/13, Table 2 register map, p. 5 (clock at 0x7f8 to 0x7ff) */
#define DS1742_CLOCK_OFFSET                          0x7f8u /* established */
#define DS1742_CLOCK_COUNT                           8
#define DS1742_CLOCK_STRIDE                          1

#endif /* DS1742_GEN_H */
