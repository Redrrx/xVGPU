// Record which pixels a triangle touches or fully covers.
CASE(conservative, conservative_over, edge_angles, solid, solid,
     "Overestimated coverage at fractional edges.", .mask_alpha=1, .draw.conservative=1, .columns="R G B coverage", .vk_only=1),
CASE(conservative, conservative_slivers, setup_sliver, solid, solid,
     "Overestimated coverage of zero-area and thin triangles.", .mask_alpha=1, .draw.conservative=1, .columns="R G B coverage", .vk_only=1),
CASE(conservative, conservative_under, edge_angles, solid, solid,
     "Underestimated coverage at fractional edges.", .mask_alpha=1, .draw.conservative=2, .columns="R G B coverage", .vk_only=1),
