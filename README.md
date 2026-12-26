> **Warning:** This repository may be taken down after a DMCA notice.

| Family | Probe | What it records | Vulkan | GLES | OpenCL |
|---|---|---|:---:|:---:|:---:|
| accumulator | `acc_alternating` | Alternating product signs under cancellation | ✓ | ✓ | ✓ |
| accumulator | `acc_fused` | Repeated fused products near a rounding boundary | ✓ | ✓ | ✓ |
| accumulator | `acc_separate` | Repeated separately rounded products | ✓ | ✓ | ✓ |
| accumulator | `acc_steps` | Roundoff after repeated small increments | ✓ | ✓ | ✓ |
| alu | `add_order` | Three addition orders under cancellation | ✓ | ✓ | ✓ |
| alu | `alu` | 16 floating-point operations | ✓ | ✓ | ✓ |
| alu | `constant_order` | Literal positions in a sum | ✓ | ✓ | ✓ |
| alu | `denorm` | Very small floating-point values | ✓ | ✓ | ✓ |
| alu | `derivatives` | Fine and coarse pixel derivatives | ✓ | - | - |
| alu | `div_const` | Constant, reciprocal and uniform division | ✓ | ✓ | ✓ |
| alu | `divide_pairs` | Division of independent mantissas | ✓ | ✓ | ✓ |
| alu | `dot4_order` | Four-component dot products under cancellation | ✓ | ✓ | ✓ |
| alu | `float_to_int` | Integer conversions around half steps | ✓ | ✓ | ✓ |
| alu | `fma_cancel` | Multiply-add results near cancellation | ✓ | ✓ | ✓ |
| alu | `minmax_special` | Min and max with NaNs and signed zero | ✓ | ✓ | ✓ |
| alu | `mul_carry` | Products near a mantissa carry | ✓ | ✓ | ✓ |
| alu | `mul_low_bits` | Mantissa low-bit multiplication | ✓ | ✓ | ✓ |
| alu | `mul_scale` | Products over changing binary exponents | ✓ | ✓ | ✓ |
| alu | `nonfinite` | NaN payloads and infinities in arithmetic | ✓ | ✓ | ✓ |
| alu | `signed_zero` | Positive and negative zero in arithmetic | ✓ | ✓ | ✓ |
| alu | `subnormal_edges` | Values around the smallest normal float | ✓ | ✓ | ✓ |
| alu | `uniform_fold` | Literal and uniform addition order | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_16` | 16x anisotropic impulse along rotated axes | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_2` | 2x anisotropic impulse along rotated axes | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_4` | 4x anisotropic impulse along rotated axes | ✓ | ✓ | - |
| aniso_taps | `aniso_angle_8` | 8x anisotropic impulse along rotated axes | ✓ | ✓ | - |
| aniso_taps | `aniso_x_16` | 16x anisotropic impulse along X | ✓ | ✓ | - |
| aniso_taps | `aniso_x_2` | 2x anisotropic impulse along X | ✓ | ✓ | - |
| aniso_taps | `aniso_x_4` | 4x anisotropic impulse along X | ✓ | ✓ | - |
| aniso_taps | `aniso_x_8` | 8x anisotropic impulse along X | ✓ | ✓ | - |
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
| blend | `blend` | Source over destination | ✓ | ✓ | - |
| blend | `bsweep_a` | Destination blend rounding | ✓ | ✓ | - |
| blend | `bsweep_b` | Source blend rounding | ✓ | ✓ | - |
| blend | `bsweep_c` | Rounding after adding both colors | ✓ | ✓ | - |
| blend | `bsweep_d` | Source colors between byte values | ✓ | ✓ | - |
| blend | `bsweep_e` | Source opacity between byte values | ✓ | ✓ | - |
| blend | `bsweep_f` | Source opacity at exact byte values | ✓ | ✓ | - |
| blend | `dst_read` | Read and multiply the previous pixel color | ✓ | ✓ | - |
| clipping | `clip_bottom` | Interpolated pixels across the bottom clip boundary | ✓ | - | - |
| clipping | `clip_corner` | Interpolated pixels across the corner clip boundary | ✓ | - | - |
| clipping | `clip_eye` | Interpolated pixels across the eye clip boundary | ✓ | - | - |
| clipping | `clip_far` | Interpolated pixels across the far clip boundary | ✓ | - | - |
| clipping | `clip_left` | Interpolated pixels across the left clip boundary | ✓ | - | - |
| clipping | `clip_near` | Interpolated pixels across the near clip boundary | ✓ | - | - |
| clipping | `clip_right` | Interpolated pixels across the right clip boundary | ✓ | - | - |
| clipping | `clip_top` | Interpolated pixels across the top clip boundary | ✓ | - | - |
| clipping | `clip_user` | Interpolated pixels across the user clip boundary | ✓ | - | - |
| color | `alpha_divide` | Shader division of color by nonzero alpha | ✓ | ✓ | ✓ |
| color | `clear_unorm` | Rounding when clearing 8-bit colors | ✓ | ✓ | ✓ |
| color | `color_mask_r` | Write only red | ✓ | ✓ | - |
| color | `color_mask_rgb` | Write RGB without changing alpha | ✓ | ✓ | - |
| color | `dither_ramp` | GLES dithered grayscale ramp across all rows | - | ✓ | - |
| color | `dump_unorm` | Red bytes from a float ramp | ✓ | ✓ | ✓ |
| color | `encode_half_subnormal` | FP16 storage near the smallest normal value | ✓ | ✓ | ✓ |
| color | `encode_srgb` | Linear values stored in an sRGB attachment | ✓ | ✓ | - |
| color | `float_clamp` | Negative and over-range attachment writes | ✓ | ✓ | ✓ |
| color | `logic_invert` | Invert stored bits | ✓ | - | - |
| color | `logic_xor` | Bitwise XOR of two colors | ✓ | - | - |
| color | `ramp_alpha` | Grayscale ramp with an independent alpha ramp | ✓ | ✓ | ✓ |
| color | `ramp_plain` | Grayscale ramp across all rows | ✓ | ✓ | ✓ |
| color | `store_half` | FP16 attachment values | ✓ | ✓ | ✓ |
| color | `store_midpoints` | Floats around every adjacent byte midpoint | ✓ | ✓ | ✓ |
| color | `store_unorm` | Float to 8-bit color conversion | ✓ | ✓ | ✓ |
| comparison | `pcf_d16` | D16 filtered depth comparisons | ✓ | ✓ | - |
| comparison | `pcf_d32` | D32 filtered depth comparisons | ✓ | ✓ | - |
| comparison | `point_d16` | D16 nearest depth comparisons | ✓ | ✓ | - |
| comparison | `point_d32` | D32 nearest depth comparisons | ✓ | ✓ | - |
| comparison | `shadow_gather_d16` | D16 depth comparison gather on four texels | ✓ | ✓ | - |
| comparison | `shadow_gather_d32` | D32 depth comparison gather on four texels | ✓ | ✓ | - |
| compressed | `decode_bc1_srgb` | BC1_RGBA_SRGB_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc1` | BC1_RGBA_UNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc2` | BC2_UNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc3` | BC3_UNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc4_snorm` | BC4_SNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc4` | BC4_UNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc5_snorm` | BC5_SNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc5` | BC5_UNORM_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc6h_sfloat` | BC6H_SFLOAT_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc6h` | BC6H_UFLOAT_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc7_srgb` | BC7_SRGB_BLOCK sampled as floats | ✓ | - | - |
| compressed | `decode_bc7` | BC7_UNORM_BLOCK sampled as floats | ✓ | - | - |
| conservative | `conservative_over` | Overestimated coverage at fractional edges | ✓ | - | - |
| conservative | `conservative_slivers` | Overestimated coverage of zero-area and thin triangles | ✓ | - | - |
| conservative | `conservative_under` | Underestimated coverage at fractional edges | ✓ | - | - |
| cubemap | `cube_linear` | Cube face selection using linear filtering | ✓ | ✓ | - |
| cubemap | `cube_nearest` | Cube face selection using nearest filtering | ✓ | ✓ | - |
| cubemap | `cube_seams` | Cube edges and corners at nearly equal direction magnitudes | ✓ | ✓ | - |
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
| depth_bias | `bias_fraction_d16` | D16 depth with fraction bias | ✓ | - | - |
| depth_bias | `bias_fraction_d24` | D24 depth with fraction bias | ✓ | - | - |
| depth_bias | `bias_fraction_d32` | D32 depth with fraction bias | ✓ | - | - |
| depth_bias | `bias_negative_d16` | D16 depth with negative bias | ✓ | - | - |
| depth_bias | `bias_negative_d24` | D24 depth with negative bias | ✓ | - | - |
| depth_bias | `bias_negative_d32` | D32 depth with negative bias | ✓ | - | - |
| depth_bias | `bias_slope_d16` | D16 depth with slope bias | ✓ | - | - |
| depth_bias | `bias_slope_d24` | D24 depth with slope bias | ✓ | - | - |
| depth_bias | `bias_slope_d32` | D32 depth with slope bias | ✓ | - | - |
| depth_interpolation | `depth_perspective` | Window depth and derivatives with varying W | ✓ | - | - |
| depth_interpolation | `depth_slope` | Window depth and derivatives with constant W | ✓ | - | - |
| depth_interpolation | `overlap_d16` | D16 values after overlap rasterization | ✓ | - | - |
| depth_interpolation | `overlap_d24` | D24 values after overlap rasterization | ✓ | - | - |
| depth_interpolation | `overlap_d32` | D32 values after overlap rasterization | ✓ | - | - |
| depth_interpolation | `perspective_d16` | D16 values after perspective rasterization | ✓ | - | - |
| depth_interpolation | `perspective_d24` | D24 values after perspective rasterization | ✓ | - | - |
| depth_interpolation | `perspective_d32` | D32 values after perspective rasterization | ✓ | - | - |
| depth_interpolation | `plane_d16` | D16 values after plane rasterization | ✓ | - | - |
| depth_interpolation | `plane_d24` | D24 values after plane rasterization | ✓ | - | - |
| depth_interpolation | `plane_d32` | D32 values after plane rasterization | ✓ | - | - |
| depth_precision | `depth_store_d16` | D16 storage of neighboring float depth values | ✓ | - | - |
| depth_precision | `depth_store_d24` | D24 storage of neighboring float depth values | ✓ | - | - |
| depth_precision | `depth_store_d32` | D32 storage of neighboring float depth values | ✓ | - | - |
| depth_stencil | `stencil_z_always` | Stored stencil after ALWAYS depth testing | ✓ | - | - |
| depth_stencil | `stencil_z_equal` | Stored stencil after EQUAL depth testing | ✓ | - | - |
| depth_stencil | `stencil_z_greater` | Stored stencil after GREATER depth testing | ✓ | - | - |
| depth_stencil | `stencil_z_less` | Stored stencil after LESS depth testing | ✓ | - | - |
| depth_stencil | `stencil_z_never` | Stored stencil after NEVER depth testing | ✓ | - | - |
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
| filters | `blur_horizontal` | Separate horizontal filtered taps on a single impulse | ✓ | ✓ | - |
| filters | `blur_linear` | 25-tap blur with bilinear filtering | ✓ | ✓ | ✓ |
| filters | `blur_nearest` | 25-tap blur with nearest sampling | ✓ | ✓ | ✓ |
| filters | `blur_vertical` | Separate vertical filtered taps on a single impulse | ✓ | ✓ | - |
| filters | `blur16_isolate` | One active FP16 blur tap per page | ✓ | - | ✓ |
| filters | `blur16_ramp` | Increasing FP16 tap weights | ✓ | - | ✓ |
| filters | `blur16` | 16-tap FP16 blur | ✓ | - | ✓ |
| filters | `filter_alpha` | Filtered alpha and color at a transparent boundary | ✓ | ✓ | ✓ |
| filters | `filter_impulse` | Single-texel impulse response under linear sampling | ✓ | ✓ | ✓ |
| filters | `filter_taps` | Four neighboring filtered samples before accumulation | ✓ | ✓ | ✓ |
| float_modes | `fp16_default` | FP16 arithmetic with device defaults | ✓ | - | - |
| float_modes | `fp16_flush` | FP16 arithmetic with DenormFlushToZero | ✓ | - | - |
| float_modes | `fp16_preserve` | FP16 arithmetic with DenormPreserve | ✓ | - | - |
| float_modes | `fp16_rne` | FP16 arithmetic with RoundingModeRTE | ✓ | - | - |
| float_modes | `fp16_rtz` | FP16 arithmetic with RoundingModeRTZ | ✓ | - | - |
| float_modes | `fp16_special` | FP16 arithmetic with SignedZeroInfNanPreserve | ✓ | - | - |
| float_modes | `fp32_default` | FP32 arithmetic with device defaults | ✓ | - | - |
| float_modes | `fp32_flush` | FP32 arithmetic with DenormFlushToZero | ✓ | - | - |
| float_modes | `fp32_preserve` | FP32 arithmetic with DenormPreserve | ✓ | - | - |
| float_modes | `fp32_rne` | FP32 arithmetic with RoundingModeRTE | ✓ | - | - |
| float_modes | `fp32_rtz` | FP32 arithmetic with RoundingModeRTZ | ✓ | - | - |
| float_modes | `fp32_special` | FP32 arithmetic with SignedZeroInfNanPreserve | ✓ | - | - |
| framebuffer | `blend_bgra8_raw` | blend into B8G8R8A8_UNORM | ✓ | - | - |
| framebuffer | `blend_r11g11b10_raw` | blend into B10G11R11_UFLOAT_PACK32 | ✓ | - | - |
| framebuffer | `blend_r16_raw` | blend into R16_UNORM | ✓ | - | - |
| framebuffer | `blend_r16f_raw` | blend into R16_SFLOAT | ✓ | - | - |
| framebuffer | `blend_r32f_raw` | blend into R32_SFLOAT | ✓ | - | - |
| framebuffer | `blend_r8_raw` | blend into R8_UNORM | ✓ | - | - |
| framebuffer | `blend_rg16_raw` | blend into R16G16_UNORM | ✓ | - | - |
| framebuffer | `blend_rg16f_raw` | blend into R16G16_SFLOAT | ✓ | - | - |
| framebuffer | `blend_rg32f_raw` | blend into R32G32_SFLOAT | ✓ | - | - |
| framebuffer | `blend_rg8_raw` | blend into R8G8_UNORM | ✓ | - | - |
| framebuffer | `blend_rgb10a2_raw` | blend into A2B10G10R10_UNORM_PACK32 | ✓ | - | - |
| framebuffer | `blend_rgb565_raw` | blend into R5G6B5_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `blend_rgb5a1_raw` | blend into R5G5B5A1_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `blend_rgba16_raw` | blend into R16G16B16A16_UNORM | ✓ | - | - |
| framebuffer | `blend_rgba16f_raw` | blend into R16G16B16A16_SFLOAT | ✓ | - | - |
| framebuffer | `blend_rgba32f_raw` | blend into R32G32B32A32_SFLOAT | ✓ | - | - |
| framebuffer | `blend_rgba4_raw` | blend into R4G4B4A4_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `blend_rgba8_raw` | blend into R8G8B8A8_UNORM | ✓ | - | - |
| framebuffer | `blend_srgb8_alpha8_raw` | blend into R8G8B8A8_SRGB | ✓ | - | - |
| framebuffer | `resolve_bgra8_raw` | resolve into B8G8R8A8_UNORM | ✓ | - | - |
| framebuffer | `resolve_r11g11b10_raw` | resolve into B10G11R11_UFLOAT_PACK32 | ✓ | - | - |
| framebuffer | `resolve_r16_raw` | resolve into R16_UNORM | ✓ | - | - |
| framebuffer | `resolve_r16f_raw` | resolve into R16_SFLOAT | ✓ | - | - |
| framebuffer | `resolve_r32f_raw` | resolve into R32_SFLOAT | ✓ | - | - |
| framebuffer | `resolve_r8_raw` | resolve into R8_UNORM | ✓ | - | - |
| framebuffer | `resolve_rg16_raw` | resolve into R16G16_UNORM | ✓ | - | - |
| framebuffer | `resolve_rg16f_raw` | resolve into R16G16_SFLOAT | ✓ | - | - |
| framebuffer | `resolve_rg32f_raw` | resolve into R32G32_SFLOAT | ✓ | - | - |
| framebuffer | `resolve_rg8_raw` | resolve into R8G8_UNORM | ✓ | - | - |
| framebuffer | `resolve_rgb10a2_raw` | resolve into A2B10G10R10_UNORM_PACK32 | ✓ | - | - |
| framebuffer | `resolve_rgb565_raw` | resolve into R5G6B5_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `resolve_rgb5a1_raw` | resolve into R5G5B5A1_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `resolve_rgba16_raw` | resolve into R16G16B16A16_UNORM | ✓ | - | - |
| framebuffer | `resolve_rgba16f_raw` | resolve into R16G16B16A16_SFLOAT | ✓ | - | - |
| framebuffer | `resolve_rgba32f_raw` | resolve into R32G32B32A32_SFLOAT | ✓ | - | - |
| framebuffer | `resolve_rgba4_raw` | resolve into R4G4B4A4_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `resolve_rgba8_raw` | resolve into R8G8B8A8_UNORM | ✓ | - | - |
| framebuffer | `resolve_srgb8_alpha8_raw` | resolve into R8G8B8A8_SRGB | ✓ | - | - |
| framebuffer | `store_bgra8_raw` | store into B8G8R8A8_UNORM | ✓ | - | - |
| framebuffer | `store_r11g11b10_raw` | store into B10G11R11_UFLOAT_PACK32 | ✓ | - | - |
| framebuffer | `store_r16_raw` | store into R16_UNORM | ✓ | - | - |
| framebuffer | `store_r16f_raw` | store into R16_SFLOAT | ✓ | - | - |
| framebuffer | `store_r32f_raw` | store into R32_SFLOAT | ✓ | - | - |
| framebuffer | `store_r8_raw` | store into R8_UNORM | ✓ | - | - |
| framebuffer | `store_rg16_raw` | store into R16G16_UNORM | ✓ | - | - |
| framebuffer | `store_rg16f_raw` | store into R16G16_SFLOAT | ✓ | - | - |
| framebuffer | `store_rg32f_raw` | store into R32G32_SFLOAT | ✓ | - | - |
| framebuffer | `store_rg8_raw` | store into R8G8_UNORM | ✓ | - | - |
| framebuffer | `store_rgb10a2_raw` | store into A2B10G10R10_UNORM_PACK32 | ✓ | - | - |
| framebuffer | `store_rgb565_raw` | store into R5G6B5_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `store_rgb5a1_raw` | store into R5G5B5A1_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `store_rgba16_raw` | store into R16G16B16A16_UNORM | ✓ | - | - |
| framebuffer | `store_rgba16f_raw` | store into R16G16B16A16_SFLOAT | ✓ | - | - |
| framebuffer | `store_rgba32f_raw` | store into R32G32B32A32_SFLOAT | ✓ | - | - |
| framebuffer | `store_rgba4_raw` | store into R4G4B4A4_UNORM_PACK16 | ✓ | - | - |
| framebuffer | `store_rgba8_raw` | store into R8G8B8A8_UNORM | ✓ | - | - |
| framebuffer | `store_srgb8_alpha8_raw` | store into R8G8B8A8_SRGB | ✓ | - | - |
| gather | `gather_alpha` | Gather the alpha channel in native tap order | ✓ | ✓ | - |
| gather | `gather_blue` | Gather the blue channel in native tap order | ✓ | ✓ | - |
| gather | `gather_green` | Gather the green channel in native tap order | ✓ | ✓ | - |
| gather | `gather_offset` | Gather at a signed texel offset | ✓ | ✓ | - |
| gather | `gather_red` | Gather the red channel in native tap order | ✓ | ✓ | - |
| integer | `bit_scan` | First and last set bit, population and bit reversal | ✓ | - | - |
| integer | `carry_borrow` | Unsigned carry and borrow flags | ✓ | - | - |
| integer | `int_division` | Unsigned division and remainder | ✓ | - | - |
| integer | `int_product` | High and low words of signed products | ✓ | - | - |
| integer | `int_roundtrip` | Integer to float conversion around precision boundaries | ✓ | - | - |
| integer | `pack_unorm` | Packed normalized and signed bytes | ✓ | - | - |
| integer | `shifts` | Signed and unsigned shifts | ✓ | - | - |
| integer | `uint_product` | High and low words of unsigned products | ✓ | - | - |
| interpolation | `bary` | Hardware barycentric coordinates | ✓ | - | - |
| interpolation | `centroid` | Interpolation at partly covered pixels | ✓ | ✓ | - |
| interpolation | `clipped_tri` | Colors on triangles that cross the viewport | ✓ | ✓ | - |
| interpolation | `envtri` | Custom triangles from VGPU_TRI | ✓ | ✓ | - |
| interpolation | `interp` | Vertex colors across triangles | ✓ | ✓ | - |
| interpolation | `interp2` | Fractional vertex colors | ✓ | ✓ | - |
| interpolation | `interpolation_phase` | One translated triangle with signed vertex values | ✓ | ✓ | - |
| interpolation | `perspective` | Perspective and linear coordinates | ✓ | ✓ | - |
| interpolation | `quad_derivatives` | Varying and derivatives across pixel quads | ✓ | ✓ | - |
| interpolation | `sample_interp` | Interpolation at each MSAA sample | ✓ | ✓ | - |
| interpolation | `w_sweep` | Perspective weights with fractional clip W | ✓ | ✓ | - |
| lod | `aniso_angle` | Anisotropic footprint across orientations | ✓ | ✓ | - |
| lod | `aniso_ratio` | Anisotropic footprint across aspect ratios | ✓ | ✓ | - |
| lod | `anisotropic` | 4x anisotropic filtering | ✓ | ✓ | - |
| lod | `lod_bias` | Implicit level selection with shader bias | ✓ | ✓ | - |
| lod | `lod_clamp` | Mip selection clamped to a fractional range | ✓ | ✓ | - |
| lod | `lod_fraction` | Fine derivative steps across one mip octave | ✓ | ✓ | - |
| lod | `lod_implicit_linear` | Blending of tagged mip levels with implicit derivatives | ✓ | ✓ | - |
| lod | `lod_implicit` | Mip levels from implicit horizontal and vertical derivatives | ✓ | ✓ | - |
| lod | `lod_magnify` | Magnification to minification transition | ✓ | ✓ | - |
| lod | `lod_minify` | Implicit mip choice when reducing a striped texture | ✓ | ✓ | - |
| lod | `lod_nearest_switch` | Nearest mip switches across one octave | ✓ | ✓ | - |
| lod | `lod_negative` | Mip blending with negative derivatives | ✓ | ✓ | - |
| lod | `lod_octave_0` | Adjacent footprint sizes from 1 to 2 texels | ✓ | ✓ | - |
| lod | `lod_octave_1` | Adjacent footprint sizes from 2 to 4 texels | ✓ | ✓ | - |
| lod | `lod_octave_2` | Adjacent footprint sizes from 4 to 8 texels | ✓ | ✓ | - |
| lod | `lod_octave_3` | Adjacent footprint sizes from 8 to 16 texels | ✓ | ✓ | - |
| lod | `lod_octave_4` | Adjacent footprint sizes from 16 to 32 texels | ✓ | ✓ | - |
| lod | `lod_octave_5` | Adjacent footprint sizes from 32 to 64 texels | ✓ | ✓ | - |
| lod | `lod_query` | Unclamped and selected mip levels reported by the sampler | ✓ | - | - |
| lod | `lod_rotated` | Mip selection under rotated gradients | ✓ | ✓ | - |
| lod | `lod_saturation` | Upper mip selection at large footprints | ✓ | ✓ | - |
| lod | `lod_trilinear` | Fractional mip weights across a full level | ✓ | ✓ | - |
| lod | `mip_generated_npot` | 63x63 GPU-generated mip chain | ✓ | ✓ | - |
| lod | `mip_generated_srgb` | 64x64 GPU-generated sRGB mip chain | ✓ | ✓ | - |
| lod | `mip_generated` | 64x64 GPU-generated mip chain | ✓ | ✓ | - |
| lod | `mip_linear` | Blend between mip levels | ✓ | ✓ | - |
| lod | `mip_nearest` | Nearest sampling at mip level 2 | ✓ | ✓ | - |
| mixed_precision | `half_accumulate` | Half product and half accumulation chains | ✓ | - | - |
| mixed_precision | `half_inputs` | Half inputs multiplied into a float accumulator | ✓ | - | - |
| mixed_precision | `half_pairs` | Two half products with opposite signs | ✓ | - | - |
| mixed_precision | `mixed_dot` | Half products accumulated in float | ✓ | - | - |
| mixed_precision | `narrow_steps` | Round to half at successive multiply-add stages | ✓ | - | - |
| msaa | `a2c_ramp` | Coverage at each pixel in a 2x2 block | ✓ | ✓ | - |
| msaa | `a2c` | Opacity to sample coverage | ✓ | ✓ | - |
| msaa | `centroid_mask` | Centroid coordinates and primitive coverage masks | ✓ | ✓ | - |
| msaa | `msaa_alpha_blend` | Per-sample alpha blending across the byte range | ✓ | ✓ | - |
| msaa | `msaa_angles` | Per-sample coverage across edge slopes | ✓ | ✓ | - |
| msaa | `msaa_masks` | Output for every possible coverage mask | ✓ | ✓ | - |
| msaa | `msaa_overlap` | Overlapping opaque and translucent edges | ✓ | ✓ | - |
| msaa | `msaa_shared` | Shared edge ownership per sample | ✓ | ✓ | - |
| msaa | `resolve_all_orders` | Every ordering of four or eight distinct sample values | ✓ | ✓ | - |
| msaa | `resolve_extremes` | Resolve alternating high and low byte values | ✓ | ✓ | - |
| msaa | `resolve_permutations` | Resolve identical samples in different slot orders | ✓ | ✓ | - |
| msaa | `resolve_sums` | Color resolves across sample distributions | ✓ | ✓ | - |
| msaa | `sample_positions` | MSAA sample locations | ✓ | ✓ | - |
| multiplier | `delta_product` | Changing one factor at a fixed partner | ✓ | ✓ | - |
| multiplier | `mul_carry_chain` | Mantissa carry lengths and signed products | ✓ | ✓ | ✓ |
| multiplier | `mul_exponent_pairs` | Crossed operand exponents at fixed mantissas | ✓ | ✓ | ✓ |
| multiplier | `mul_pair_grid` | Independent 16-bit mantissa sweeps on both factors | ✓ | ✓ | ✓ |
| multiplier | `mul_single_bits` | Products of sparse mantissas at each bit position | ✓ | ✓ | ✓ |
| multiplier | `unit_divisor` | Reciprocal multiplication at full mantissa resolution | ✓ | ✓ | - |
| packed | `decode_r11g11b10` | B10G11R11_UFLOAT_PACK32 sampled as floats | ✓ | - | - |
| packed | `decode_rgb10a2` | A2B10G10R10_UNORM_PACK32 sampled as floats | ✓ | - | - |
| packed | `decode_rgb565` | R5G6B5_UNORM_PACK16 sampled as floats | ✓ | - | - |
| packed | `decode_rgb5a1` | R5G5B5A1_UNORM_PACK16 sampled as floats | ✓ | - | - |
| packed | `decode_rgb9e5` | E5B9G9R9_UFLOAT_PACK32 sampled as floats | ✓ | - | - |
| packed | `decode_rgba4` | R4G4B4A4_UNORM_PACK16 sampled as floats | ✓ | - | - |
| pipeline | `pass_half_blend` | half attachment bytes sampled with blend | ✓ | - | - |
| pipeline | `pass_half_fetch` | half attachment bytes sampled with fetch | ✓ | - | - |
| pipeline | `pass_half_linear` | half attachment bytes sampled with linear | ✓ | - | - |
| pipeline | `pass_rgba8_blend` | rgba8 attachment bytes sampled with blend | ✓ | - | - |
| pipeline | `pass_rgba8_fetch` | rgba8 attachment bytes sampled with fetch | ✓ | - | - |
| pipeline | `pass_rgba8_linear` | rgba8 attachment bytes sampled with linear | ✓ | - | - |
| pipeline | `pass_srgb_blend` | srgb attachment bytes sampled with blend | ✓ | - | - |
| pipeline | `pass_srgb_fetch` | srgb attachment bytes sampled with fetch | ✓ | - | - |
| pipeline | `pass_srgb_linear` | srgb attachment bytes sampled with linear | ✓ | - | - |
| precision | `gles_alu16` | Twelve mediump operations across three bands | ✓ | ✓ | - |
| precision | `gles_coverage` | Medium and high precision distances | ✓ | ✓ | - |
| precision | `gles_mediump` | Uniform vs arithmetic rounding | ✓ | ✓ | - |
| precision | `half_boundaries` | FP16 rounding limits | ✓ | ✓ | ✓ |
| precision | `half_div_grid` | div across all half encodings | ✓ | - | ✓ |
| precision | `half_div` | Half division and reciprocal operations | ✓ | - | ✓ |
| precision | `half_dot` | FP16 dot product order | ✓ | - | ✓ |
| precision | `half_fma_grid` | fma across all half encodings | ✓ | - | ✓ |
| precision | `half_fma` | Fused and separate half multiply-adds | ✓ | - | ✓ |
| precision | `half_product_grid` | product across all half encodings | ✓ | - | ✓ |
| precision | `half_rcp_grid` | rcp across all half encodings | ✓ | - | ✓ |
| precision | `half_sfu` | FP16 reciprocal, roots and logarithms | ✓ | - | ✓ |
| precision | `half_sqrt_grid` | sqrt across all half encodings | ✓ | - | ✓ |
| precision | `half_sqrt` | Native half roots and inverse roots | ✓ | - | ✓ |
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
| quad | `quad_center` | Fine derivatives at center pixels | ✓ | - | - |
| quad | `quad_edges` | Fine derivatives at edges pixels | ✓ | - | - |
| quad | `quad_helpers` | Helper lanes next to uncovered pixels | ✓ | - | - |
| quad | `quad_lanes` | Quad neighbor lane IDs | ✓ | - | - |
| quad | `quad_thin` | Fine derivatives at thin pixels | ✓ | - | - |
| raster | `coverage` | Edge distances at two precisions | ✓ | ✓ | - |
| raster | `discard` | Skip pixels past a vertical line | ✓ | ✓ | - |
| raster | `edge_angles` | Edge coverage at 256 slopes | ✓ | ✓ | - |
| raster | `edge_sweep` | Edge movement in 1/256 pixel steps | ✓ | ✓ | - |
| raster | `guard_band` | Coverage with far-offscreen vertices | ✓ | ✓ | - |
| raster | `line_strip` | Connected line segments | ✓ | ✓ | - |
| raster | `lines_w5` | Five-pixel line ends | ✓ | ✓ | - |
| raster | `lines_wide` | Three-pixel line ends | ✓ | ✓ | - |
| raster | `lines` | Thin lines at different angles | ✓ | ✓ | - |
| raster | `points` | Points at fractional positions | ✓ | ✓ | - |
| raster | `polygon_line` | Wireframe triangle | ✓ | - | - |
| raster | `quads` | Shifted and rotated rectangles | ✓ | ✓ | - |
| raster | `shared_edges` | Coverage of adjacent triangles with fractional edges | ✓ | ✓ | - |
| raster | `subpixel_tris` | Triangles smaller than a pixel | ✓ | ✓ | - |
| raster | `tri_fan` | Triangles sharing a center | ✓ | ✓ | - |
| raster | `tri_strip` | Triangles sharing an edge | ✓ | ✓ | - |
| raster | `tri17` | Coverage as a distant vertex moves | ✓ | ✓ | - |
| raster | `tri8` | One triangle from a rotated rectangle | ✓ | ✓ | - |
| raster | `viewport_clip` | Coverage at the viewport boundary | ✓ | ✓ | - |
| reciprocal | `recip_mantissa` | Adjacent divisors across a full mantissa octave | ✓ | ✓ | ✓ |
| reciprocal | `recip_powers` | Reciprocals on both sides of powers of two | ✓ | ✓ | ✓ |
| reciprocal | `recip_tiny` | Reciprocals of subnormal and small normal inputs | ✓ | ✓ | ✓ |
| sample_shading | `shade_full` | Fragment inputs at 100% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shade_half` | Fragment inputs at 50% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shade_quarter` | Fragment inputs at 25% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shade_three_quarters` | Fragment inputs at 75% minimum sample shading | ✓ | ✓ | - |
| sample_shading | `shaded_edges` | Fractional invocation masks at slanted edges | ✓ | ✓ | - |
| sample_shading | `shaded_slivers` | Fractional invocation masks at thin triangles | ✓ | ✓ | - |
| setup | `gradient_combo` | Gradient changes with size and winding | ✓ | ✓ | - |
| setup | `gradient_x` | Horizontal color gradient | ✓ | ✓ | - |
| setup | `gradient_y` | Vertical color gradient | ✓ | ✓ | - |
| setup | `setup_anchor` | Two vertices tied for minimum height | ✓ | ✓ | - |
| setup | `setup_area` | Area reciprocal at fractional edge lengths | ✓ | ✓ | - |
| setup | `setup_cancel` | Opposing gradient terms near cancellation | ✓ | ✓ | - |
| setup | `setup_carry` | Attribute values around binary carries | ✓ | ✓ | - |
| setup | `setup_difference` | Small attribute differences on a large base | ✓ | ✓ | - |
| setup | `setup_exchange` | Exchanged attribute and edge factors | ✓ | ✓ | - |
| setup | `setup_exponent` | Attribute exponents across the normal range | ✓ | ✓ | - |
| setup | `setup_large` | Large triangle areas in 1/256 pixel steps | ✓ | ✓ | - |
| setup | `setup_product` | Attribute mantissa bits at fixed triangle area | ✓ | ✓ | - |
| setup | `setup_quad` | The same plane at all four pixel parities | ✓ | ✓ | - |
| setup | `setup_recip` | Independent width and height steps at a fixed right angle | ✓ | ✓ | - |
| setup | `setup_sign` | Positive and negative attribute deltas | ✓ | ✓ | - |
| setup | `setup_sliver` | Coverage of thin and zero-area triangles | ✓ | ✓ | - |
| setup | `setup_sparse` | One attribute bit and one fractional edge bit | ✓ | ✓ | - |
| setup | `setup_tile_origin` | Plane translation across pixel and tile boundaries | ✓ | ✓ | - |
| setup | `setup_translate` | Subpixel translations of a fixed plane | ✓ | ✓ | - |
| setup | `setup_winding` | All six orders of the same three vertices | ✓ | ✓ | - |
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
| sfu | `rcpd` | FP32 divisor and reciprocal values | ✓ | ✓ | ✓ |
| sfu | `root_octaves` | Root and reciprocal instructions over both exponent parities | ✓ | ✓ | ✓ |
| sfu | `trig_quadrants` | Trig inputs near multiples of pi over two | ✓ | ✓ | ✓ |
| sfu | `trig_range` | Sine, cosine and tangent | ✓ | ✓ | ✓ |
| sfu | `trig_reduction` | Angles at increasing magnitudes | ✓ | ✓ | ✓ |
| sfu | `usqrt` | Math on uniform shader inputs | ✓ | ✓ | ✓ |
| stencil | `stencil_clip` | Diamond-shaped clip mask | ✓ | ✓ | - |
| stencil | `stencil_decr_wrap` | Wrap below zero | ✓ | ✓ | - |
| stencil | `stencil_decr` | Subtract one from the stencil | ✓ | ✓ | - |
| stencil | `stencil_geq` | Reference at least the stencil value | ✓ | ✓ | - |
| stencil | `stencil_greater` | Reference above the stencil value | ✓ | ✓ | - |
| stencil | `stencil_incr_wrap` | Wrap above 255 | ✓ | ✓ | - |
| stencil | `stencil_incr` | Add one twice | ✓ | ✓ | - |
| stencil | `stencil_invert` | Invert all stencil bits | ✓ | ✓ | - |
| stencil | `stencil_keep` | Keep the original stencil value | ✓ | ✓ | - |
| stencil | `stencil_leq` | Reference at most the stencil value | ✓ | ✓ | - |
| stencil | `stencil_less` | Reference below the stencil value | ✓ | ✓ | - |
| stencil | `stencil_mask_lo4` | Compare the low four bits | ✓ | ✓ | - |
| stencil | `stencil_never` | Reject all pixels | ✓ | ✓ | - |
| stencil | `stencil_notequal` | Reject equal stencil values | ✓ | ✓ | - |
| stencil | `stencil_twosided_asym` | Different operations on each face | ✓ | ✓ | - |
| stencil | `stencil_twosided` | Same stencil operation on both faces | ✓ | ✓ | - |
| stencil | `stencil_wmask` | Write only the low four bits | ✓ | ✓ | - |
| stencil | `stencil_zero` | Reset the stencil to zero | ✓ | ✓ | - |
| subgroup | `subgroup_ballot` | Active lane ballot including partial edge quads | ✓ | - | - |
| subgroup | `subgroup_lanes` | Fragment lane ID and subgroup width | ✓ | - | - |
| subgroup | `subgroup_shuffle` | Neighbor lane coordinates and invocation ID | ✓ | - | - |
| subgroup | `subgroup_sum` | Native subgroup reductions and prefix sums | ✓ | - | - |
| subgroup | `subgroup_vote` | Subgroup votes on a checkerboard | ✓ | - | - |
| tessellation | `tess_arc` | Hardware tessellation along a circular arc | ✓ | ✓ | - |
| tessellation | `tess_bezier` | Hardware tessellation along a quadratic curve | ✓ | ✓ | - |
| tessellation | `tess_equal` | Equal spacing of hardware tessellation points | ✓ | ✓ | - |
| tessellation | `tess_even` | Fractional even tessellation spacing | ✓ | ✓ | - |
| tessellation | `tess_odd` | Fractional odd tessellation spacing | ✓ | ✓ | - |
| tessellation | `tess_quads_equal` | quads with equal spacing | ✓ | ✓ | - |
| tessellation | `tess_quads_fractional_even` | quads with fractional even spacing | ✓ | ✓ | - |
| tessellation | `tess_quads_fractional_odd` | quads with fractional odd spacing | ✓ | ✓ | - |
| tessellation | `tess_triangles_equal` | triangles with equal spacing | ✓ | ✓ | - |
| tessellation | `tess_triangles_fractional_even` | triangles with fractional even spacing | ✓ | ✓ | - |
| tessellation | `tess_triangles_fractional_odd` | triangles with fractional odd spacing | ✓ | ✓ | - |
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
| texture | `texture_alpha` | Filter texels with different RGB at zero alpha | ✓ | ✓ | ✓ |
| texture | `texture_edge_clamp` | Sampling across the image boundaries | ✓ | ✓ | - |
| texture | `texture_half` | Bilinear filtering on FP16 texels | ✓ | ✓ | ✓ |
| texture | `texture_linear` | Bilinear filtering on RGBA8 texels | ✓ | ✓ | ✓ |
| texture | `texture_manual` | Four unfiltered neighboring red samples | ✓ | ✓ | ✓ |
| texture | `texture_nearest` | Nearest texel lookup | ✓ | ✓ | ✓ |
| texture | `texture_npot` | Sampling a 37x37 texture at fractional positions | ✓ | ✓ | ✓ |
| texture | `texture_r8_linear` | Bilinear filtering of an 8-bit mask | ✓ | ✓ | ✓ |
| texture | `texture_r8` | Nearest sampling of an 8-bit mask | ✓ | ✓ | ✓ |
| texture | `texture_srgb` | Filter alternating black and white sRGB texels | ✓ | ✓ | - |
| texture | `texture_ties` | Bilinear weight rounding ties | ✓ | ✓ | ✓ |
| texture | `texture_uv_affine` | Sampling under rotation and nonuniform scaling | ✓ | ✓ | - |
| texture | `texture_uv_edges` | Coordinates around a rounding boundary | ✓ | ✓ | ✓ |
| texture | `texture_uv_y` | Vertical subtexel rounding near half steps | ✓ | ✓ | ✓ |
| texture | `texture_weights` | Bilinear weights from four independent channel impulses | ✓ | ✓ | ✓ |
| texture | `uvout` | Texture coordinates before sampling | ✓ | ✓ | - |
| texture | `wrap_border` | Border color outside the texture | ✓ | ✓ | ✓ |
| texture | `wrap_large_negative` | Negative texture addresses at powers of two | ✓ | ✓ | - |
| texture | `wrap_large_positive` | Positive texture addresses at powers of two | ✓ | ✓ | - |
| texture | `wrap_mirror` | Mirrored texture edges | ✓ | ✓ | ✓ |
| texture | `wrap_repeat` | Repeating texture edges | ✓ | ✓ | ✓ |
| vertex_fetch | `fetch_fp16` | R16G16B16A16_SFLOAT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_fp32` | R32G32B32A32_SFLOAT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_r11g11b10` | B10G11R11_UFLOAT_PACK32 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_rgb10a2_snorm` | A2B10G10R10_SNORM_PACK32 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_rgb10a2_uint` | A2B10G10R10_UINT_PACK32 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_rgb10a2` | A2B10G10R10_UNORM_PACK32 vertex values | ✓ | - | - |
| vertex_fetch | `fetch_sint16` | R16G16B16A16_SINT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_sint32` | R32G32B32A32_SINT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_sint8` | R8G8B8A8_SINT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_snorm16` | R16G16B16A16_SNORM vertex values | ✓ | - | - |
| vertex_fetch | `fetch_snorm8` | R8G8B8A8_SNORM vertex values | ✓ | - | - |
| vertex_fetch | `fetch_uint16` | R16G16B16A16_UINT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_uint32` | R32G32B32A32_UINT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_uint8` | R8G8B8A8_UINT vertex values | ✓ | - | - |
| vertex_fetch | `fetch_unorm16` | R16G16B16A16_UNORM vertex values | ✓ | - | - |
| vertex_fetch | `fetch_unorm8` | R8G8B8A8_UNORM vertex values | ✓ | - | - |
| volume | `volume_linear` | Eight slices with linear 3D filtering | ✓ | ✓ | - |
| volume | `volume_nearest` | Eight slices with nearest 3D filtering | ✓ | ✓ | - |
| volume | `volume_z_boundary` | Fractional slice weights with fixed XY coordinates | ✓ | ✓ | - |
