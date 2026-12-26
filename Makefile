ifneq ($(shell uname -s),Linux)
$(error xVGPU requires Linux)
endif

CFLAGS ?= -std=c11 -O2 -Wall -Wextra
BUILD_DIR ?= build
INCLUDES := -Isrc/common -Isrc/opencl -Iprobes
SHARED := src/common/tests.c src/common/textures.c src/common/util.c src/common/record.c src/common/formats.c
HEADERS := $(wildcard src/common/*.h probes/*/*.inc)
VK_SRC := $(wildcard src/vulkan/*.c) $(SHARED) src/common/graphics.c
GL_SRC := src/gles/main.c $(SHARED) src/common/graphics.c
CL_SRC := $(wildcard src/opencl/*.c probes/*/*.c) $(SHARED)
GLSL := $(foreach ext,vert frag tesc tese,$(wildcard probes/*/*.$(ext)))
SPV := $(addprefix $(BUILD_DIR)/shaders/,$(addsuffix .spv,$(notdir $(GLSL))))
ES := $(SPV:.spv=.es)
KERNELS := $(patsubst probes/%/kernel.cl,$(BUILD_DIR)/kernels/%.cl,$(wildcard probes/*/kernel.cl))

.PHONY: all vulkan gles opencl list clean
all: vulkan gles opencl
include probes/float_modes/rules.mk
vulkan: $(BUILD_DIR)/vulkan $(SPV) $(FLOAT_SPV)
gles: $(BUILD_DIR)/gles $(ES)
opencl: $(BUILD_DIR)/opencl $(KERNELS)

$(BUILD_DIR) $(BUILD_DIR)/shaders $(BUILD_DIR)/kernels:
	mkdir -p $@

$(BUILD_DIR)/vulkan: $(VK_SRC) $(HEADERS) $(wildcard src/vulkan/*.h) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(INCLUDES) $(CFLAGS) $(VK_SRC) -o $@ $(LDFLAGS) -lvulkan -lm

$(BUILD_DIR)/gles: $(GL_SRC) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(INCLUDES) $(CFLAGS) $(GL_SRC) -o $@ $(LDFLAGS) -lEGL -lGLESv2 -lm

$(BUILD_DIR)/opencl: $(CL_SRC) $(HEADERS) $(wildcard src/opencl/*.h) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(INCLUDES) $(CFLAGS) $(CL_SRC) -o $@ $(LDFLAGS) -lOpenCL -lm

$(BUILD_DIR)/kernels/%.cl: src/opencl/portable.cl probes/%/kernel.cl | $(BUILD_DIR)/kernels
	cat $^ > $@

vpath % $(sort $(dir $(GLSL)))
$(BUILD_DIR)/shaders/%.spv: % | $(BUILD_DIR)/shaders
	glslangValidator --quiet -V --target-env vulkan1.2 $< -o $@

$(BUILD_DIR)/shaders/%.es: % src/gles/shader.awk | $(BUILD_DIR)/shaders
	awk -f src/gles/shader.awk $< > $@

list: all
	@VGPU_PROBE_BUILD_DIR="$(abspath $(BUILD_DIR))" ./xvgpu --list

clean:
	$(RM) $(addprefix $(BUILD_DIR)/,vulkan gles opencl) $(SPV) $(ES) $(KERNELS) $(FLOAT_SPV)
