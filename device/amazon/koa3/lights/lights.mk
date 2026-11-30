# KOA3_FRONTLIGHT_CALIBRATION names the verified, locally generated binary.
PRODUCT_PACKAGES += lights.koa3 power.koa3
PRODUCT_PROPERTY_OVERRIDES += ro.hardware.lights=koa3 ro.hardware.power=koa3
PRODUCT_COPY_FILES += \
    device/amazon/koa3/rootdir/init.koa3-lights.rc:root/init.koa3-lights.rc
