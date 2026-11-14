CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2 -Isrc
LDFLAGS = -lvulkan -lm

REPO_ROOT := $(abspath ../..)
BUILD_DIR ?= $(REPO_ROOT)/artifacts/build/vgpu-legeacy

SRC = src/main.c src/vk_setup.c src/render.c src/render_persample.c src/render_textured.c src/render_stencil.c src/render_dst_read.c src/tests.c src/util.c
BIN = $(BUILD_DIR)/vgpu-legeacy

SHADER_SOURCES := $(wildcard shaders/*.vert shaders/*.frag)
SHADERS := $(patsubst shaders/%,$(BUILD_DIR)/shaders/%.spv,$(SHADER_SOURCES))

all: $(BIN) $(SHADERS)

$(BIN): $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/shaders/%.spv: shaders/% | $(BUILD_DIR)/shaders
	glslangValidator -V $< -o $@

$(BUILD_DIR) $(BUILD_DIR)/shaders:
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
