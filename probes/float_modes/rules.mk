# Set how each shader rounds numbers or handles tiny values.
mode_preserve := DenormPreserve
mode_flush := DenormFlushToZero
mode_rne := RoundingModeRTE
mode_rtz := RoundingModeRTZ
mode_special := SignedZeroInfNanPreserve

FLOAT_SPV :=
define float_variant
FLOAT_SPV += $(BUILD_DIR)/shaders/fp$(1)_$(2).frag.spv
$(BUILD_DIR)/shaders/fp$(1)_$(2).frag.spv: $(BUILD_DIR)/shaders/fp$(1)_default.frag.spv probes/float_modes/rules.mk
	spirv-dis $$< -o $$@.asm
	sed -i -e '/OpCapability Shader/a\               OpCapability $(mode_$(2))' -e '/OpExecutionMode .* OriginUpperLeft/a\               OpExecutionMode %main $(mode_$(2)) $(1)' $$@.asm
	spirv-as --target-env vulkan1.2 $$@.asm -o $$@
	$$(RM) $$@.asm
endef

$(foreach bits,16 32,$(foreach mode,preserve flush rne rtz special,$(eval $(call float_variant,$(bits),$(mode)))))
