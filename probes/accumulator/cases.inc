// Measure rounding in repeated sums.
CASE(accumulator, acc_alternating, fullscreen, solid, acc_alternating,
     "Alternating product signs under cancellation.", FLOAT, .paged=1, .columns="increment factor steps sum", .opencl=1),
CASE(accumulator, acc_fused, fullscreen, solid, acc_fused,
     "Repeated fused products near a rounding boundary.", FLOAT, .paged=1, .columns="increment factor steps sum", .opencl=1),
CASE(accumulator, acc_separate, fullscreen, solid, acc_separate,
     "Repeated separately rounded products.", FLOAT, .paged=1, .columns="increment factor steps sum", .opencl=1),
CASE(accumulator, acc_steps, fullscreen, solid, acc_steps,
     "Roundoff after repeated small increments.", FLOAT, .paged=1, .columns="increment factor steps sum", .opencl=1),
