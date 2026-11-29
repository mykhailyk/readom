LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := gralloc.pw3
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := gralloc.cpp mapper.cpp framebuffer.cpp ../epdc/Panel.cpp ../epdc/Tone.cpp ../epdc/Luma.cpp \
    ../epdc/Dither.cpp ../epdc/Picture.cpp ../epdc/SleepText.cpp
LOCAL_SHARED_LIBRARIES := liblog libcutils
LOCAL_HEADER_LIBRARIES := libhardware_headers
# LOCAL_CPP_FEATURES is an NDK-build variable; AOSP 8.1 needs the flag here.
LOCAL_CPPFLAGS := -std=c++11 -fexceptions
LOCAL_CFLAGS := -Wno-missing-field-initializers
ifeq ($(TARGET_DEVICE),koa3)
LOCAL_MODULE := gralloc.koa3
LOCAL_CPPFLAGS += -DREADOM_KOA3_EPDC
LOCAL_C_INCLUDES += $(LOCAL_PATH)/../epdc
LOCAL_CFLAGS += -DLOG_TAG=\"KOA3Gralloc\"
else
LOCAL_CFLAGS += -DLOG_TAG=\"PW3Gralloc\"
endif
include $(BUILD_SHARED_LIBRARY)
