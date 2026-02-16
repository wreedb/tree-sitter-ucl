extern fn tree_sitter_ucl() callconv(.c) *const anyopaque;

pub fn language() *const anyopaque {
    return tree_sitter_ucl();
}
