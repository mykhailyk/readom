/* SPDX-License-Identifier: Apache-2.0 */
#include <hardware/power.h>
#include <log/log.h>
#include "controller.h"

static void initialize(struct power_module *module)
{
    (void)module;
}
static void interactive(struct power_module *module, int on)
{
    (void)module;
    int result = koa3_set_interactive(on);
    if (result) ALOGE("KOA3 frontlight power transition failed: %d", result);
}
static void hint(struct power_module *module, power_hint_t value, void *data)
{
    (void)module;
    (void)value;
    (void)data;
}
struct power_module HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = POWER_MODULE_API_VERSION_0_2,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = POWER_HARDWARE_MODULE_ID,
        .name = "KOA3 frontlight power",
        .author = "KOA3 local port",
    },
    .init = initialize,
    .setInteractive = interactive,
    .powerHint = hint,
};
