// Sample cube faces and their shared edges.
CASE(cubemap, cube_linear, texture_quad, tex, cube_linear,
     "Cube face selection using linear filtering.", TEX(LINEAR), FLOAT, .fixed_size=16, .draw.image=IMAGE_CUBE),
CASE(cubemap, cube_nearest, texture_quad, tex, cube_nearest,
     "Cube face selection using nearest filtering.", TEX(NEAREST), FLOAT, .fixed_size=16, .draw.image=IMAGE_CUBE),
CASE(cubemap, cube_seams, texture_quad, tex, cube_seams,
     "Cube edges and corners at nearly equal direction magnitudes.", TEX(LINEAR), FLOAT, .fixed_size=16, .draw.image=IMAGE_CUBE),
