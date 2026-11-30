# Include this fragment from the KOA3 AOSP product.
$(call inherit-product, device/amazon/koa3/display.mk)
$(call inherit-product, device/amazon/koa3/lights/lights.mk)
$(call inherit-product, device/amazon/koa3/input/input.mk)

PRODUCT_PACKAGES += \
    android.hardware.light@2.0-service \
    android.hardware.light@2.0-impl \
    android.hardware.power@1.0-service \
    android.hardware.power@1.0-impl
