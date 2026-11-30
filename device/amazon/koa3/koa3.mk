# Experimental KOA3 system/ramdisk product. The RAM boot entry supplies storage.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_base.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/go_defaults_512.mk)
$(call inherit-product, frameworks/base/data/fonts/fonts.mk)
$(call inherit-product, external/roboto-fonts/fonts.mk)
$(call inherit-product, external/noto-fonts/fonts.mk)
$(call inherit-product, frameworks/base/data/keyboards/keyboards.mk)
$(call inherit-product, device/amazon/koa3/hardware.mk)

KOA3_PRODUCT_ASSETS ?= vendor/amazon/koa3-local
KOA3_FRONTLIGHT_CALIBRATION := $(KOA3_PRODUCT_ASSETS)/calibration.bin
include $(KOA3_PRODUCT_ASSETS)/assets.mk

PRODUCT_NAME := koa3
PRODUCT_DEVICE := koa3
PRODUCT_BRAND := Amazon
PRODUCT_MODEL := Kindle Oasis 3
PRODUCT_MANUFACTURER := Amazon
PRODUCT_CHARACTERISTICS := tablet
PRODUCT_LOCALES := uk_UA en_US

PRODUCT_PACKAGES += Provision Settings SystemUI Launcher3Go LatinIME DocumentsUI PackageInstaller \
    ExternalStorageProvider DownloadProviderUi KeyChain CertInstaller \
    InputDevices FusedLocation ProxyHandler webview \
    libEGL_swiftshader libGLESv1_CM_swiftshader libGLESv2_swiftshader \
    android.hardware.graphics.allocator@2.0-service \
    android.hardware.graphics.allocator@2.0-impl \
    android.hardware.graphics.mapper@2.0-impl \
    android.hardware.keymaster@3.0-service \
    android.hardware.keymaster@3.0-impl
PRODUCT_PROPERTY_OVERRIDES += ro.hardware.egl=swiftshader \
    ro.opengles.version=131072 \
    ro.rescue_party.no_wipe=true \
    persist.sys.timezone=Europe/Kiev \
    debug.sf.nobootanimation=1
PRODUCT_DEFAULT_PROPERTY_OVERRIDES += ro.adb.secure=1 ro.secure=1
PRODUCT_COPY_FILES += device/amazon/koa3/rootdir/fstab.koa3:root/fstab.koa3
