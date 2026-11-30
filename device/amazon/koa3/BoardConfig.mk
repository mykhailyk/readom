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
KOA3_PRODUCT_ASSETS ?= vendor/amazon/koa3-local
KOA3_FRONTLIGHT_CALIBRATION := $(KOA3_PRODUCT_ASSETS)/calibration.bin
BOARD_SEPOLICY_DIRS += device/amazon/koa3/sepolicy
DEVICE_MANIFEST_FILE := device/amazon/koa3/manifest.xml
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 1073741824
BOARD_USERDATAIMAGE_PARTITION_SIZE := 2147483648
BOARD_FLASH_BLOCK_SIZE := 4096
WITH_DEXPREOPT := true

# These sizes budget local image files on the Kindle user volume.
