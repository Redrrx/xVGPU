> **Disclaimer:** This repository is created and maintained strictly for **educational and research purposes**. All code, tools, and documentation provided here are intended to demonstrate concepts and help developers understand system behavior.
>
> The author does not condone or encourage any unauthorized, malicious, or illegal use of this material. Users are solely responsible for ensuring their actions comply with all applicable local, state, and international laws, as well as the Terms of Service of any target platforms. Use at your own risk.

This is where i keep my GPU rendering reverse engineering research snippets, this repo is subject to unreasonable DMCA/takedown so make sure you back this up if it means anything to you.

| Family (42) | Probe (520) | What it records | Vulkan (511) | GLES (316) | OpenCL (109) |
|---|---|---|:---:|:---:|:---:|
| accumulator | `acc_alternating` | Running total after alternating additions and subtractions | ✓ | ✓ | ✓ |
| accumulator | `acc_fused` | Sum of fused multiply-adds | ✓ | ✓ | ✓ |
| accumulator | `acc_separate` | Sum of separately rounded products | ✓ | ✓ | ✓ |
| accumulator | `acc_steps` | Sum after repeated small additions | ✓ | ✓ | ✓ |
| alu | `add_order` | Same three values added in different orders | ✓ | ✓ | ✓ |
| alu | `alu` | 16 floating-point operations | ✓ | ✓ | ✓ |
| alu | `constant_order` | Effect of moving a constant in a sum | ✓ | ✓ | ✓ |
| alu | `denorm` | Arithmetic near zero | ✓ | ✓ | ✓ |
| alu | `derivatives` | Fine and coarse pixel derivatives | ✓ | - | - |
| alu | `div_const` | Division by 7 and multiplication by its reciprocal | ✓ | ✓ | ✓ |
| alu | `divide_pairs` | Two numbers divided in both directions | ✓ | ✓ | ✓ |
| alu | `dot4_order` | Four-term dot products in different orders | ✓ | ✓ | ✓ |
| alu | `float_to_int` | Truncation, floor and rounding to even | ✓ | ✓ | ✓ |
| alu | `fma_cancel` | Fused and separate results near zero | ✓ | ✓ | ✓ |
| alu | `minmax_special` | Min and max with NaNs and signed zero | ✓ | ✓ | ✓ |
| alu | `mul_carry` | Products near a mantissa carry | ✓ | ✓ | ✓ |
| alu | `mul_low_bits` | Products as the lowest bits change | ✓ | ✓ | ✓ |
| alu | `mul_scale` | Products over changing binary exponents | ✓ | ✓ | ✓ |
| alu | `nonfinite` | NaN payloads and infinities in arithmetic | ✓ | ✓ | ✓ |
| alu | `signed_zero` | Positive and negative zero in arithmetic | ✓ | ✓ | ✓ |
| alu | `subnormal_edges` | Values around the smallest normal float | ✓ | ✓ | ✓ |
| alu | `uniform_fold` | Rounding with constants and uniforms | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_2` | 2x filtering of one bright texel at different angles | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_4` | 4x filtering of one bright texel at different angles | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_8` | 8x filtering of one bright texel at different angles | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_16` | 16x filtering of one bright texel at different angles | ✓ | ✓ | - |
| aniso_taps | `aniso_x_2` | 2x filtering of one bright texel along X | ✓ | ✓ | - |
| aniso_taps | `aniso_x_4` | 4x filtering of one bright texel along X | ✓ | ✓ | - |
| aniso_taps | `aniso_x_8` | 8x filtering of one bright texel along X | ✓ | ✓ | - |
| aniso_taps | `aniso_x_16` | 16x filtering of one bright texel along X | ✓ | ✓ | - |
| blend | `blend` | Source over destination | ✓ | ✓ | - |
| blend | `blend_add` | Saturating additive blending | ✓ | ✓ | - |
| blend | `blend_const_tint` | Blending with a fixed tint | ✓ | ✓ | - |
| blend | `blend_copy` | Replace the destination color | ✓ | ✓ | - |
| blend | `blend_dither` | GLES dithering with alpha blending | - | ✓ | - |
| blend | `blend_dst_alpha` | Destination alpha as a blend factor | ✓ | ✓ | - |
| blend | `blend_dst_atop` | Destination atop source | ✓ | ✓ | - |
| blend | `blend_dst_in` | Destination inside source | ✓ | ✓ | - |
| blend | `blend_dst_out` | Destination outside source | ✓ | ✓ | - |
| blend | `blend_dst_over` | Destination over source | ✓ | ✓ | - |
| blend | `blend_fp16` | Source-over in an FP16 target | ✓ | ✓ | - |
| blend | `blend_layers` | Repeated alpha blending from one to 256 layers | ✓ | ✓ | - |
| blend | `blend_lighter` | Add both colors | ✓ | ✓ | - |
| blend | `blend_max` | Maximum blend operation | ✓ | ✓ | - |
| blend | `blend_min` | Minimum blend operation | ✓ | ✓ | - |
| blend | `blend_multiply` | Multiply colors with premultiplied alpha | ✓ | ✓ | - |
| blend | `blend_premul` | Source over with premultiplied alpha | ✓ | ✓ | - |
| blend | `blend_premultiply` | Source-alpha multiplication on transparent black | ✓ | ✓ | - |
| blend | `blend_reverse_subtract` | Destination minus source | ✓ | ✓ | - |
| blend | `blend_src_alpha` | Source alpha over a translucent destination | ✓ | ✓ | - |
| blend | `blend_src_atop` | Source atop destination | ✓ | ✓ | - |
| blend | `blend_src_in` | Source inside destination | ✓ | ✓ | - |
| blend | `blend_src_out` | Source outside destination | ✓ | ✓ | - |
| blend | `blend_srgb` | Source-over in an sRGB target | ✓ | ✓ | - |
| blend | `blend_subtract` | Source minus destination | ✓ | ✓ | - |
| blend | `blend_xor` | Exclude overlapping areas | ✓ | ✓ | - |
| blend | `bsweep_a` | Destination blend rounding | ✓ | ✓ | - |
| blend | `bsweep_b` | Source blend rounding | ✓ | ✓ | - |
| blend | `bsweep_c` | Rounding after adding both colors | ✓ | ✓ | - |
| blend | `bsweep_d` | Source colors between byte values | ✓ | ✓ | - |
| blend | `bsweep_e` | Source opacity between byte values | ✓ | ✓ | - |
| blend | `bsweep_f` | Source opacity at exact byte values | ✓ | ✓ | - |
| blend | `dst_read` | Read and multiply the previous pixel color | ✓ | ✓ | - |
| clipping | `clip_bottom` | Pixel values at the bottom clip plane | ✓ | - | - |
| clipping | `clip_corner` | Pixel values at the corner clip boundary | ✓ | - | - |
| clipping | `clip_eye` | Pixel values at the eye clip plane | ✓ | - | - |
| clipping | `clip_far` | Pixel values at the far clip plane | ✓ | - | - |
| clipping | `clip_left` | Pixel values at the left clip plane | ✓ | - | - |
| clipping | `clip_near` | Pixel values at the near clip plane | ✓ | - | - |
| clipping | `clip_right` | Pixel values at the right clip plane | ✓ | - | - |
| clipping | `clip_top` | Pixel values at the top clip plane | ✓ | - | - |
| clipping | `clip_user` | Pixel values at the custom clip plane | ✓ | - | - |
| color | `alpha_divide` | Color divided by alpha | ✓ | ✓ | ✓ |
| color | `clear_unorm` | Rounding when clearing 8-bit colors | ✓ | ✓ | ✓ |
| color | `color_mask_r` | Write only red | ✓ | ✓ | - |
| color | `color_mask_rgb` | Write RGB without changing alpha | ✓ | ✓ | - |
| color | `dither_ramp` | Gray ramp with dithering | - | ✓ | - |
| color | `dump_unorm` | Red bytes from a float ramp | ✓ | ✓ | ✓ |
| color | `encode_half_subnormal` | FP16 storage near the smallest normal value | ✓ | ✓ | ✓ |
| color | `encode_srgb` | Linear values stored in an sRGB attachment | ✓ | ✓ | - |
| color | `float_clamp` | Negative and over-range attachment writes | ✓ | ✓ | ✓ |
| color | `logic_invert` | Invert stored bits | ✓ | - | - |
| color | `logic_xor` | Bitwise XOR of two colors | ✓ | - | - |
| color | `ramp_alpha` | Gray ramp with varying opacity | ✓ | ✓ | ✓ |
| color | `ramp_plain` | Gray ramp without dithering | ✓ | ✓ | ✓ |
| color | `store_half` | FP16 attachment values | ✓ | ✓ | ✓ |
| color | `store_midpoints` | Floats around every adjacent byte midpoint | ✓ | ✓ | ✓ |
| color | `store_unorm` | Float to 8-bit color conversion | ✓ | ✓ | ✓ |
| comparison | `pcf_d16` | Filtered depth comparisons (D16) | ✓ | ✓ | - |
| comparison | `pcf_d32` | Filtered depth comparisons (D32) | ✓ | ✓ | - |
| comparison | `point_d16` | Nearest depth comparison (D16) | ✓ | ✓ | - |
| comparison | `point_d32` | Nearest depth comparison (D32) | ✓ | ✓ | - |
| comparison | `shadow_gather_d16` | Four depth comparisons (D16) | ✓ | ✓ | - |
| comparison | `shadow_gather_d32` | Four depth comparisons (D32) | ✓ | ✓ | - |
| compressed | `decode_bc1` | Decoded BC1 colors | ✓ | - | - |
| compressed | `decode_bc1_srgb` | Decoded BC1 sRGB colors | ✓ | - | - |
| compressed | `decode_bc2` | Decoded BC2 colors | ✓ | - | - |
| compressed | `decode_bc3` | Decoded BC3 colors | ✓ | - | - |
| compressed | `decode_bc4` | Decoded BC4 colors | ✓ | - | - |
| compressed | `decode_bc4_snorm` | Decoded BC4 SNORM colors | ✓ | - | - |
| compressed | `decode_bc5` | Decoded BC5 colors | ✓ | - | - |
| compressed | `decode_bc5_snorm` | Decoded BC5 SNORM colors | ✓ | - | - |
| compressed | `decode_bc6h` | Decoded BC6H colors | ✓ | - | - |
| compressed | `decode_bc6h_sfloat` | Decoded BC6H SFLOAT colors | ✓ | - | - |
| compressed | `decode_bc7` | Decoded BC7 colors | ✓ | - | - |
| compressed | `decode_bc7_srgb` | Decoded BC7 sRGB colors | ✓ | - | - |
| conservative | `conservative_over` | Pixels touched by a triangle | ✓ | - | - |
| conservative | `conservative_slivers` | Coverage of thin and zero-area triangles | ✓ | - | - |
| conservative | `conservative_under` | Pixels fully covered by a triangle | ✓ | - | - |
| cubemap | `cube_linear` | Cube face selection using linear filtering | ✓ | ✓ | - |
| cubemap | `cube_nearest` | Cube face selection using nearest filtering | ✓ | ✓ | - |
| cubemap | `cube_seams` | Colors near cube edges and corners | ✓ | ✓ | - |
| depth | `depth_always` | Accept every depth | ✓ | ✓ | - |
| depth | `depth_d32` | Less than 0.5 with 32-bit depth | ✓ | ✓ | - |
| depth | `depth_equal` | Depth equal to 0.5 | ✓ | ✓ | - |
| depth | `depth_geq` | Depth at least 0.5 | ✓ | ✓ | - |
| depth | `depth_greater` | Depth above 0.5 | ✓ | ✓ | - |
| depth | `depth_lequal` | Depth at most 0.5 | ✓ | ✓ | - |
| depth | `depth_never` | Reject every depth | ✓ | ✓ | - |
| depth | `depth_notequal` | Depth other than 0.5 | ✓ | ✓ | - |
| depth | `depth_test` | Depth below 0.5 | ✓ | ✓ | - |
| depth_bias | `bias_constant_d16` | D16 depth with constant bias | ✓ | - | - |
| depth_bias | `bias_constant_d24` | D24 depth with constant bias | ✓ | - | - |
| depth_bias | `bias_constant_d32` | D32 depth with constant bias | ✓ | - | - |
| depth_bias | `bias_fraction_d16` | D16 depth with fractional bias | ✓ | - | - |
| depth_bias | `bias_fraction_d24` | D24 depth with fractional bias | ✓ | - | - |
| depth_bias | `bias_fraction_d32` | D32 depth with fractional bias | ✓ | - | - |
| depth_bias | `bias_negative_d16` | D16 depth with negative bias | ✓ | - | - |
| depth_bias | `bias_negative_d24` | D24 depth with negative bias | ✓ | - | - |
| depth_bias | `bias_negative_d32` | D32 depth with negative bias | ✓ | - | - |
| depth_bias | `bias_slope_d16` | D16 depth with slope-based bias | ✓ | - | - |
| depth_bias | `bias_slope_d24` | D24 depth with slope-based bias | ✓ | - | - |
| depth_bias | `bias_slope_d32` | D32 depth with slope-based bias | ✓ | - | - |
| depth_interpolation | `depth_perspective` | Depth changes with varying W | ✓ | - | - |
| depth_interpolation | `depth_slope` | Depth changes across a sloped triangle | ✓ | - | - |
| depth_interpolation | `overlap_d16` | D16 depth where triangles overlap | ✓ | - | - |
| depth_interpolation | `overlap_d24` | D24 depth where triangles overlap | ✓ | - | - |
| depth_interpolation | `overlap_d32` | D32 depth where triangles overlap | ✓ | - | - |
| depth_interpolation | `perspective_d16` | D16 depth with perspective | ✓ | - | - |
| depth_interpolation | `perspective_d24` | D24 depth with perspective | ✓ | - | - |
| depth_interpolation | `perspective_d32` | D32 depth with perspective | ✓ | - | - |
| depth_interpolation | `plane_d16` | D16 depth on a sloped triangle | ✓ | - | - |
| depth_interpolation | `plane_d24` | D24 depth on a sloped triangle | ✓ | - | - |
| depth_interpolation | `plane_d32` | D32 depth on a sloped triangle | ✓ | - | - |
| depth_precision | `depth_store_d16` | Adjacent floats stored as D16 depth | ✓ | - | - |
| depth_precision | `depth_store_d24` | Adjacent floats stored as D24 depth | ✓ | - | - |
| depth_precision | `depth_store_d32` | Adjacent floats stored as D32 depth | ✓ | - | - |
| depth_stencil | `stencil_z_always` | Stencil bytes after the ALWAYS depth test | ✓ | - | - |
| depth_stencil | `stencil_z_equal` | Stencil bytes after the EQUAL depth test | ✓ | - | - |
| depth_stencil | `stencil_z_greater` | Stencil bytes after the GREATER depth test | ✓ | - | - |
| depth_stencil | `stencil_z_less` | Stencil bytes after the LESS depth test | ✓ | - | - |
| depth_stencil | `stencil_z_never` | Stencil bytes after the NEVER depth test | ✓ | - | - |
| draw | `indexed_quad` | Two triangles sharing vertices | ✓ | ✓ | - |
| draw | `indexed_tri` | A triangle drawn by index | ✓ | ✓ | - |
| draw | `indirect` | Draw command from a buffer | ✓ | ✓ | - |
| draw | `instanced` | Three copies of a triangle | ✓ | ✓ | - |
| draw | `load_split` | Keep pixels between draws | ✓ | ✓ | - |
| draw | `midpass_both` | Change viewport and clipping together | ✓ | ✓ | - |
| draw | `midpass_scissor` | Change the clip rectangle between draws | ✓ | ✓ | - |
| draw | `midpass_viewport` | Resize the viewport between draws | ✓ | ✓ | - |
| draw | `scissor` | Clip to a rectangle | ✓ | ✓ | - |
| draw | `ubo` | Read size from a uniform buffer | ✓ | ✓ | - |
| draw | `vtx_fp16` | FP16 vertex positions | ✓ | ✓ | - |
| draw | `xform_identity` | Unchanged vertex positions | ✓ | ✓ | - |
| draw | `xform_rotate` | 30 degree rotation | ✓ | ✓ | - |
| draw | `xform_scale` | Half-size triangles | ✓ | ✓ | - |
| draw | `xform_translate` | Move triangles by a fixed offset | ✓ | ✓ | - |
| filters | `blur_horizontal` | Four samples along a horizontal line | ✓ | ✓ | - |
| filters | `blur_linear` | 25-tap blur with bilinear filtering | ✓ | ✓ | ✓ |
| filters | `blur_nearest` | 25-tap blur with nearest sampling | ✓ | ✓ | ✓ |
| filters | `blur_vertical` | Four samples along a vertical line | ✓ | ✓ | - |
| filters | `blur16` | 16-tap FP16 blur | ✓ | - | ✓ |
| filters | `blur16_isolate` | One FP16 blur weight per page | ✓ | - | ✓ |
| filters | `blur16_ramp` | Blur with increasing FP16 weights | ✓ | - | ✓ |
| filters | `filter_alpha` | Filtered alpha and color at a transparent boundary | ✓ | ✓ | ✓ |
| filters | `filter_impulse` | Spread of a single bright texel | ✓ | ✓ | ✓ |
| filters | `filter_taps` | Four samples before adding them | ✓ | ✓ | ✓ |
| float_modes | `fp16_default` | FP16 with GPU defaults | ✓ | - | - |
| float_modes | `fp16_flush` | FP16 with tiny values flushed to zero | ✓ | - | - |
| float_modes | `fp16_preserve` | FP16 with tiny values preserved | ✓ | - | - |
| float_modes | `fp16_rne` | FP16 rounded to nearest, ties to even | ✓ | - | - |
| float_modes | `fp16_rtz` | FP16 rounded toward zero | ✓ | - | - |
| float_modes | `fp16_special` | FP16 with signed zeros, infinities and NaNs preserved | ✓ | - | - |
| float_modes | `fp32_default` | FP32 with GPU defaults | ✓ | - | - |
| float_modes | `fp32_flush` | FP32 with tiny values flushed to zero | ✓ | - | - |
| float_modes | `fp32_preserve` | FP32 with tiny values preserved | ✓ | - | - |
| float_modes | `fp32_rne` | FP32 rounded to nearest, ties to even | ✓ | - | - |
| float_modes | `fp32_rtz` | FP32 rounded toward zero | ✓ | - | - |
| float_modes | `fp32_special` | FP32 with signed zeros, infinities and NaNs preserved | ✓ | - | - |
| framebuffer | `blend_bgra8_raw` | BGRA8 after blending | ✓ | - | - |
| framebuffer | `blend_r8_raw` | R8 after blending | ✓ | - | - |
| framebuffer | `blend_r11g11b10_raw` | R11G11B10 after blending | ✓ | - | - |
| framebuffer | `blend_r16_raw` | R16 after blending | ✓ | - | - |
| framebuffer | `blend_r16f_raw` | R16F after blending | ✓ | - | - |
| framebuffer | `blend_r32f_raw` | R32F after blending | ✓ | - | - |
| framebuffer | `blend_rg8_raw` | RG8 after blending | ✓ | - | - |
| framebuffer | `blend_rg16_raw` | RG16 after blending | ✓ | - | - |
| framebuffer | `blend_rg16f_raw` | RG16F after blending | ✓ | - | - |
| framebuffer | `blend_rg32f_raw` | RG32F after blending | ✓ | - | - |
| framebuffer | `blend_rgb5a1_raw` | RGB5A1 after blending | ✓ | - | - |
| framebuffer | `blend_rgb10a2_raw` | RGB10A2 after blending | ✓ | - | - |
| framebuffer | `blend_rgb565_raw` | RGB565 after blending | ✓ | - | - |
| framebuffer | `blend_rgba4_raw` | RGBA4 after blending | ✓ | - | - |
| framebuffer | `blend_rgba8_raw` | RGBA8 after blending | ✓ | - | - |
| framebuffer | `blend_rgba16_raw` | RGBA16 after blending | ✓ | - | - |
| framebuffer | `blend_rgba16f_raw` | RGBA16F after blending | ✓ | - | - |
| framebuffer | `blend_rgba32f_raw` | RGBA32F after blending | ✓ | - | - |
| framebuffer | `blend_srgb8_alpha8_raw` | sRGB8 with alpha after blending | ✓ | - | - |
| framebuffer | `resolve_bgra8_raw` | BGRA8 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_r8_raw` | R8 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_r11g11b10_raw` | R11G11B10 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_r16_raw` | R16 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_r16f_raw` | R16F after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_r32f_raw` | R32F after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rg8_raw` | RG8 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rg16_raw` | RG16 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rg16f_raw` | RG16F after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rg32f_raw` | RG32F after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgb5a1_raw` | RGB5A1 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgb10a2_raw` | RGB10A2 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgb565_raw` | RGB565 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgba4_raw` | RGBA4 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgba8_raw` | RGBA8 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgba16_raw` | RGBA16 after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgba16f_raw` | RGBA16F after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_rgba32f_raw` | RGBA32F after MSAA resolve | ✓ | - | - |
| framebuffer | `resolve_srgb8_alpha8_raw` | sRGB8 with alpha after MSAA resolve | ✓ | - | - |
| framebuffer | `store_bgra8_raw` | BGRA8 after a color write | ✓ | - | - |
| framebuffer | `store_r8_raw` | R8 after a color write | ✓ | - | - |
| framebuffer | `store_r11g11b10_raw` | R11G11B10 after a color write | ✓ | - | - |
| framebuffer | `store_r16_raw` | R16 after a color write | ✓ | - | - |
| framebuffer | `store_r16f_raw` | R16F after a color write | ✓ | - | - |
| framebuffer | `store_r32f_raw` | R32F after a color write | ✓ | - | - |
| framebuffer | `store_rg8_raw` | RG8 after a color write | ✓ | - | - |
| framebuffer | `store_rg16_raw` | RG16 after a color write | ✓ | - | - |
| framebuffer | `store_rg16f_raw` | RG16F after a color write | ✓ | - | - |
| framebuffer | `store_rg32f_raw` | RG32F after a color write | ✓ | - | - |
| framebuffer | `store_rgb5a1_raw` | RGB5A1 after a color write | ✓ | - | - |
| framebuffer | `store_rgb10a2_raw` | RGB10A2 after a color write | ✓ | - | - |
| framebuffer | `store_rgb565_raw` | RGB565 after a color write | ✓ | - | - |
| framebuffer | `store_rgba4_raw` | RGBA4 after a color write | ✓ | - | - |
| framebuffer | `store_rgba8_raw` | RGBA8 after a color write | ✓ | - | - |
| framebuffer | `store_rgba16_raw` | RGBA16 after a color write | ✓ | - | - |
| framebuffer | `store_rgba16f_raw` | RGBA16F after a color write | ✓ | - | - |
| framebuffer | `store_rgba32f_raw` | RGBA32F after a color write | ✓ | - | - |
| framebuffer | `store_srgb8_alpha8_raw` | sRGB8 with alpha after a color write | ✓ | - | - |
| gather | `gather_alpha` | Four neighboring alpha values in GPU order | ✓ | ✓ | - |
| gather | `gather_blue` | Four neighboring blue values in GPU order | ✓ | ✓ | - |
| gather | `gather_green` | Four neighboring green values in GPU order | ✓ | ✓ | - |
| gather | `gather_offset` | Four texels at offset (-2, 1) | ✓ | ✓ | - |
| gather | `gather_red` | Four neighboring red values in GPU order | ✓ | ✓ | - |
| integer | `bit_scan` | First and last set bits, count and bit reversal | ✓ | - | - |
| integer | `carry_borrow` | Unsigned carry and borrow flags | ✓ | - | - |
| integer | `int_division` | Unsigned division and remainder | ✓ | - | - |
| integer | `int_product` | High and low words of signed products | ✓ | - | - |
| integer | `int_roundtrip` | Integers converted to floats and back | ✓ | - | - |
| integer | `pack_unorm` | Packed normalized and signed bytes | ✓ | - | - |
| integer | `shifts` | Signed and unsigned shifts | ✓ | - | - |
| integer | `uint_product` | High and low words of unsigned products | ✓ | - | - |
| interpolation | `bary` | Hardware barycentric coordinates | ✓ | - | - |
| interpolation | `centroid` | Interpolation at partly covered pixels | ✓ | ✓ | - |
| interpolation | `clipped_tri` | Colors on triangles that cross the viewport | ✓ | ✓ | - |
| interpolation | `envtri` | Custom triangles from VGPU_TRI | ✓ | ✓ | - |
| interpolation | `interp` | Vertex colors across triangles | ✓ | ✓ | - |
| interpolation | `interp2` | Fractional vertex colors | ✓ | ✓ | - |
| interpolation | `interpolation_phase` | Corner values as a triangle moves by a fraction of a pixel | ✓ | ✓ | - |
| interpolation | `perspective` | Perspective and linear coordinates | ✓ | ✓ | - |
| interpolation | `quad_derivatives` | Varying and derivatives across pixel quads | ✓ | ✓ | - |
| interpolation | `sample_interp` | Interpolation at each MSAA sample | ✓ | ✓ | - |
| interpolation | `w_sweep` | Corner weights as W changes | ✓ | ✓ | - |
| lod | `aniso_angle` | Texture filtering at different angles | ✓ | ✓ | - |
| lod | `aniso_ratio` | Texture filtering at different widths | ✓ | ✓ | - |
| lod | `anisotropic` | 4x anisotropic filtering | ✓ | ✓ | - |
| lod | `lod_bias` | Mip level after applying a bias | ✓ | ✓ | - |
| lod | `lod_clamp` | Mip level with upper and lower limits | ✓ | ✓ | - |
| lod | `lod_fraction` | Mip blend in small steps | ✓ | ✓ | - |
| lod | `lod_implicit` | Mip level chosen by the GPU | ✓ | ✓ | - |
| lod | `lod_implicit_linear` | Blend between GPU-selected mip levels | ✓ | ✓ | - |
| lod | `lod_magnify` | Switch from enlarging to shrinking a texture | ✓ | ✓ | - |
| lod | `lod_minify` | Mip level for a shrinking striped texture | ✓ | ✓ | - |
| lod | `lod_nearest_switch` | Where the nearest mip level changes | ✓ | ✓ | - |
| lod | `lod_negative` | Mip blend with decreasing texture coordinates | ✓ | ✓ | - |
| lod | `lod_octave_0` | Adjacent footprint sizes from 1 to 2 texels | ✓ | ✓ | - |
| lod | `lod_octave_1` | Adjacent footprint sizes from 2 to 4 texels | ✓ | ✓ | - |
| lod | `lod_octave_2` | Adjacent footprint sizes from 4 to 8 texels | ✓ | ✓ | - |
| lod | `lod_octave_3` | Adjacent footprint sizes from 8 to 16 texels | ✓ | ✓ | - |
| lod | `lod_octave_4` | Adjacent footprint sizes from 16 to 32 texels | ✓ | ✓ | - |
| lod | `lod_octave_5` | Adjacent footprint sizes from 32 to 64 texels | ✓ | ✓ | - |
| lod | `lod_query` | Selected and unclamped mip levels | ✓ | - | - |
| lod | `lod_rotated` | Mip selection as the sampling angle changes | ✓ | ✓ | - |
| lod | `lod_saturation` | Mip selection beyond the last level | ✓ | ✓ | - |
| lod | `lod_trilinear` | Blend between mip levels 2 and 3 | ✓ | ✓ | - |
| lod | `mip_generated` | Mip levels from a 64x64 texture | ✓ | ✓ | - |
| lod | `mip_generated_npot` | Mip levels from a 63x63 texture | ✓ | ✓ | - |
| lod | `mip_generated_srgb` | Mip levels from a 64x64 sRGB texture | ✓ | ✓ | - |
| lod | `mip_linear` | Blend between mip levels | ✓ | ✓ | - |
| lod | `mip_nearest` | Nearest sampling at mip level 2 | ✓ | ✓ | - |
| mixed_precision | `half_accumulate` | FP16 products added in FP16 | ✓ | - | - |
| mixed_precision | `half_inputs` | FP16 inputs multiplied and added in FP32 | ✓ | - | - |
| mixed_precision | `half_pairs` | Two FP16 products with opposite signs | ✓ | - | - |
| mixed_precision | `mixed_dot` | Dot products with FP16 and FP32 sums | ✓ | - | - |
| mixed_precision | `narrow_steps` | FP16 rounding after each operation | ✓ | - | - |
| msaa | `a2c` | Opacity to sample coverage | ✓ | ✓ | - |
| msaa | `a2c_ramp` | Coverage at each pixel in a 2x2 block | ✓ | ✓ | - |
| msaa | `centroid_mask` | Corner weights and covered samples | ✓ | ✓ | - |
| msaa | `msaa_alpha_blend` | Per-sample alpha blending across the byte range | ✓ | ✓ | - |
| msaa | `msaa_angles` | Per-sample coverage across edge slopes | ✓ | ✓ | - |
| msaa | `msaa_masks` | Output for every possible coverage mask | ✓ | ✓ | - |
| msaa | `msaa_overlap` | Overlapping opaque and translucent edges | ✓ | ✓ | - |
| msaa | `msaa_shared` | Shared edge ownership per sample | ✓ | ✓ | - |
| msaa | `resolve_all_orders` | Every ordering of 4 or 8 samples | ✓ | ✓ | - |
| msaa | `resolve_extremes` | Resolve alternating high and low byte values | ✓ | ✓ | - |
| msaa | `resolve_permutations` | Resolve identical samples in different slot orders | ✓ | ✓ | - |
| msaa | `resolve_sums` | Color resolves across sample distributions | ✓ | ✓ | - |
| msaa | `sample_positions` | MSAA sample locations | ✓ | ✓ | - |
| multiplier | `delta_product` | Product with one factor held fixed | ✓ | ✓ | - |
| multiplier | `mul_carry_chain` | Products with runs of trailing one bits | ✓ | ✓ | ✓ |
| multiplier | `mul_exponent_pairs` | Products as both exponents change | ✓ | ✓ | ✓ |
| multiplier | `mul_pair_grid` | Products across a grid of input pairs | ✓ | ✓ | ✓ |
| multiplier | `mul_single_bits` | Products with individual bits set | ✓ | ✓ | ✓ |
| multiplier | `unit_divisor` | A value multiplied by its reciprocal | ✓ | ✓ | - |
| packed | `decode_r11g11b10` | Decoded R11G11B10 colors | ✓ | - | - |
| packed | `decode_rgb5a1` | Decoded RGB5A1 colors | ✓ | - | - |
| packed | `decode_rgb9e5` | Decoded RGB9E5 colors | ✓ | - | - |
| packed | `decode_rgb10a2` | Decoded RGB10A2 colors | ✓ | - | - |
| packed | `decode_rgb565` | Decoded RGB565 colors | ✓ | - | - |
| packed | `decode_rgba4` | Decoded RGBA4 colors | ✓ | - | - |
| pipeline | `pass_half_blend` | FP16 pixels from the first pass, filtered and blended | ✓ | - | - |
| pipeline | `pass_half_fetch` | FP16 pixels from the first pass, read directly | ✓ | - | - |
| pipeline | `pass_half_linear` | FP16 pixels from the first pass, linearly filtered | ✓ | - | - |
| pipeline | `pass_rgba8_blend` | RGBA8 pixels from the first pass, filtered and blended | ✓ | - | - |
| pipeline | `pass_rgba8_fetch` | RGBA8 pixels from the first pass, read directly | ✓ | - | - |
| pipeline | `pass_rgba8_linear` | RGBA8 pixels from the first pass, linearly filtered | ✓ | - | - |
| pipeline | `pass_srgb_blend` | sRGB pixels from the first pass, filtered and blended | ✓ | - | - |
| pipeline | `pass_srgb_fetch` | sRGB pixels from the first pass, read directly | ✓ | - | - |
| pipeline | `pass_srgb_linear` | sRGB pixels from the first pass, linearly filtered | ✓ | - | - |
| precision | `gles_alu16` | Twelve mediump operations across three bands | ✓ | ✓ | - |
| precision | `gles_coverage` | Medium and high precision distances | ✓ | ✓ | - |
| precision | `gles_mediump` | Uniform vs arithmetic rounding | ✓ | ✓ | - |
| precision | `half_boundaries` | FP16 rounding limits | ✓ | ✓ | ✓ |
| precision | `half_div` | Half division and reciprocal operations | ✓ | - | ✓ |
| precision | `half_div_grid` | Division for every FP16 input | ✓ | - | ✓ |
| precision | `half_dot` | FP16 dot product order | ✓ | - | ✓ |
| precision | `half_fma` | Fused and separate half multiply-adds | ✓ | - | ✓ |
| precision | `half_fma_grid` | Fused multiply-add for every FP16 input | ✓ | - | ✓ |
| precision | `half_product_grid` | Multiplication for every FP16 input | ✓ | - | ✓ |
| precision | `half_rcp_grid` | Reciprocal of every FP16 input | ✓ | - | ✓ |
| precision | `half_sfu` | FP16 reciprocal, roots and logarithms | ✓ | - | ✓ |
| precision | `half_sqrt` | Native half roots and inverse roots | ✓ | - | ✓ |
| precision | `half_sqrt_grid` | Square root of every FP16 input | ✓ | - | ✓ |
| precision | `mediump_load` | Precision of uniform reads | ✓ | ✓ | - |
| precision | `reduce` | Sum order | ✓ | ✓ | ✓ |
| precision | `reduce2` | Fused and separate accumulation | ✓ | ✓ | ✓ |
| precision | `reduce3` | Which product gets fused with the addition | ✓ | ✓ | ✓ |
| ptx | `dump_alu` | Seven NVIDIA math instructions | - | - | ✓ |
| ptx | `dump_div16` | NVIDIA division rounded to FP16 | - | - | ✓ |
| ptx | `dump_exp` | NVIDIA exp2 and log2 | - | - | ✓ |
| ptx | `dump_fp16fma` | NVIDIA fused FP16 multiply-add | - | - | ✓ |
| ptx | `dump_recip` | NVIDIA reciprocal vs rounded division | - | - | ✓ |
| ptx | `dump_roots` | NVIDIA square root and inverse square root | - | - | ✓ |
| ptx | `dump_sqrt16` | NVIDIA square roots for all FP16 inputs | - | - | ✓ |
| quad | `quad_center` | Pixel derivatives inside a triangle | ✓ | - | - |
| quad | `quad_edges` | Pixel derivatives along triangle edges | ✓ | - | - |
| quad | `quad_helpers` | Which neighboring lanes supplied derivatives | ✓ | - | - |
| quad | `quad_lanes` | IDs of the three neighboring lanes | ✓ | - | - |
| quad | `quad_thin` | Pixel derivatives on thin triangles | ✓ | - | - |
| raster | `coverage` | Edge distances at two precisions | ✓ | ✓ | - |
| raster | `discard` | Skip pixels past a vertical line | ✓ | ✓ | - |
| raster | `edge_angles` | Edge coverage at 256 slopes | ✓ | ✓ | - |
| raster | `edge_sweep` | Edge movement in 1/256 pixel steps | ✓ | ✓ | - |
| raster | `guard_band` | Coverage with far-offscreen vertices | ✓ | ✓ | - |
| raster | `line_strip` | Connected line segments | ✓ | ✓ | - |
| raster | `lines` | Thin lines at different angles | ✓ | ✓ | - |
| raster | `lines_w5` | Five-pixel line ends | ✓ | ✓ | - |
| raster | `lines_wide` | Three-pixel line ends | ✓ | ✓ | - |
| raster | `points` | Points at fractional positions | ✓ | ✓ | - |
| raster | `polygon_line` | Wireframe triangle | ✓ | - | - |
| raster | `quads` | Shifted and rotated rectangles | ✓ | ✓ | - |
| raster | `shared_edges` | Coverage of adjacent triangles with fractional edges | ✓ | ✓ | - |
| raster | `subpixel_tris` | Triangles smaller than a pixel | ✓ | ✓ | - |
| raster | `tri_fan` | Triangles sharing a center | ✓ | ✓ | - |
| raster | `tri_strip` | Triangles sharing an edge | ✓ | ✓ | - |
| raster | `tri8` | One triangle from a rotated rectangle | ✓ | ✓ | - |
| raster | `tri17` | Coverage as a distant vertex moves | ✓ | ✓ | - |
| raster | `viewport_clip` | Coverage at the viewport boundary | ✓ | ✓ | - |
| reciprocal | `recip_mantissa` | Reciprocals of consecutive floats from 1 to 2 | ✓ | ✓ | ✓ |
| reciprocal | `recip_powers` | Reciprocals near powers of two | ✓ | ✓ | ✓ |
| reciprocal | `recip_tiny` | Reciprocals near zero | ✓ | ✓ | ✓ |
| sample_shading | `shade_full` | Sample masks at 100% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shade_half` | Sample masks at 50% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shade_quarter` | Sample masks at 25% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shade_three_quarters` | Sample masks at 75% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shaded_edges` | Sample masks on slanted edges | ✓ | ✓ | - |
| sample_shading | `shaded_slivers` | Sample masks on thin triangles | ✓ | ✓ | - |
| setup | `gradient_combo` | Gradient changes with size and winding | ✓ | ✓ | - |
| setup | `gradient_x` | Horizontal color gradient | ✓ | ✓ | - |
| setup | `gradient_y` | Vertical color gradient | ✓ | ✓ | - |
| setup | `setup_anchor` | Two vertices tied at the top edge | ✓ | ✓ | - |
| setup | `setup_area` | Corner weights as edge length changes | ✓ | ✓ | - |
| setup | `setup_cancel` | Values where gradient terms nearly cancel | ✓ | ✓ | - |
| setup | `setup_carry` | Attribute values around binary carries | ✓ | ✓ | - |
| setup | `setup_difference` | Small attribute differences on a large base | ✓ | ✓ | - |
| setup | `setup_exchange` | Exchanged attribute and edge factors | ✓ | ✓ | - |
| setup | `setup_exponent` | Attribute exponents across the normal range | ✓ | ✓ | - |
| setup | `setup_large` | Large triangle areas in 1/256 pixel steps | ✓ | ✓ | - |
| setup | `setup_product` | Small changes to one corner value at fixed area | ✓ | ✓ | - |
| setup | `setup_quad` | The same plane at all four pixel parities | ✓ | ✓ | - |
| setup | `setup_recip` | Corner weights as width and height change | ✓ | ✓ | - |
| setup | `setup_sign` | Positive and negative attribute deltas | ✓ | ✓ | - |
| setup | `setup_sliver` | Coverage of thin and zero-area triangles | ✓ | ✓ | - |
| setup | `setup_sparse` | Effect of changing one bit in an edge and a vertex value | ✓ | ✓ | - |
| setup | `setup_tile_origin` | Values as a triangle crosses tile boundaries | ✓ | ✓ | - |
| setup | `setup_translate` | Subpixel translations of a fixed plane | ✓ | ✓ | - |
| setup | `setup_winding` | All six orders of three triangle vertices | ✓ | ✓ | - |
| setup | `snap_ties` | Rounding at half a subpixel | ✓ | ✓ | - |
| setup | `viewport_precision` | Interpolation after a non-power-of-two viewport transform | ✓ | ✓ | - |
| sfu | `angle_seam` | Angles across the negative horizontal axis | ✓ | ✓ | ✓ |
| sfu | `atan_axes` | atan2 on and near the axes | ✓ | ✓ | ✓ |
| sfu | `atan2grid` | atan2 in all four quadrants | ✓ | ✓ | ✓ |
| sfu | `atansweep` | atan and atan2 across a range of angles | ✓ | ✓ | ✓ |
| sfu | `exp_range` | Powers and logarithms | ✓ | ✓ | ✓ |
| sfu | `exp_steps` | Exponential results near integer inputs | ✓ | ✓ | ✓ |
| sfu | `inverse_trig` | Inverse trig functions near the endpoints | ✓ | ✓ | ✓ |
| sfu | `log_octaves` | Logarithms across binary exponents | ✓ | ✓ | ✓ |
| sfu | `pow_range` | Powers across fractional bases and exponents | ✓ | ✓ | ✓ |
| sfu | `rcpd` | Positive and negative reciprocals | ✓ | ✓ | ✓ |
| sfu | `root_octaves` | Roots and reciprocals from 1 to 4 | ✓ | ✓ | ✓ |
| sfu | `trig_quadrants` | Trig inputs near multiples of pi over two | ✓ | ✓ | ✓ |
| sfu | `trig_range` | Sine, cosine and tangent | ✓ | ✓ | ✓ |
| sfu | `trig_reduction` | Angles at increasing magnitudes | ✓ | ✓ | ✓ |
| sfu | `usqrt` | Math on uniform shader inputs | ✓ | ✓ | ✓ |
| stencil | `stencil_clip` | Diamond-shaped clip mask | ✓ | ✓ | - |
| stencil | `stencil_decr` | Subtract one from the stencil | ✓ | ✓ | - |
| stencil | `stencil_decr_wrap` | Wrap below zero | ✓ | ✓ | - |
| stencil | `stencil_geq` | Reference at least the stencil value | ✓ | ✓ | - |
| stencil | `stencil_greater` | Reference above the stencil value | ✓ | ✓ | - |
| stencil | `stencil_incr` | Add one twice | ✓ | ✓ | - |
| stencil | `stencil_incr_wrap` | Wrap above 255 | ✓ | ✓ | - |
| stencil | `stencil_invert` | Invert all stencil bits | ✓ | ✓ | - |
| stencil | `stencil_keep` | Keep the original stencil value | ✓ | ✓ | - |
| stencil | `stencil_leq` | Reference at most the stencil value | ✓ | ✓ | - |
| stencil | `stencil_less` | Reference below the stencil value | ✓ | ✓ | - |
| stencil | `stencil_mask_lo4` | Compare the low four bits | ✓ | ✓ | - |
| stencil | `stencil_never` | Reject all pixels | ✓ | ✓ | - |
| stencil | `stencil_notequal` | Reject equal stencil values | ✓ | ✓ | - |
| stencil | `stencil_twosided` | Same stencil operation on both faces | ✓ | ✓ | - |
| stencil | `stencil_twosided_asym` | Different operations on each face | ✓ | ✓ | - |
| stencil | `stencil_wmask` | Write only the low four bits | ✓ | ✓ | - |
| stencil | `stencil_zero` | Reset the stencil to zero | ✓ | ✓ | - |
| subgroup | `subgroup_ballot` | One bit per active lane | ✓ | - | - |
| subgroup | `subgroup_lanes` | Lane ID and group size for each pixel | ✓ | - | - |
| subgroup | `subgroup_shuffle` | Coordinates of the neighboring lane | ✓ | - | - |
| subgroup | `subgroup_sum` | Group totals and running sums | ✓ | - | - |
| subgroup | `subgroup_vote` | Group votes on alternating columns | ✓ | - | - |
| tessellation | `tess_arc` | Points along a circular arc | ✓ | ✓ | - |
| tessellation | `tess_bezier` | Points along a quadratic curve | ✓ | ✓ | - |
| tessellation | `tess_equal` | Evenly spaced line segments | ✓ | ✓ | - |
| tessellation | `tess_even` | Line segments with fractional even spacing | ✓ | ✓ | - |
| tessellation | `tess_odd` | Line segments with fractional odd spacing | ✓ | ✓ | - |
| tessellation | `tess_quads_equal` | Quads with equal spacing | ✓ | ✓ | - |
| tessellation | `tess_quads_fractional_even` | Quads with fractional even spacing | ✓ | ✓ | - |
| tessellation | `tess_quads_fractional_odd` | Quads with fractional odd spacing | ✓ | ✓ | - |
| tessellation | `tess_triangles_equal` | Triangles with equal spacing | ✓ | ✓ | - |
| tessellation | `tess_triangles_fractional_even` | Triangles with fractional even spacing | ✓ | ✓ | - |
| tessellation | `tess_triangles_fractional_odd` | Triangles with fractional odd spacing | ✓ | ✓ | - |
| texture | `bilinear_axis_x` | X weights across a single texel | ✓ | ✓ | ✓ |
| texture | `bilinear_axis_y` | Y weights across a single texel | ✓ | ✓ | ✓ |
| texture | `bilinear_cross` | Bilinear weights along the opposite diagonal | ✓ | ✓ | ✓ |
| texture | `bilinear_diagonal` | Bilinear weights along the main diagonal | ✓ | ✓ | ✓ |
| texture | `decode_fetch` | All 256 RGBA8 codes through texel fetch | ✓ | ✓ | ✓ |
| texture | `decode_half` | Positive and negative half texture codes | ✓ | ✓ | ✓ |
| texture | `decode_linear` | All 256 RGBA8 codes at linear texel centers | ✓ | ✓ | ✓ |
| texture | `decode_nearest` | All 256 RGBA8 codes at nearest texel centers | ✓ | ✓ | ✓ |
| texture | `decode_r8` | Single-channel byte decoding | ✓ | ✓ | ✓ |
| texture | `decode_srgb` | All 256 sRGB codes as floating-point samples | ✓ | ✓ | - |
| texture | `decode_unorm16` | All 65536 normalized 16-bit inputs | ✓ | ✓ | ✓ |
| texture | `dump_bilin_f16` | Filtering between two FP16 texels | ✓ | ✓ | ✓ |
| texture | `dump_bilin_spread` | Filtering across powers of two | ✓ | ✓ | ✓ |
| texture | `dump_bilin_u8` | Filtering across a black-to-white edge | ✓ | ✓ | ✓ |
| texture | `mirror_large` | Mirrored addresses at powers of two | ✓ | ✓ | - |
| texture | `texture_alpha` | Color across a transparent edge | ✓ | ✓ | ✓ |
| texture | `texture_edge_clamp` | Sampling across the image boundaries | ✓ | ✓ | - |
| texture | `texture_half` | Bilinear filtering on FP16 texels | ✓ | ✓ | ✓ |
| texture | `texture_linear` | Bilinear filtering on RGBA8 texels | ✓ | ✓ | ✓ |
| texture | `texture_manual` | Four unfiltered red values around a sample | ✓ | ✓ | ✓ |
| texture | `texture_nearest` | Nearest texel lookup | ✓ | ✓ | ✓ |
| texture | `texture_npot` | Sampling a 37x37 texture at fractional positions | ✓ | ✓ | ✓ |
| texture | `texture_r8` | Nearest sampling of an 8-bit mask | ✓ | ✓ | ✓ |
| texture | `texture_r8_linear` | Bilinear filtering of an 8-bit mask | ✓ | ✓ | ✓ |
| texture | `texture_srgb` | Filter alternating black and white sRGB texels | ✓ | ✓ | - |
| texture | `texture_ties` | Bilinear weight rounding ties | ✓ | ✓ | ✓ |
| texture | `texture_uv_affine` | Sampling under rotation and nonuniform scaling | ✓ | ✓ | - |
| texture | `texture_uv_edges` | Coordinates around a rounding boundary | ✓ | ✓ | ✓ |
| texture | `texture_uv_y` | Vertical subtexel rounding near half steps | ✓ | ✓ | ✓ |
| texture | `texture_weights` | Weight of each of the four nearby texels | ✓ | ✓ | ✓ |
| texture | `uvout` | Texture coordinates before sampling | ✓ | ✓ | - |
| texture | `wrap_border` | Border color outside the texture | ✓ | ✓ | ✓ |
| texture | `wrap_large_negative` | Negative texture addresses at powers of two | ✓ | ✓ | - |
| texture | `wrap_large_positive` | Positive texture addresses at powers of two | ✓ | ✓ | - |
| texture | `wrap_mirror` | Mirrored texture edges | ✓ | ✓ | ✓ |
| texture | `wrap_repeat` | Repeating texture edges | ✓ | ✓ | ✓ |
| vertex_fetch | `fetch_fp16` | FP16 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_fp32` | FP32 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_r11g11b10` | R11G11B10 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_rgb10a2` | Normalized RGB10A2 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_rgb10a2_snorm` | Signed normalized RGB10A2 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_rgb10a2_uint` | Unsigned RGB10A2 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_sint8` | 8-bit signed integers from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_sint16` | 16-bit signed integers from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_sint32` | 32-bit signed integers from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_snorm8` | 8-bit signed normalized values from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_snorm16` | 16-bit signed normalized values from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_uint8` | 8-bit unsigned integers from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_uint16` | 16-bit unsigned integers from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_uint32` | 32-bit unsigned integers from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_unorm8` | 8-bit unsigned normalized values from the vertex buffer | ✓ | - | - |
| vertex_fetch | `fetch_unorm16` | 16-bit unsigned normalized values from the vertex buffer | ✓ | - | - |
| volume | `volume_linear` | Blended colors across eight texture slices | ✓ | ✓ | - |
| volume | `volume_nearest` | Nearest texel in eight texture slices | ✓ | ✓ | - |
| volume | `volume_z_boundary` | Blend between slices at fixed X and Y | ✓ | ✓ | - |
