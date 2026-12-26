// Store the same depth range in 16, 24 and 32 bits.
CASE(depth_precision, depth_store_d16, fullscreen, solid, write_depth,
     "D16 storage of neighboring float depth values.", DEPTH(ALWAYS), .draw.read=READ_D16, .paged=1, .columns="depth", .vk_only=1),
CASE(depth_precision, depth_store_d24, fullscreen, solid, write_depth,
     "D24 storage of neighboring float depth values.", DEPTH(ALWAYS), .draw.read=READ_D24, .paged=1, .columns="depth", .vk_only=1),
CASE(depth_precision, depth_store_d32, fullscreen, solid, write_depth,
     "D32 storage of neighboring float depth values.", DEPTH(ALWAYS), .draw.read=READ_D32, .paged=1, .draw.ds_d32=1, .columns="depth", .vk_only=1),
