obj-$(CONFIG_MTK_PMIC_WRAP_HAL) +=  mtk_pmic_wrap.o

# mt6761 uses the mt6765 pwrap HAL
PWRAP_PLATFORM := $(subst ",,$(CONFIG_MTK_PLATFORM))
ifeq ($(CONFIG_MACH_MT6761),y)
PWRAP_PLATFORM := mt6765
endif
obj-y += $(PWRAP_PLATFORM)/

