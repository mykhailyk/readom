# CPU and Binder match the KOA3 device report and the Android kernel config.
TARGET_ARCH := arm
TARGET_ARCH_VARIANT := armv7-a-neon
TARGET_CPU_VARIANT := cortex-a7
TARGET_CPU_ABI := armeabi-v7a
TARGET_CPU_ABI2 := armeabi
TARGET_BOARD_PLATFORM := imx7d
TARGET_BOOTLOADER_BOARD_NAME := koa3
TARGET_USES_64_BIT_BINDER := false

# Kernel and ramdisk are packaged by the RAM boot entry.
TARGET_NO_BOOTLOADER := true
TARGET_NO_KERNEL := true
TARGET_NO_RECOVERY := true
TARGET_USES_HWC2 := false
TARGET_RUNNING_WITHOUT_SYNC_FRAMEWORK := true
USE_OPENGL_RENDERER := true
NUM_FRAMEBUFFER_SURFACE_BUFFERS := 2

TARGET_USERIMAGES_USE_EXT4 := true
TARGET_COPY_OUT_VENDOR := system/vendor
BOARD_SEPOLICY_DIRS += device/amazon/koa3/sepolicy

# Image sizes, storage configuration and remaining HALs are set when the
# complete KOA3 product is integrated.
