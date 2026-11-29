// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "Update.h"
#include <linux/fb.h>

namespace koa3 {

// Contract for the KOA3 Android driver. The two flags attest that a waveform
// identified for this panel is loaded and the EPDC has completed startup.
inline bool validStartup(const pw3::EpdcAndroidInfo& info, const fb_var_screeninfo& screen)
{
    const bool geometry = (info.xres == 1264 && info.yres == 1680) ||
                          (info.xres == 1680 && info.yres == 1264);
    if (!geometry || info.xres != screen.xres || info.yres != screen.yres ||
        info.rotate > FB_ROTATE_CCW || info.rotate != screen.rotate ||
        info.version != 1 || info.size != sizeof(info) || info.flags != 3 ||
        !info.modeVersion || info.gc16Mode != 2 ||
        info.temperatureAuto != uint32_t(PanelTemperature) ||
        info.modeCount <= info.gc16Mode || info.modeCount > 256)
        return false;
    for (const auto field : info.reserved)
        if (field) return false;
    return true;
}

} // namespace koa3
