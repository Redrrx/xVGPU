> **Disclaimer:** This repository is created and maintained strictly for **educational and research purposes**. All code, tools, and documentation provided here are intended to demonstrate concepts and help developers understand system behavior.
>
> The author does not condone or encourage any unauthorized, malicious, or illegal use of this material. Users are solely responsible for ensuring their actions comply with all applicable local, state, and international laws, as well as the Terms of Service of any target platforms. Use at your own risk.

This is where i keep my GPU rendering reverse engineering research snippets, this repo is subject to unreasonable DMCA/takedown so make sure you back this up if it means anything to you.

## Probe index

**520 probes in 42 families** · Vulkan: 511 · GLES: 316 · OpenCL: 109

| A–D | F–P | Q–V |
|---|---|---|
| [Accumulator](#accumulator) (4) | [Filters](#filters) (10) | [Quad](#quad) (5) |
| [ALU](#alu) (18) | [Float modes](#float-modes) (12) | [Raster](#raster) (19) |
| [Anisotropic taps](#anisotropic-taps) (8) | [Framebuffer](#framebuffer) (57) | [Reciprocal](#reciprocal) (3) |
| [Blend](#blend) (33) | [Gather](#gather) (5) | [Sample shading](#sample-shading) (6) |
| [Clipping](#clipping) (9) | [Integer](#integer) (8) | [Setup](#setup) (22) |
| [Color](#color) (16) | [Interpolation](#interpolation) (11) | [SFU](#sfu) (15) |
| [Comparison](#comparison) (6) | [LOD](#lod) (27) | [Stencil](#stencil) (18) |
| [Compressed](#compressed) (12) | [Mixed precision](#mixed-precision) (5) | [Subgroup](#subgroup) (5) |
| [Conservative](#conservative) (3) | [MSAA](#msaa) (13) | [Tessellation](#tessellation) (11) |
| [Cubemap](#cubemap) (3) | [Multiplier](#multiplier) (6) | [Texture](#texture) (36) |
| [Depth](#depth) (9) | [Packed](#packed) (6) | [Vertex fetch](#vertex-fetch) (16) |
| [Depth bias](#depth-bias) (12) | [Pipeline](#pipeline) (9) | [Volume](#volume) (3) |
| [Depth interpolation](#depth-interpolation) (11) | [Precision](#precision) (18) |  |
| [Depth precision](#depth-precision) (3) | [PTX](#ptx) (7) |  |
| [Depth stencil](#depth-stencil) (5) |  |  |
| [Draw](#draw) (15) |  |  |

## Accumulator

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `acc_alternating` | Running total after alternating additions and subtractions | ✓ | ✓ | ✓ |
| `acc_fused` | Sum of fused multiply-adds | ✓ | ✓ | ✓ |
| `acc_separate` | Sum of separately rounded products | ✓ | ✓ | ✓ |
| `acc_steps` | Sum after repeated small additions | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## ALU

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `add_order` | Same three values added in different orders | ✓ | ✓ | ✓ |
| `alu` | 16 floating-point operations | ✓ | ✓ | ✓ |
| `constant_order` | Effect of moving a constant in a sum | ✓ | ✓ | ✓ |
| `denorm` | Arithmetic near zero | ✓ | ✓ | ✓ |
| `derivatives` | Fine and coarse pixel derivatives | ✓ | - | - |
| `div_const` | Division by 7 and multiplication by its reciprocal | ✓ | ✓ | ✓ |
| `divide_pairs` | Two numbers divided in both directions | ✓ | ✓ | ✓ |
| `dot4_order` | Four-term dot products in different orders | ✓ | ✓ | ✓ |
| `float_to_int` | Truncation, floor and rounding to even | ✓ | ✓ | ✓ |
| `fma_cancel` | Fused and separate results near zero | ✓ | ✓ | ✓ |
| `minmax_special` | Min and max with NaNs and signed zero | ✓ | ✓ | ✓ |
| `mul_carry` | Products near a mantissa carry | ✓ | ✓ | ✓ |
| `mul_low_bits` | Products as the lowest bits change | ✓ | ✓ | ✓ |
| `mul_scale` | Products over changing binary exponents | ✓ | ✓ | ✓ |
| `nonfinite` | NaN payloads and infinities in arithmetic | ✓ | ✓ | ✓ |
| `signed_zero` | Positive and negative zero in arithmetic | ✓ | ✓ | ✓ |
| `subnormal_edges` | Values around the smallest normal float | ✓ | ✓ | ✓ |
| `uniform_fold` | Rounding with constants and uniforms | ✓ | ✓ | - |

[Back to index](#probe-index)

## Anisotropic taps

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `aniso_angle_2` | 2x filtering of one bright texel at different angles | ✓ | ✓ | - |
| `aniso_angle_4` | 4x filtering of one bright texel at different angles | ✓ | ✓ | - |
| `aniso_angle_8` | 8x filtering of one bright texel at different angles | ✓ | ✓ | - |
| `aniso_angle_16` | 16x filtering of one bright texel at different angles | ✓ | ✓ | - |
| `aniso_x_2` | 2x filtering of one bright texel along X | ✓ | ✓ | - |
| `aniso_x_4` | 4x filtering of one bright texel along X | ✓ | ✓ | - |
| `aniso_x_8` | 8x filtering of one bright texel along X | ✓ | ✓ | - |
| `aniso_x_16` | 16x filtering of one bright texel along X | ✓ | ✓ | - |

[Back to index](#probe-index)

## Blend

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `blend` | Source over destination | ✓ | ✓ | - |
| `blend_add` | Saturating additive blending | ✓ | ✓ | - |
| `blend_const_tint` | Blending with a fixed tint | ✓ | ✓ | - |
| `blend_copy` | Replace the destination color | ✓ | ✓ | - |
| `blend_dither` | GLES dithering with alpha blending | - | ✓ | - |
| `blend_dst_alpha` | Destination alpha as a blend factor | ✓ | ✓ | - |
| `blend_dst_atop` | Destination atop source | ✓ | ✓ | - |
| `blend_dst_in` | Destination inside source | ✓ | ✓ | - |
| `blend_dst_out` | Destination outside source | ✓ | ✓ | - |
| `blend_dst_over` | Destination over source | ✓ | ✓ | - |
| `blend_fp16` | Source-over in an FP16 target | ✓ | ✓ | - |
| `blend_layers` | Repeated alpha blending from one to 256 layers | ✓ | ✓ | - |
| `blend_lighter` | Add both colors | ✓ | ✓ | - |
| `blend_max` | Maximum blend operation | ✓ | ✓ | - |
| `blend_min` | Minimum blend operation | ✓ | ✓ | - |
| `blend_multiply` | Multiply colors with premultiplied alpha | ✓ | ✓ | - |
| `blend_premul` | Source over with premultiplied alpha | ✓ | ✓ | - |
| `blend_premultiply` | Source-alpha multiplication on transparent black | ✓ | ✓ | - |
| `blend_reverse_subtract` | Destination minus source | ✓ | ✓ | - |
| `blend_src_alpha` | Source alpha over a translucent destination | ✓ | ✓ | - |
| `blend_src_atop` | Source atop destination | ✓ | ✓ | - |
| `blend_src_in` | Source inside destination | ✓ | ✓ | - |
| `blend_src_out` | Source outside destination | ✓ | ✓ | - |
| `blend_srgb` | Source-over in an sRGB target | ✓ | ✓ | - |
| `blend_subtract` | Source minus destination | ✓ | ✓ | - |
| `blend_xor` | Exclude overlapping areas | ✓ | ✓ | - |
| `bsweep_a` | Destination blend rounding | ✓ | ✓ | - |
| `bsweep_b` | Source blend rounding | ✓ | ✓ | - |
| `bsweep_c` | Rounding after adding both colors | ✓ | ✓ | - |
| `bsweep_d` | Source colors between byte values | ✓ | ✓ | - |
| `bsweep_e` | Source opacity between byte values | ✓ | ✓ | - |
| `bsweep_f` | Source opacity at exact byte values | ✓ | ✓ | - |
| `dst_read` | Read and multiply the previous pixel color | ✓ | ✓ | - |

[Back to index](#probe-index)

## Clipping

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `clip_bottom` | Pixel values at the bottom clip plane | ✓ | - | - |
| `clip_corner` | Pixel values at the corner clip boundary | ✓ | - | - |
| `clip_eye` | Pixel values at the eye clip plane | ✓ | - | - |
| `clip_far` | Pixel values at the far clip plane | ✓ | - | - |
| `clip_left` | Pixel values at the left clip plane | ✓ | - | - |
| `clip_near` | Pixel values at the near clip plane | ✓ | - | - |
| `clip_right` | Pixel values at the right clip plane | ✓ | - | - |
| `clip_top` | Pixel values at the top clip plane | ✓ | - | - |
| `clip_user` | Pixel values at the custom clip plane | ✓ | - | - |

[Back to index](#probe-index)

## Color

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `alpha_divide` | Color divided by alpha | ✓ | ✓ | ✓ |
| `clear_unorm` | Rounding when clearing 8-bit colors | ✓ | ✓ | ✓ |
| `color_mask_r` | Write only red | ✓ | ✓ | - |
| `color_mask_rgb` | Write RGB without changing alpha | ✓ | ✓ | - |
| `dither_ramp` | Gray ramp with dithering | - | ✓ | - |
| `dump_unorm` | Red bytes from a float ramp | ✓ | ✓ | ✓ |
| `encode_half_subnormal` | FP16 storage near the smallest normal value | ✓ | ✓ | ✓ |
| `encode_srgb` | Linear values stored in an sRGB attachment | ✓ | ✓ | - |
| `float_clamp` | Negative and over-range attachment writes | ✓ | ✓ | ✓ |
| `logic_invert` | Invert stored bits | ✓ | - | - |
| `logic_xor` | Bitwise XOR of two colors | ✓ | - | - |
| `ramp_alpha` | Gray ramp with varying opacity | ✓ | ✓ | ✓ |
| `ramp_plain` | Gray ramp without dithering | ✓ | ✓ | ✓ |
| `store_half` | FP16 attachment values | ✓ | ✓ | ✓ |
| `store_midpoints` | Floats around every adjacent byte midpoint | ✓ | ✓ | ✓ |
| `store_unorm` | Float to 8-bit color conversion | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## Comparison

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `pcf_d16` | Filtered depth comparisons (D16) | ✓ | ✓ | - |
| `pcf_d32` | Filtered depth comparisons (D32) | ✓ | ✓ | - |
| `point_d16` | Nearest depth comparison (D16) | ✓ | ✓ | - |
| `point_d32` | Nearest depth comparison (D32) | ✓ | ✓ | - |
| `shadow_gather_d16` | Four depth comparisons (D16) | ✓ | ✓ | - |
| `shadow_gather_d32` | Four depth comparisons (D32) | ✓ | ✓ | - |

[Back to index](#probe-index)

## Compressed

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `decode_bc1` | Decoded BC1 colors | ✓ | - | - |
| `decode_bc1_srgb` | Decoded BC1 sRGB colors | ✓ | - | - |
| `decode_bc2` | Decoded BC2 colors | ✓ | - | - |
| `decode_bc3` | Decoded BC3 colors | ✓ | - | - |
| `decode_bc4` | Decoded BC4 colors | ✓ | - | - |
| `decode_bc4_snorm` | Decoded BC4 SNORM colors | ✓ | - | - |
| `decode_bc5` | Decoded BC5 colors | ✓ | - | - |
| `decode_bc5_snorm` | Decoded BC5 SNORM colors | ✓ | - | - |
| `decode_bc6h` | Decoded BC6H colors | ✓ | - | - |
| `decode_bc6h_sfloat` | Decoded BC6H SFLOAT colors | ✓ | - | - |
| `decode_bc7` | Decoded BC7 colors | ✓ | - | - |
| `decode_bc7_srgb` | Decoded BC7 sRGB colors | ✓ | - | - |

[Back to index](#probe-index)

## Conservative

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `conservative_over` | Pixels touched by a triangle | ✓ | - | - |
| `conservative_slivers` | Coverage of thin and zero-area triangles | ✓ | - | - |
| `conservative_under` | Pixels fully covered by a triangle | ✓ | - | - |

[Back to index](#probe-index)

## Cubemap

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `cube_linear` | Cube face selection using linear filtering | ✓ | ✓ | - |
| `cube_nearest` | Cube face selection using nearest filtering | ✓ | ✓ | - |
| `cube_seams` | Colors near cube edges and corners | ✓ | ✓ | - |

[Back to index](#probe-index)

## Depth

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `depth_always` | Accept every depth | ✓ | ✓ | - |
| `depth_d32` | Less than 0.5 with 32-bit depth | ✓ | ✓ | - |
| `depth_equal` | Depth equal to 0.5 | ✓ | ✓ | - |
| `depth_geq` | Depth at least 0.5 | ✓ | ✓ | - |
| `depth_greater` | Depth above 0.5 | ✓ | ✓ | - |
| `depth_lequal` | Depth at most 0.5 | ✓ | ✓ | - |
| `depth_never` | Reject every depth | ✓ | ✓ | - |
| `depth_notequal` | Depth other than 0.5 | ✓ | ✓ | - |
| `depth_test` | Depth below 0.5 | ✓ | ✓ | - |

[Back to index](#probe-index)

## Depth bias

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `bias_constant_d16` | D16 depth with constant bias | ✓ | - | - |
| `bias_constant_d24` | D24 depth with constant bias | ✓ | - | - |
| `bias_constant_d32` | D32 depth with constant bias | ✓ | - | - |
| `bias_fraction_d16` | D16 depth with fractional bias | ✓ | - | - |
| `bias_fraction_d24` | D24 depth with fractional bias | ✓ | - | - |
| `bias_fraction_d32` | D32 depth with fractional bias | ✓ | - | - |
| `bias_negative_d16` | D16 depth with negative bias | ✓ | - | - |
| `bias_negative_d24` | D24 depth with negative bias | ✓ | - | - |
| `bias_negative_d32` | D32 depth with negative bias | ✓ | - | - |
| `bias_slope_d16` | D16 depth with slope-based bias | ✓ | - | - |
| `bias_slope_d24` | D24 depth with slope-based bias | ✓ | - | - |
| `bias_slope_d32` | D32 depth with slope-based bias | ✓ | - | - |

[Back to index](#probe-index)

## Depth interpolation

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `depth_perspective` | Depth changes with varying W | ✓ | - | - |
| `depth_slope` | Depth changes across a sloped triangle | ✓ | - | - |
| `overlap_d16` | D16 depth where triangles overlap | ✓ | - | - |
| `overlap_d24` | D24 depth where triangles overlap | ✓ | - | - |
| `overlap_d32` | D32 depth where triangles overlap | ✓ | - | - |
| `perspective_d16` | D16 depth with perspective | ✓ | - | - |
| `perspective_d24` | D24 depth with perspective | ✓ | - | - |
| `perspective_d32` | D32 depth with perspective | ✓ | - | - |
| `plane_d16` | D16 depth on a sloped triangle | ✓ | - | - |
| `plane_d24` | D24 depth on a sloped triangle | ✓ | - | - |
| `plane_d32` | D32 depth on a sloped triangle | ✓ | - | - |

[Back to index](#probe-index)

## Depth precision

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `depth_store_d16` | Adjacent floats stored as D16 depth | ✓ | - | - |
| `depth_store_d24` | Adjacent floats stored as D24 depth | ✓ | - | - |
| `depth_store_d32` | Adjacent floats stored as D32 depth | ✓ | - | - |

[Back to index](#probe-index)

## Depth stencil

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `stencil_z_always` | Stencil bytes after the ALWAYS depth test | ✓ | - | - |
| `stencil_z_equal` | Stencil bytes after the EQUAL depth test | ✓ | - | - |
| `stencil_z_greater` | Stencil bytes after the GREATER depth test | ✓ | - | - |
| `stencil_z_less` | Stencil bytes after the LESS depth test | ✓ | - | - |
| `stencil_z_never` | Stencil bytes after the NEVER depth test | ✓ | - | - |

[Back to index](#probe-index)

## Draw

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `indexed_quad` | Two triangles sharing vertices | ✓ | ✓ | - |
| `indexed_tri` | A triangle drawn by index | ✓ | ✓ | - |
| `indirect` | Draw command from a buffer | ✓ | ✓ | - |
| `instanced` | Three copies of a triangle | ✓ | ✓ | - |
| `load_split` | Keep pixels between draws | ✓ | ✓ | - |
| `midpass_both` | Change viewport and clipping together | ✓ | ✓ | - |
| `midpass_scissor` | Change the clip rectangle between draws | ✓ | ✓ | - |
| `midpass_viewport` | Resize the viewport between draws | ✓ | ✓ | - |
| `scissor` | Clip to a rectangle | ✓ | ✓ | - |
| `ubo` | Read size from a uniform buffer | ✓ | ✓ | - |
| `vtx_fp16` | FP16 vertex positions | ✓ | ✓ | - |
| `xform_identity` | Unchanged vertex positions | ✓ | ✓ | - |
| `xform_rotate` | 30 degree rotation | ✓ | ✓ | - |
| `xform_scale` | Half-size triangles | ✓ | ✓ | - |
| `xform_translate` | Move triangles by a fixed offset | ✓ | ✓ | - |

[Back to index](#probe-index)

## Filters

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `blur_horizontal` | Four samples along a horizontal line | ✓ | ✓ | - |
| `blur_linear` | 25-tap blur with bilinear filtering | ✓ | ✓ | ✓ |
| `blur_nearest` | 25-tap blur with nearest sampling | ✓ | ✓ | ✓ |
| `blur_vertical` | Four samples along a vertical line | ✓ | ✓ | - |
| `blur16` | 16-tap FP16 blur | ✓ | - | ✓ |
| `blur16_isolate` | One FP16 blur weight per page | ✓ | - | ✓ |
| `blur16_ramp` | Blur with increasing FP16 weights | ✓ | - | ✓ |
| `filter_alpha` | Filtered alpha and color at a transparent boundary | ✓ | ✓ | ✓ |
| `filter_impulse` | Spread of a single bright texel | ✓ | ✓ | ✓ |
| `filter_taps` | Four samples before adding them | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## Float modes

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `fp16_default` | FP16 with GPU defaults | ✓ | - | - |
| `fp16_flush` | FP16 with tiny values flushed to zero | ✓ | - | - |
| `fp16_preserve` | FP16 with tiny values preserved | ✓ | - | - |
| `fp16_rne` | FP16 rounded to nearest, ties to even | ✓ | - | - |
| `fp16_rtz` | FP16 rounded toward zero | ✓ | - | - |
| `fp16_special` | FP16 with signed zeros, infinities and NaNs preserved | ✓ | - | - |
| `fp32_default` | FP32 with GPU defaults | ✓ | - | - |
| `fp32_flush` | FP32 with tiny values flushed to zero | ✓ | - | - |
| `fp32_preserve` | FP32 with tiny values preserved | ✓ | - | - |
| `fp32_rne` | FP32 rounded to nearest, ties to even | ✓ | - | - |
| `fp32_rtz` | FP32 rounded toward zero | ✓ | - | - |
| `fp32_special` | FP32 with signed zeros, infinities and NaNs preserved | ✓ | - | - |

[Back to index](#probe-index)

## Framebuffer

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `blend_bgra8_raw` | BGRA8 after blending | ✓ | - | - |
| `blend_r8_raw` | R8 after blending | ✓ | - | - |
| `blend_r11g11b10_raw` | R11G11B10 after blending | ✓ | - | - |
| `blend_r16_raw` | R16 after blending | ✓ | - | - |
| `blend_r16f_raw` | R16F after blending | ✓ | - | - |
| `blend_r32f_raw` | R32F after blending | ✓ | - | - |
| `blend_rg8_raw` | RG8 after blending | ✓ | - | - |
| `blend_rg16_raw` | RG16 after blending | ✓ | - | - |
| `blend_rg16f_raw` | RG16F after blending | ✓ | - | - |
| `blend_rg32f_raw` | RG32F after blending | ✓ | - | - |
| `blend_rgb5a1_raw` | RGB5A1 after blending | ✓ | - | - |
| `blend_rgb10a2_raw` | RGB10A2 after blending | ✓ | - | - |
| `blend_rgb565_raw` | RGB565 after blending | ✓ | - | - |
| `blend_rgba4_raw` | RGBA4 after blending | ✓ | - | - |
| `blend_rgba8_raw` | RGBA8 after blending | ✓ | - | - |
| `blend_rgba16_raw` | RGBA16 after blending | ✓ | - | - |
| `blend_rgba16f_raw` | RGBA16F after blending | ✓ | - | - |
| `blend_rgba32f_raw` | RGBA32F after blending | ✓ | - | - |
| `blend_srgb8_alpha8_raw` | sRGB8 with alpha after blending | ✓ | - | - |
| `resolve_bgra8_raw` | BGRA8 after MSAA resolve | ✓ | - | - |
| `resolve_r8_raw` | R8 after MSAA resolve | ✓ | - | - |
| `resolve_r11g11b10_raw` | R11G11B10 after MSAA resolve | ✓ | - | - |
| `resolve_r16_raw` | R16 after MSAA resolve | ✓ | - | - |
| `resolve_r16f_raw` | R16F after MSAA resolve | ✓ | - | - |
| `resolve_r32f_raw` | R32F after MSAA resolve | ✓ | - | - |
| `resolve_rg8_raw` | RG8 after MSAA resolve | ✓ | - | - |
| `resolve_rg16_raw` | RG16 after MSAA resolve | ✓ | - | - |
| `resolve_rg16f_raw` | RG16F after MSAA resolve | ✓ | - | - |
| `resolve_rg32f_raw` | RG32F after MSAA resolve | ✓ | - | - |
| `resolve_rgb5a1_raw` | RGB5A1 after MSAA resolve | ✓ | - | - |
| `resolve_rgb10a2_raw` | RGB10A2 after MSAA resolve | ✓ | - | - |
| `resolve_rgb565_raw` | RGB565 after MSAA resolve | ✓ | - | - |
| `resolve_rgba4_raw` | RGBA4 after MSAA resolve | ✓ | - | - |
| `resolve_rgba8_raw` | RGBA8 after MSAA resolve | ✓ | - | - |
| `resolve_rgba16_raw` | RGBA16 after MSAA resolve | ✓ | - | - |
| `resolve_rgba16f_raw` | RGBA16F after MSAA resolve | ✓ | - | - |
| `resolve_rgba32f_raw` | RGBA32F after MSAA resolve | ✓ | - | - |
| `resolve_srgb8_alpha8_raw` | sRGB8 with alpha after MSAA resolve | ✓ | - | - |
| `store_bgra8_raw` | BGRA8 after a color write | ✓ | - | - |
| `store_r8_raw` | R8 after a color write | ✓ | - | - |
| `store_r11g11b10_raw` | R11G11B10 after a color write | ✓ | - | - |
| `store_r16_raw` | R16 after a color write | ✓ | - | - |
| `store_r16f_raw` | R16F after a color write | ✓ | - | - |
| `store_r32f_raw` | R32F after a color write | ✓ | - | - |
| `store_rg8_raw` | RG8 after a color write | ✓ | - | - |
| `store_rg16_raw` | RG16 after a color write | ✓ | - | - |
| `store_rg16f_raw` | RG16F after a color write | ✓ | - | - |
| `store_rg32f_raw` | RG32F after a color write | ✓ | - | - |
| `store_rgb5a1_raw` | RGB5A1 after a color write | ✓ | - | - |
| `store_rgb10a2_raw` | RGB10A2 after a color write | ✓ | - | - |
| `store_rgb565_raw` | RGB565 after a color write | ✓ | - | - |
| `store_rgba4_raw` | RGBA4 after a color write | ✓ | - | - |
| `store_rgba8_raw` | RGBA8 after a color write | ✓ | - | - |
| `store_rgba16_raw` | RGBA16 after a color write | ✓ | - | - |
| `store_rgba16f_raw` | RGBA16F after a color write | ✓ | - | - |
| `store_rgba32f_raw` | RGBA32F after a color write | ✓ | - | - |
| `store_srgb8_alpha8_raw` | sRGB8 with alpha after a color write | ✓ | - | - |

[Back to index](#probe-index)

## Gather

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `gather_alpha` | Four neighboring alpha values in GPU order | ✓ | ✓ | - |
| `gather_blue` | Four neighboring blue values in GPU order | ✓ | ✓ | - |
| `gather_green` | Four neighboring green values in GPU order | ✓ | ✓ | - |
| `gather_offset` | Four texels at offset (-2, 1) | ✓ | ✓ | - |
| `gather_red` | Four neighboring red values in GPU order | ✓ | ✓ | - |

[Back to index](#probe-index)

## Integer

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `bit_scan` | First and last set bits, count and bit reversal | ✓ | - | - |
| `carry_borrow` | Unsigned carry and borrow flags | ✓ | - | - |
| `int_division` | Unsigned division and remainder | ✓ | - | - |
| `int_product` | High and low words of signed products | ✓ | - | - |
| `int_roundtrip` | Integers converted to floats and back | ✓ | - | - |
| `pack_unorm` | Packed normalized and signed bytes | ✓ | - | - |
| `shifts` | Signed and unsigned shifts | ✓ | - | - |
| `uint_product` | High and low words of unsigned products | ✓ | - | - |

[Back to index](#probe-index)

## Interpolation

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `bary` | Hardware barycentric coordinates | ✓ | - | - |
| `centroid` | Interpolation at partly covered pixels | ✓ | ✓ | - |
| `clipped_tri` | Colors on triangles that cross the viewport | ✓ | ✓ | - |
| `envtri` | Custom triangles from VGPU_TRI | ✓ | ✓ | - |
| `interp` | Vertex colors across triangles | ✓ | ✓ | - |
| `interp2` | Fractional vertex colors | ✓ | ✓ | - |
| `interpolation_phase` | Corner values as a triangle moves by a fraction of a pixel | ✓ | ✓ | - |
| `perspective` | Perspective and linear coordinates | ✓ | ✓ | - |
| `quad_derivatives` | Varying and derivatives across pixel quads | ✓ | ✓ | - |
| `sample_interp` | Interpolation at each MSAA sample | ✓ | ✓ | - |
| `w_sweep` | Corner weights as W changes | ✓ | ✓ | - |

[Back to index](#probe-index)

## LOD

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `aniso_angle` | Texture filtering at different angles | ✓ | ✓ | - |
| `aniso_ratio` | Texture filtering at different widths | ✓ | ✓ | - |
| `anisotropic` | 4x anisotropic filtering | ✓ | ✓ | - |
| `lod_bias` | Mip level after applying a bias | ✓ | ✓ | - |
| `lod_clamp` | Mip level with upper and lower limits | ✓ | ✓ | - |
| `lod_fraction` | Mip blend in small steps | ✓ | ✓ | - |
| `lod_implicit` | Mip level chosen by the GPU | ✓ | ✓ | - |
| `lod_implicit_linear` | Blend between GPU-selected mip levels | ✓ | ✓ | - |
| `lod_magnify` | Switch from enlarging to shrinking a texture | ✓ | ✓ | - |
| `lod_minify` | Mip level for a shrinking striped texture | ✓ | ✓ | - |
| `lod_nearest_switch` | Where the nearest mip level changes | ✓ | ✓ | - |
| `lod_negative` | Mip blend with decreasing texture coordinates | ✓ | ✓ | - |
| `lod_octave_0` | Adjacent footprint sizes from 1 to 2 texels | ✓ | ✓ | - |
| `lod_octave_1` | Adjacent footprint sizes from 2 to 4 texels | ✓ | ✓ | - |
| `lod_octave_2` | Adjacent footprint sizes from 4 to 8 texels | ✓ | ✓ | - |
| `lod_octave_3` | Adjacent footprint sizes from 8 to 16 texels | ✓ | ✓ | - |
| `lod_octave_4` | Adjacent footprint sizes from 16 to 32 texels | ✓ | ✓ | - |
| `lod_octave_5` | Adjacent footprint sizes from 32 to 64 texels | ✓ | ✓ | - |
| `lod_query` | Selected and unclamped mip levels | ✓ | - | - |
| `lod_rotated` | Mip selection as the sampling angle changes | ✓ | ✓ | - |
| `lod_saturation` | Mip selection beyond the last level | ✓ | ✓ | - |
| `lod_trilinear` | Blend between mip levels 2 and 3 | ✓ | ✓ | - |
| `mip_generated` | Mip levels from a 64x64 texture | ✓ | ✓ | - |
| `mip_generated_npot` | Mip levels from a 63x63 texture | ✓ | ✓ | - |
| `mip_generated_srgb` | Mip levels from a 64x64 sRGB texture | ✓ | ✓ | - |
| `mip_linear` | Blend between mip levels | ✓ | ✓ | - |
| `mip_nearest` | Nearest sampling at mip level 2 | ✓ | ✓ | - |

[Back to index](#probe-index)

## Mixed precision

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `half_accumulate` | FP16 products added in FP16 | ✓ | - | - |
| `half_inputs` | FP16 inputs multiplied and added in FP32 | ✓ | - | - |
| `half_pairs` | Two FP16 products with opposite signs | ✓ | - | - |
| `mixed_dot` | Dot products with FP16 and FP32 sums | ✓ | - | - |
| `narrow_steps` | FP16 rounding after each operation | ✓ | - | - |

[Back to index](#probe-index)

## MSAA

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `a2c` | Opacity to sample coverage | ✓ | ✓ | - |
| `a2c_ramp` | Coverage at each pixel in a 2x2 block | ✓ | ✓ | - |
| `centroid_mask` | Corner weights and covered samples | ✓ | ✓ | - |
| `msaa_alpha_blend` | Per-sample alpha blending across the byte range | ✓ | ✓ | - |
| `msaa_angles` | Per-sample coverage across edge slopes | ✓ | ✓ | - |
| `msaa_masks` | Output for every possible coverage mask | ✓ | ✓ | - |
| `msaa_overlap` | Overlapping opaque and translucent edges | ✓ | ✓ | - |
| `msaa_shared` | Shared edge ownership per sample | ✓ | ✓ | - |
| `resolve_all_orders` | Every ordering of 4 or 8 samples | ✓ | ✓ | - |
| `resolve_extremes` | Resolve alternating high and low byte values | ✓ | ✓ | - |
| `resolve_permutations` | Resolve identical samples in different slot orders | ✓ | ✓ | - |
| `resolve_sums` | Color resolves across sample distributions | ✓ | ✓ | - |
| `sample_positions` | MSAA sample locations | ✓ | ✓ | - |

[Back to index](#probe-index)

## Multiplier

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `delta_product` | Product with one factor held fixed | ✓ | ✓ | - |
| `mul_carry_chain` | Products with runs of trailing one bits | ✓ | ✓ | ✓ |
| `mul_exponent_pairs` | Products as both exponents change | ✓ | ✓ | ✓ |
| `mul_pair_grid` | Products across a grid of input pairs | ✓ | ✓ | ✓ |
| `mul_single_bits` | Products with individual bits set | ✓ | ✓ | ✓ |
| `unit_divisor` | A value multiplied by its reciprocal | ✓ | ✓ | - |

[Back to index](#probe-index)

## Packed

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `decode_r11g11b10` | Decoded R11G11B10 colors | ✓ | - | - |
| `decode_rgb5a1` | Decoded RGB5A1 colors | ✓ | - | - |
| `decode_rgb9e5` | Decoded RGB9E5 colors | ✓ | - | - |
| `decode_rgb10a2` | Decoded RGB10A2 colors | ✓ | - | - |
| `decode_rgb565` | Decoded RGB565 colors | ✓ | - | - |
| `decode_rgba4` | Decoded RGBA4 colors | ✓ | - | - |

[Back to index](#probe-index)

## Pipeline

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `pass_half_blend` | FP16 pixels from the first pass, filtered and blended | ✓ | - | - |
| `pass_half_fetch` | FP16 pixels from the first pass, read directly | ✓ | - | - |
| `pass_half_linear` | FP16 pixels from the first pass, linearly filtered | ✓ | - | - |
| `pass_rgba8_blend` | RGBA8 pixels from the first pass, filtered and blended | ✓ | - | - |
| `pass_rgba8_fetch` | RGBA8 pixels from the first pass, read directly | ✓ | - | - |
| `pass_rgba8_linear` | RGBA8 pixels from the first pass, linearly filtered | ✓ | - | - |
| `pass_srgb_blend` | sRGB pixels from the first pass, filtered and blended | ✓ | - | - |
| `pass_srgb_fetch` | sRGB pixels from the first pass, read directly | ✓ | - | - |
| `pass_srgb_linear` | sRGB pixels from the first pass, linearly filtered | ✓ | - | - |

[Back to index](#probe-index)

## Precision

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `gles_alu16` | Twelve mediump operations across three bands | ✓ | ✓ | - |
| `gles_coverage` | Medium and high precision distances | ✓ | ✓ | - |
| `gles_mediump` | Uniform vs arithmetic rounding | ✓ | ✓ | - |
| `half_boundaries` | FP16 rounding limits | ✓ | ✓ | ✓ |
| `half_div` | Half division and reciprocal operations | ✓ | - | ✓ |
| `half_div_grid` | Division for every FP16 input | ✓ | - | ✓ |
| `half_dot` | FP16 dot product order | ✓ | - | ✓ |
| `half_fma` | Fused and separate half multiply-adds | ✓ | - | ✓ |
| `half_fma_grid` | Fused multiply-add for every FP16 input | ✓ | - | ✓ |
| `half_product_grid` | Multiplication for every FP16 input | ✓ | - | ✓ |
| `half_rcp_grid` | Reciprocal of every FP16 input | ✓ | - | ✓ |
| `half_sfu` | FP16 reciprocal, roots and logarithms | ✓ | - | ✓ |
| `half_sqrt` | Native half roots and inverse roots | ✓ | - | ✓ |
| `half_sqrt_grid` | Square root of every FP16 input | ✓ | - | ✓ |
| `mediump_load` | Precision of uniform reads | ✓ | ✓ | - |
| `reduce` | Sum order | ✓ | ✓ | ✓ |
| `reduce2` | Fused and separate accumulation | ✓ | ✓ | ✓ |
| `reduce3` | Which product gets fused with the addition | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## PTX

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `dump_alu` | Seven NVIDIA math instructions | - | - | ✓ |
| `dump_div16` | NVIDIA division rounded to FP16 | - | - | ✓ |
| `dump_exp` | NVIDIA exp2 and log2 | - | - | ✓ |
| `dump_fp16fma` | NVIDIA fused FP16 multiply-add | - | - | ✓ |
| `dump_recip` | NVIDIA reciprocal vs rounded division | - | - | ✓ |
| `dump_roots` | NVIDIA square root and inverse square root | - | - | ✓ |
| `dump_sqrt16` | NVIDIA square roots for all FP16 inputs | - | - | ✓ |

[Back to index](#probe-index)

## Quad

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `quad_center` | Pixel derivatives inside a triangle | ✓ | - | - |
| `quad_edges` | Pixel derivatives along triangle edges | ✓ | - | - |
| `quad_helpers` | Which neighboring lanes supplied derivatives | ✓ | - | - |
| `quad_lanes` | IDs of the three neighboring lanes | ✓ | - | - |
| `quad_thin` | Pixel derivatives on thin triangles | ✓ | - | - |

[Back to index](#probe-index)

## Raster

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `coverage` | Edge distances at two precisions | ✓ | ✓ | - |
| `discard` | Skip pixels past a vertical line | ✓ | ✓ | - |
| `edge_angles` | Edge coverage at 256 slopes | ✓ | ✓ | - |
| `edge_sweep` | Edge movement in 1/256 pixel steps | ✓ | ✓ | - |
| `guard_band` | Coverage with far-offscreen vertices | ✓ | ✓ | - |
| `line_strip` | Connected line segments | ✓ | ✓ | - |
| `lines` | Thin lines at different angles | ✓ | ✓ | - |
| `lines_w5` | Five-pixel line ends | ✓ | ✓ | - |
| `lines_wide` | Three-pixel line ends | ✓ | ✓ | - |
| `points` | Points at fractional positions | ✓ | ✓ | - |
| `polygon_line` | Wireframe triangle | ✓ | - | - |
| `quads` | Shifted and rotated rectangles | ✓ | ✓ | - |
| `shared_edges` | Coverage of adjacent triangles with fractional edges | ✓ | ✓ | - |
| `subpixel_tris` | Triangles smaller than a pixel | ✓ | ✓ | - |
| `tri_fan` | Triangles sharing a center | ✓ | ✓ | - |
| `tri_strip` | Triangles sharing an edge | ✓ | ✓ | - |
| `tri8` | One triangle from a rotated rectangle | ✓ | ✓ | - |
| `tri17` | Coverage as a distant vertex moves | ✓ | ✓ | - |
| `viewport_clip` | Coverage at the viewport boundary | ✓ | ✓ | - |

[Back to index](#probe-index)

## Reciprocal

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `recip_mantissa` | Reciprocals of consecutive floats from 1 to 2 | ✓ | ✓ | ✓ |
| `recip_powers` | Reciprocals near powers of two | ✓ | ✓ | ✓ |
| `recip_tiny` | Reciprocals near zero | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## Sample shading

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `shade_full` | Sample masks at 100% minimum sample shading | ✓ | ✓ | - |
| `shade_half` | Sample masks at 50% minimum sample shading | ✓ | ✓ | - |
| `shade_quarter` | Sample masks at 25% minimum sample shading | ✓ | ✓ | - |
| `shade_three_quarters` | Sample masks at 75% minimum sample shading | ✓ | ✓ | - |
| `shaded_edges` | Sample masks on slanted edges | ✓ | ✓ | - |
| `shaded_slivers` | Sample masks on thin triangles | ✓ | ✓ | - |

[Back to index](#probe-index)

## Setup

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `gradient_combo` | Gradient changes with size and winding | ✓ | ✓ | - |
| `gradient_x` | Horizontal color gradient | ✓ | ✓ | - |
| `gradient_y` | Vertical color gradient | ✓ | ✓ | - |
| `setup_anchor` | Two vertices tied at the top edge | ✓ | ✓ | - |
| `setup_area` | Corner weights as edge length changes | ✓ | ✓ | - |
| `setup_cancel` | Values where gradient terms nearly cancel | ✓ | ✓ | - |
| `setup_carry` | Attribute values around binary carries | ✓ | ✓ | - |
| `setup_difference` | Small attribute differences on a large base | ✓ | ✓ | - |
| `setup_exchange` | Exchanged attribute and edge factors | ✓ | ✓ | - |
| `setup_exponent` | Attribute exponents across the normal range | ✓ | ✓ | - |
| `setup_large` | Large triangle areas in 1/256 pixel steps | ✓ | ✓ | - |
| `setup_product` | Small changes to one corner value at fixed area | ✓ | ✓ | - |
| `setup_quad` | The same plane at all four pixel parities | ✓ | ✓ | - |
| `setup_recip` | Corner weights as width and height change | ✓ | ✓ | - |
| `setup_sign` | Positive and negative attribute deltas | ✓ | ✓ | - |
| `setup_sliver` | Coverage of thin and zero-area triangles | ✓ | ✓ | - |
| `setup_sparse` | Effect of changing one bit in an edge and a vertex value | ✓ | ✓ | - |
| `setup_tile_origin` | Values as a triangle crosses tile boundaries | ✓ | ✓ | - |
| `setup_translate` | Subpixel translations of a fixed plane | ✓ | ✓ | - |
| `setup_winding` | All six orders of three triangle vertices | ✓ | ✓ | - |
| `snap_ties` | Rounding at half a subpixel | ✓ | ✓ | - |
| `viewport_precision` | Interpolation after a non-power-of-two viewport transform | ✓ | ✓ | - |

[Back to index](#probe-index)

## SFU

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `angle_seam` | Angles across the negative horizontal axis | ✓ | ✓ | ✓ |
| `atan_axes` | atan2 on and near the axes | ✓ | ✓ | ✓ |
| `atan2grid` | atan2 in all four quadrants | ✓ | ✓ | ✓ |
| `atansweep` | atan and atan2 across a range of angles | ✓ | ✓ | ✓ |
| `exp_range` | Powers and logarithms | ✓ | ✓ | ✓ |
| `exp_steps` | Exponential results near integer inputs | ✓ | ✓ | ✓ |
| `inverse_trig` | Inverse trig functions near the endpoints | ✓ | ✓ | ✓ |
| `log_octaves` | Logarithms across binary exponents | ✓ | ✓ | ✓ |
| `pow_range` | Powers across fractional bases and exponents | ✓ | ✓ | ✓ |
| `rcpd` | Positive and negative reciprocals | ✓ | ✓ | ✓ |
| `root_octaves` | Roots and reciprocals from 1 to 4 | ✓ | ✓ | ✓ |
| `trig_quadrants` | Trig inputs near multiples of pi over two | ✓ | ✓ | ✓ |
| `trig_range` | Sine, cosine and tangent | ✓ | ✓ | ✓ |
| `trig_reduction` | Angles at increasing magnitudes | ✓ | ✓ | ✓ |
| `usqrt` | Math on uniform shader inputs | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## Stencil

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `stencil_clip` | Diamond-shaped clip mask | ✓ | ✓ | - |
| `stencil_decr` | Subtract one from the stencil | ✓ | ✓ | - |
| `stencil_decr_wrap` | Wrap below zero | ✓ | ✓ | - |
| `stencil_geq` | Reference at least the stencil value | ✓ | ✓ | - |
| `stencil_greater` | Reference above the stencil value | ✓ | ✓ | - |
| `stencil_incr` | Add one twice | ✓ | ✓ | - |
| `stencil_incr_wrap` | Wrap above 255 | ✓ | ✓ | - |
| `stencil_invert` | Invert all stencil bits | ✓ | ✓ | - |
| `stencil_keep` | Keep the original stencil value | ✓ | ✓ | - |
| `stencil_leq` | Reference at most the stencil value | ✓ | ✓ | - |
| `stencil_less` | Reference below the stencil value | ✓ | ✓ | - |
| `stencil_mask_lo4` | Compare the low four bits | ✓ | ✓ | - |
| `stencil_never` | Reject all pixels | ✓ | ✓ | - |
| `stencil_notequal` | Reject equal stencil values | ✓ | ✓ | - |
| `stencil_twosided` | Same stencil operation on both faces | ✓ | ✓ | - |
| `stencil_twosided_asym` | Different operations on each face | ✓ | ✓ | - |
| `stencil_wmask` | Write only the low four bits | ✓ | ✓ | - |
| `stencil_zero` | Reset the stencil to zero | ✓ | ✓ | - |

[Back to index](#probe-index)

## Subgroup

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `subgroup_ballot` | One bit per active lane | ✓ | - | - |
| `subgroup_lanes` | Lane ID and group size for each pixel | ✓ | - | - |
| `subgroup_shuffle` | Coordinates of the neighboring lane | ✓ | - | - |
| `subgroup_sum` | Group totals and running sums | ✓ | - | - |
| `subgroup_vote` | Group votes on alternating columns | ✓ | - | - |

[Back to index](#probe-index)

## Tessellation

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `tess_arc` | Points along a circular arc | ✓ | ✓ | - |
| `tess_bezier` | Points along a quadratic curve | ✓ | ✓ | - |
| `tess_equal` | Evenly spaced line segments | ✓ | ✓ | - |
| `tess_even` | Line segments with fractional even spacing | ✓ | ✓ | - |
| `tess_odd` | Line segments with fractional odd spacing | ✓ | ✓ | - |
| `tess_quads_equal` | Quads with equal spacing | ✓ | ✓ | - |
| `tess_quads_fractional_even` | Quads with fractional even spacing | ✓ | ✓ | - |
| `tess_quads_fractional_odd` | Quads with fractional odd spacing | ✓ | ✓ | - |
| `tess_triangles_equal` | Triangles with equal spacing | ✓ | ✓ | - |
| `tess_triangles_fractional_even` | Triangles with fractional even spacing | ✓ | ✓ | - |
| `tess_triangles_fractional_odd` | Triangles with fractional odd spacing | ✓ | ✓ | - |

[Back to index](#probe-index)

## Texture

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `bilinear_axis_x` | X weights across a single texel | ✓ | ✓ | ✓ |
| `bilinear_axis_y` | Y weights across a single texel | ✓ | ✓ | ✓ |
| `bilinear_cross` | Bilinear weights along the opposite diagonal | ✓ | ✓ | ✓ |
| `bilinear_diagonal` | Bilinear weights along the main diagonal | ✓ | ✓ | ✓ |
| `decode_fetch` | All 256 RGBA8 codes through texel fetch | ✓ | ✓ | ✓ |
| `decode_half` | Positive and negative half texture codes | ✓ | ✓ | ✓ |
| `decode_linear` | All 256 RGBA8 codes at linear texel centers | ✓ | ✓ | ✓ |
| `decode_nearest` | All 256 RGBA8 codes at nearest texel centers | ✓ | ✓ | ✓ |
| `decode_r8` | Single-channel byte decoding | ✓ | ✓ | ✓ |
| `decode_srgb` | All 256 sRGB codes as floating-point samples | ✓ | ✓ | - |
| `decode_unorm16` | All 65536 normalized 16-bit inputs | ✓ | ✓ | ✓ |
| `dump_bilin_f16` | Filtering between two FP16 texels | ✓ | ✓ | ✓ |
| `dump_bilin_spread` | Filtering across powers of two | ✓ | ✓ | ✓ |
| `dump_bilin_u8` | Filtering across a black-to-white edge | ✓ | ✓ | ✓ |
| `mirror_large` | Mirrored addresses at powers of two | ✓ | ✓ | - |
| `texture_alpha` | Color across a transparent edge | ✓ | ✓ | ✓ |
| `texture_edge_clamp` | Sampling across the image boundaries | ✓ | ✓ | - |
| `texture_half` | Bilinear filtering on FP16 texels | ✓ | ✓ | ✓ |
| `texture_linear` | Bilinear filtering on RGBA8 texels | ✓ | ✓ | ✓ |
| `texture_manual` | Four unfiltered red values around a sample | ✓ | ✓ | ✓ |
| `texture_nearest` | Nearest texel lookup | ✓ | ✓ | ✓ |
| `texture_npot` | Sampling a 37x37 texture at fractional positions | ✓ | ✓ | ✓ |
| `texture_r8` | Nearest sampling of an 8-bit mask | ✓ | ✓ | ✓ |
| `texture_r8_linear` | Bilinear filtering of an 8-bit mask | ✓ | ✓ | ✓ |
| `texture_srgb` | Filter alternating black and white sRGB texels | ✓ | ✓ | - |
| `texture_ties` | Bilinear weight rounding ties | ✓ | ✓ | ✓ |
| `texture_uv_affine` | Sampling under rotation and nonuniform scaling | ✓ | ✓ | - |
| `texture_uv_edges` | Coordinates around a rounding boundary | ✓ | ✓ | ✓ |
| `texture_uv_y` | Vertical subtexel rounding near half steps | ✓ | ✓ | ✓ |
| `texture_weights` | Weight of each of the four nearby texels | ✓ | ✓ | ✓ |
| `uvout` | Texture coordinates before sampling | ✓ | ✓ | - |
| `wrap_border` | Border color outside the texture | ✓ | ✓ | ✓ |
| `wrap_large_negative` | Negative texture addresses at powers of two | ✓ | ✓ | - |
| `wrap_large_positive` | Positive texture addresses at powers of two | ✓ | ✓ | - |
| `wrap_mirror` | Mirrored texture edges | ✓ | ✓ | ✓ |
| `wrap_repeat` | Repeating texture edges | ✓ | ✓ | ✓ |

[Back to index](#probe-index)

## Vertex fetch

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `fetch_fp16` | FP16 vertex values | ✓ | - | - |
| `fetch_fp32` | FP32 vertex values | ✓ | - | - |
| `fetch_r11g11b10` | R11G11B10 vertex values | ✓ | - | - |
| `fetch_rgb10a2` | Normalized RGB10A2 vertex values | ✓ | - | - |
| `fetch_rgb10a2_snorm` | Signed normalized RGB10A2 vertex values | ✓ | - | - |
| `fetch_rgb10a2_uint` | Unsigned RGB10A2 vertex values | ✓ | - | - |
| `fetch_sint8` | 8-bit signed integers from the vertex buffer | ✓ | - | - |
| `fetch_sint16` | 16-bit signed integers from the vertex buffer | ✓ | - | - |
| `fetch_sint32` | 32-bit signed integers from the vertex buffer | ✓ | - | - |
| `fetch_snorm8` | 8-bit signed normalized values from the vertex buffer | ✓ | - | - |
| `fetch_snorm16` | 16-bit signed normalized values from the vertex buffer | ✓ | - | - |
| `fetch_uint8` | 8-bit unsigned integers from the vertex buffer | ✓ | - | - |
| `fetch_uint16` | 16-bit unsigned integers from the vertex buffer | ✓ | - | - |
| `fetch_uint32` | 32-bit unsigned integers from the vertex buffer | ✓ | - | - |
| `fetch_unorm8` | 8-bit unsigned normalized values from the vertex buffer | ✓ | - | - |
| `fetch_unorm16` | 16-bit unsigned normalized values from the vertex buffer | ✓ | - | - |

[Back to index](#probe-index)

## Volume

| Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|:---:|:---:|:---:|
| `volume_linear` | Blended colors across eight texture slices | ✓ | ✓ | - |
| `volume_nearest` | Nearest texel in eight texture slices | ✓ | ✓ | - |
| `volume_z_boundary` | Blend between slices at fixed X and Y | ✓ | ✓ | - |

[Back to index](#probe-index)
