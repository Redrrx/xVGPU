// Divide one by floats of different sizes.
CASE(reciprocal, recip_mantissa, fullscreen, solid, recip_mantissa,
     "Adjacent divisors across a full mantissa octave.", FLOAT, .paged=1, .columns="x reciprocal reciprocal_negative fma_residual", .opencl=1),
CASE(reciprocal, recip_powers, fullscreen, solid, recip_powers,
     "Reciprocals on both sides of powers of two.", FLOAT, .paged=1, .columns="x reciprocal reciprocal_negative fma_residual", .opencl=1),
CASE(reciprocal, recip_tiny, fullscreen, solid, recip_tiny,
     "Reciprocals of subnormal and small normal inputs.", FLOAT, .paged=1, .columns="x reciprocal reciprocal_negative fma_residual", .opencl=1),
