// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "EpdcAbi.h"
#include "Panel.h"
#include <cstddef>
#include <cstdint>
#include <sys/ioctl.h>

namespace koa3 {

// Layout of Lab126 i.MX7 EPDC v2 mxcfb_update_data on 32-bit ARM.
struct Update {
    pw3::EpdcRect region;
    uint32_t waveform, mode, marker;
    int32_t temperature;
    uint32_t flags;
    int32_t ditherMode, quantBits;
    pw3::AltBuffer alt;
    uint32_t bwWaveform, grayWaveform, pxpTimestamp, epdcTimestamp;
};

static_assert(sizeof(Update) == 88, "KOA3 update ABI changed");
static_assert(offsetof(Update, temperature) == 28, "KOA3 temperature offset changed");
static_assert(offsetof(Update, bwWaveform) == 72, "KOA3 histogram offset changed");
constexpr unsigned long SendUpdate = _IOW('F', 0x2e, Update);
constexpr int32_t PanelTemperature = 0x1000;

// The PW3 values for A2 and GL16 are different from the KOA3 logical selectors.
// The input's coordinates are relative to the currently configured framebuffer.
inline bool encodeUpdate(const pw3::PanelUpdate& plan, uint32_t marker,
                         uint32_t width, uint32_t height, Update& result)
{
    const auto& box = plan.rect;
    if (!marker || box.left < 0 || box.top < 0 || pw3::isEmpty(box) ||
        uint32_t(box.right) > width || uint32_t(box.bottom) > height)
        return false;

    uint32_t waveform;
    switch (plan.waveform) {
    case pw3::Waveform::Du: waveform = 1; break;
    case pw3::Waveform::Gc16: waveform = 2; break;
    case pw3::Waveform::Gl16: waveform = 3; break;
    case pw3::Waveform::A2: waveform = 6; break;
    default: return false;
    }

    Update update{};
    update.region = {uint32_t(box.top), uint32_t(box.left),
                     uint32_t(box.right - box.left), uint32_t(box.bottom - box.top)};
    update.waveform = update.bwWaveform = update.grayWaveform = waveform;
    update.mode = plan.full ? 1 : 0;
    update.marker = marker;
    update.temperature = PanelTemperature;
    result = update;
    return true;
}

} // namespace koa3
