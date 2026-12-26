// Measure how the GPU samples a 3D texture.
CASE(volume, volume_linear, texture_quad, tex, volume_linear,
     "Eight slices with linear 3D filtering.", TEX(LINEAR), FLOAT, .fixed_size=8, .draw.image=IMAGE_VOLUME),
CASE(volume, volume_nearest, texture_quad, tex, volume_nearest,
     "Eight slices with nearest 3D filtering.", TEX(NEAREST), FLOAT, .fixed_size=8, .draw.image=IMAGE_VOLUME),
CASE(volume, volume_z_boundary, texture_quad, tex, volume_z_boundary,
     "Fractional slice weights with fixed XY coordinates.", TEX(LINEAR), FLOAT, .fixed_size=8, .draw.image=IMAGE_VOLUME, .columns="red green blue z"),
