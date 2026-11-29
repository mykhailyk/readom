// SPDX-License-Identifier: Apache-2.0
#include "Update.h"
#include "mxcfb.h"
#include <cassert>
#include <cstdio>
#include <cstring>

int main()
{
    static_assert(koa3::SendUpdate == MXCFB_SEND_UPDATE, "Incorrect ioctl");
    static_assert(koa3::PanelTemperature == TEMP_USE_AUTO, "Incorrect temperature");
    static_assert(sizeof(koa3::Update) == sizeof(mxcfb_update_data), "Incorrect payload size");
    static_assert(pw3::WaitUpdate == MXCFB_WAIT_FOR_UPDATE_COMPLETE, "Incorrect wait ioctl");

    constexpr uint32_t width = 1264, height = 1680, marker = 91;
    const struct {
        pw3::Waveform input;
        uint32_t wire;
    } modes[] = {
        {pw3::Waveform::Du, WAVEFORM_MODE_DU},
        {pw3::Waveform::Gc16, WAVEFORM_MODE_GC16},
        {pw3::Waveform::Gl16, WAVEFORM_MODE_GL16},
        {pw3::Waveform::A2, WAVEFORM_MODE_A2},
    };
    for (const auto& mode : modes) {
        for (bool full : {false, true}) {
            const pw3::Rect box = full ? pw3::Rect{0, 0, width, height}
                                       : pw3::Rect{9, 23, 1264, 1680};
            koa3::Update update;
            std::memset(&update, 0xff, sizeof(update));
            assert(koa3::encodeUpdate({box, mode.input, full}, marker, width, height, update));
            mxcfb_update_data expected{};
            expected.update_region = {uint32_t(box.top), uint32_t(box.left),
                                      width - uint32_t(box.left), height - uint32_t(box.top)};
            expected.waveform_mode = mode.wire;
            expected.update_mode = full ? UPDATE_MODE_FULL : UPDATE_MODE_PARTIAL;
            expected.update_marker = marker;
            expected.temp = TEMP_USE_AUTO;
            expected.hist_bw_waveform_mode = expected.hist_gray_waveform_mode = mode.wire;
            assert(std::memcmp(&update, &expected, sizeof(update)) == 0);
        }
    }

    koa3::Update update{};
    const auto waveform = pw3::Waveform::Gc16;
    const pw3::PanelUpdate invalid[] = {
        {{-1, 0, 10, 10}, waveform, false},
        {{0, -1, 10, 10}, waveform, false},
        {{0, 0, 0, 10}, waveform, false},
        {{10, 10, 7, 8}, waveform, false},
        {{0, 0, 1265, 10}, waveform, false},
        {{0, 0, 10, 1681}, waveform, false},
        {{0, 0, 10, 10}, static_cast<pw3::Waveform>(257), false},
    };
    update.marker = marker;
    for (const auto& plan : invalid)
        assert(!koa3::encodeUpdate(plan, 1, width, height, update));
    assert(!koa3::encodeUpdate({{0, 0, 10, 10}, waveform, false}, 0, width, height, update));
    assert(update.marker == marker);

    // Feed the existing Readom planner into the KOA3 encoder. The simulated
    // framebuffer has padding at the end of every row.
    constexpr size_t stride = width + 32;
    pw3::Panel panel(width, height);
    std::vector<uint8_t> framebuffer(stride * height, 0x5a);
    std::vector<pw3::PanelUpdate> updates;
    const pw3::Rect pixel{9, 23, 10, 24};
    std::memset(panel.canvas(), 255, size_t(width) * height);
    panel.present(&pixel, 1, framebuffer.data(), stride, &updates, true);
    assert(updates.size() == 1);
    assert(koa3::encodeUpdate(updates.front(), 1, width, height, update));
    assert(update.waveform == WAVEFORM_MODE_GC16 && update.mode == UPDATE_MODE_FULL);
    assert(update.region.width == width && update.region.height == height);

    const size_t canvasPosition = size_t(pixel.top) * width + pixel.left;
    const size_t fbPosition = size_t(pixel.top) * stride + pixel.left;
    const auto verifyPixel = [&](uint8_t luma, uint32_t wanted, uint32_t marker) {
        updates.clear();
        panel.canvas()[canvasPosition] = luma;
        panel.present(&pixel, 1, framebuffer.data(), stride, &updates, true);
        assert(updates.size() == 1);
        assert(koa3::encodeUpdate(updates.front(), marker, width, height, update));
        assert(update.waveform == wanted && update.mode == UPDATE_MODE_PARTIAL);
        assert(update.region.top == 23 && update.region.left == 9);
        assert(update.region.width == 1 && update.region.height == 1);
        assert(framebuffer[fbPosition] == panel.level(luma));
        assert(framebuffer[size_t(pixel.top) * stride + width] == 0x5a);
    };
    verifyPixel(0, WAVEFORM_MODE_A2, 2);
    verifyPixel(128, WAVEFORM_MODE_GL16, 3);
    std::puts("KOA3 EPDC: ioctl bytes, bounds and Readom planner integration verified");
}
