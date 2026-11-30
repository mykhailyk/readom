LOCAL_PATH := $(call my-dir)
ifeq ($(TARGET_DEVICE),koa3)
ifeq ($(strip $(KOA3_FRONTLIGHT_CALIBRATION)),)
$(error Set KOA3_FRONTLIGHT_CALIBRATION to the locally verified calibration.bin)
endif
include $(CLEAR_VARS)
LOCAL_MODULE := libkoa3_frontlight
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := controller.c
LOCAL_SHARED_LIBRARIES := libcutils
LOCAL_CFLAGS := -std=c11 -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := lights.koa3
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := lights.c
LOCAL_SHARED_LIBRARIES := libkoa3_frontlight
LOCAL_HEADER_LIBRARIES := libhardware_headers
LOCAL_CFLAGS := -std=c11 -Wall -Wextra -Werror
LOCAL_REQUIRED_MODULES := koa3-frontlight.bin
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := power.koa3
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := power.c
LOCAL_SHARED_LIBRARIES := libkoa3_frontlight liblog
LOCAL_HEADER_LIBRARIES := libhardware_headers
LOCAL_CFLAGS := -std=c11 -Wall -Wextra -Werror -DLOG_TAG=\"KOA3Power\"
include $(BUILD_SHARED_LIBRARY)

ifneq ($(strip $(KOA3_FRONTLIGHT_CALIBRATION)),)
include $(CLEAR_VARS)
LOCAL_MODULE := koa3-frontlight.bin
LOCAL_MODULE_CLASS := ETC
LOCAL_PROPRIETARY_MODULE := true
LOCAL_PREBUILT_MODULE_FILE := $(KOA3_FRONTLIGHT_CALIBRATION)
include $(BUILD_PREBUILT)
endif
endif
