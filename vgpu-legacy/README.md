# Vulkan Render legacy

A small command-line program that renders test scenes with Vulkan and saves the pixels to a file. Use it to inspect rendering output or compare results from different GPUs and drivers.

## What it does

1. Creates a test scene with known shapes, colors, or textures.
2. Renders it using the selected Vulkan driver.
3. Reads the pixels back to the CPU.
4. Saves them as raw image data.

The program captures rendering output.

## Tests

The program includes tests for:

- Triangles, lines, points, and shape edges.
- Color interpolation and texture filtering.
- Color blending and write masks.
- Depth and stencil checks.
- Multisample anti-aliasing (MSAA).
- Shader math and different ways to submit draw calls.

You can also supply custom vertices, a texture file, or a fragment shader.

## Requirements

- A C compiler and Make.
- Vulkan headers and loader.
- A working Vulkan driver.
- `glslangValidator` to compile the shaders.

On Debian or Ubuntu:

```sh
sudo apt install build-essential libvulkan-dev glslang-tools
```

Install the Vulkan driver for your GPU separately.

## Build

Run from this folder:

```sh
make BUILD_DIR="$PWD/build"
```

This creates the executable and compiled shaders in `build/`.

## Run

Render a texture with linear filtering and save float pixels:

```sh
VGPU_legacy_BUILD_DIR="$PWD/build" ./vgpu_legacy \
  --test texture_linear --format float --out pixels.raw
```

Render triangles with 4-sample MSAA and save byte pixels:

```sh
VGPU_legacy_BUILD_DIR="$PWD/build" ./vgpu_legacy \
  --test quads --msaa 4 --format rgba8 --out quads.raw
```

Run without arguments to see the basic command options:

```sh
VGPU_legacy_BUILD_DIR="$PWD/build" ./vgpu_legacy
```

To select a particular Vulkan driver, set `VK_DRIVER_FILES` to its ICD JSON file before running the program. The file path depends on your system.

## Main options

| Option | Purpose |
|---|---|
| `--test NAME` | Choose a built-in test. |
| `--out FILE` | Set the output file. Required. |
| `--format rgba8\|float` | Save byte or float color values. Default: `rgba8`. |
| `--msaa 0\|4\|8` | Set the sample count. Default: `0` (no MSAA). |
| `--sample N` | With MSAA, save one sample instead of the combined result. |
| `--verts FILE` | Load custom triangle vertices from a binary file. |
| `--shader interp\|bary\|solid` | Choose a shader for custom vertices. |
| `--frag-spv FILE` | Use a custom compiled fragment shader. |
| `--tex-file FILE` | Load a raw square texture for a texture test. |
| `--tex-size N` | Set the texture width and height, from 2 to 64. Default: `8`. |

Texture files use RGBA8 bytes, or one byte per pixel for `texture_r8`. Texture file options do not apply to `mip_nearest`.

Custom vertex files contain triangles with three vertices each. Each vertex has six float32 values: `x, y, r, g, b, a`.

## Output

The standard output image is **256 × 256 pixels**. The file contains pixel data with no header:

| Format | Channels | File size |
|---|---|---|
| `rgba8` | Four unsigned bytes per pixel | 262,144 bytes |
| `float` | Four float32 values per pixel | 1,048,576 bytes |

The channel order is red, green, blue, alpha. These files are not PNGs or JPEGs; use a tool that can read raw pixel data.

## Source layout

- `src/main.c` — reads options and chooses the test.
- `src/vk_setup.c` — sets up Vulkan.
- `src/tests.c` — creates test shapes.
- `src/render*.c` — renders scenes and reads back pixels.
- `src/util.c` — file and error helpers.
- `shaders/` — vertex and fragment shaders.
- `vgpu_legacy` — launch script that locates the build and shaders.
- `Makefile` — builds the program and shaders.
