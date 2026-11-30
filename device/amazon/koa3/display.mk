# Inherit from the KOA3 product. The composer obtains dimensions and density
# from gralloc and uses the panel operations shared with the PW3 implementation.
PRODUCT_PACKAGES += gralloc.koa3 hwcomposer.koa3
PRODUCT_PROPERTY_OVERRIDES += \
    ro.hardware.gralloc=koa3 \
    ro.hardware.hwcomposer=koa3 \
    ro.sf.lcd_density=300
