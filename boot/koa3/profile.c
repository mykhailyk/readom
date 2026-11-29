/* SPDX-License-Identifier: GPL-2.0-only */
/* KOA3 5.18.2.1.1 measurements, not a validated handoff procedure. */
#include "contract.h"
const struct koa2_range koa2_measured_ram[KOA2_MEASURED_RAM_COUNT] = {
    {0x80000000u, 0x1c000000u},
    {0x9c500000u, 0x03b00000u}
};
const struct koa2_range koa2_measured_excluded[KOA2_MEASURED_EXCLUDED_COUNT] = {
    {0x80000000u, 0x00c1a000u}, /* Kernel data end 0x80c19e4b, page rounded. */
    {0x9be00000u, 0x00080000u}, /* Exact Amazon printk.c, LOG_GOAL_SIZE x 2. */
    {0x9bf00000u, 0x00100000u}, /* Ramoops, retain until independently verified. */
    {0x9c000000u, 0x00500000u}, /* Runtime DT: epdc_reserved, no-map. */
    {0x9d68a000u, 0x0000d000u}, /* DT reservation plus full FDT size, rounded. */
    {0x9d69a000u, 0x00551a00u}, /* Runtime FDT initrd reservation. */
    {0x9ffc0000u, 0x00040000u}  /* Running config: Falcon storage BIOS + BIOS. */
};
