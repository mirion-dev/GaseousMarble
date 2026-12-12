
var dll_name{ dll_name = "gm2.dll" }
global.fn_gm2_hidden_init              = external_define(dll_name, "gm2_hidden_init", dll_cdecl, ty_real, 0)
global.fn_gm2_hidden_to_real           = external_define(dll_name, "gm2_hidden_to_real", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_hidden_new_font          = external_define(dll_name, "gm2_hidden_new_font", dll_cdecl, ty_real, 5, ty_real, ty_real, ty_real, ty_real, ty_real)
global.fn_gm2_delete_font              = external_define(dll_name, "gm2_delete_font", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_hidden_draw_text         = external_define(dll_name, "gm2_hidden_draw_text", dll_cdecl, ty_real, 3, ty_real, ty_real, ty_string)
global.fn_gm2_hidden_draw_text4        = external_define(dll_name, "gm2_hidden_draw_text4", dll_cdecl, ty_real, 4, ty_real, ty_real, ty_string, ty_real)
global.fn_gm2_save_options             = external_define(dll_name, "gm2_save_options", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_load_options             = external_define(dll_name, "gm2_load_options", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_hidden_make_rgb          = external_define(dll_name, "gm2_hidden_make_rgb", dll_cdecl, ty_real, 4, ty_real, ty_real, ty_real, ty_real)
global.fn_gm2_hidden_make_hsv          = external_define(dll_name, "gm2_hidden_make_hsv", dll_cdecl, ty_real, 4, ty_real, ty_real, ty_real, ty_real)
global.fn_gm2_set_alignment            = external_define(dll_name, "gm2_set_alignment", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_text_alignment       = external_define(dll_name, "gm2_set_text_alignment", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_par_alignment        = external_define(dll_name, "gm2_set_par_alignment", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_word_wrapping        = external_define(dll_name, "gm2_set_word_wrapping", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_direction            = external_define(dll_name, "gm2_set_direction", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_text_direction       = external_define(dll_name, "gm2_set_text_direction", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_par_direction        = external_define(dll_name, "gm2_set_par_direction", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_tab_spacing          = external_define(dll_name, "gm2_set_tab_spacing", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_trimming             = external_define(dll_name, "gm2_set_trimming", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_max_size             = external_define(dll_name, "gm2_set_max_size", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_set_max_width            = external_define(dll_name, "gm2_set_max_width", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_max_height           = external_define(dll_name, "gm2_set_max_height", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_font                 = external_define(dll_name, "gm2_set_font", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_set_letter_spacing       = external_define(dll_name, "gm2_set_letter_spacing", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_line_spacing         = external_define(dll_name, "gm2_set_line_spacing", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_set_uniform_line_spacing = external_define(dll_name, "gm2_set_uniform_line_spacing", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_set_line_height          = external_define(dll_name, "gm2_set_line_height", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_baseline             = external_define(dll_name, "gm2_set_baseline", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_set_origin               = external_define(dll_name, "gm2_set_origin", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_hidden_set_transform     = external_define(dll_name, "gm2_hidden_set_transform", dll_cdecl, ty_real, 6, ty_real, ty_real, ty_real, ty_real, ty_real, ty_real)
global.fn_gm2_hidden_add_transform     = external_define(dll_name, "gm2_hidden_add_transform", dll_cdecl, ty_real, 6, ty_real, ty_real, ty_real, ty_real, ty_real, ty_real)
global.fn_gm2_add_translation          = external_define(dll_name, "gm2_add_translation", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_add_translation_x        = external_define(dll_name, "gm2_add_translation_x", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_add_translation_y        = external_define(dll_name, "gm2_add_translation_y", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_add_scale                = external_define(dll_name, "gm2_add_scale", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_add_scale_x              = external_define(dll_name, "gm2_add_scale_x", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_add_scale_y              = external_define(dll_name, "gm2_add_scale_y", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_add_rotation             = external_define(dll_name, "gm2_add_rotation", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_add_skew                 = external_define(dll_name, "gm2_add_skew", dll_cdecl, ty_real, 2, ty_real, ty_real)
global.fn_gm2_add_skew_x               = external_define(dll_name, "gm2_add_skew_x", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_add_skew_y               = external_define(dll_name, "gm2_add_skew_y", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_hidden_set_color         = external_define(dll_name, "gm2_hidden_set_color", dll_cdecl, ty_real, 4, ty_real, ty_real, ty_real, ty_real)
global.fn_gm2_set_opacity              = external_define(dll_name, "gm2_set_opacity", dll_cdecl, ty_real, 1, ty_real)
global.fn_gm2_get_aabb_x               = external_define(dll_name, "gm2_get_aabb_x", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_get_aabb_y               = external_define(dll_name, "gm2_get_aabb_y", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_get_aabb_width           = external_define(dll_name, "gm2_get_aabb_width", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_get_aabb_height          = external_define(dll_name, "gm2_get_aabb_height", dll_cdecl, ty_real, 1, ty_string)
global.fn_gm2_get_text_alignment       = external_define(dll_name, "gm2_get_text_alignment", dll_cdecl, ty_real, 0)
global.fn_gm2_get_par_alignment        = external_define(dll_name, "gm2_get_par_alignment", dll_cdecl, ty_real, 0)
global.fn_gm2_get_word_wrapping        = external_define(dll_name, "gm2_get_word_wrapping", dll_cdecl, ty_real, 0)
global.fn_gm2_get_text_direction       = external_define(dll_name, "gm2_get_text_direction", dll_cdecl, ty_real, 0)
global.fn_gm2_get_par_direction        = external_define(dll_name, "gm2_get_par_direction", dll_cdecl, ty_real, 0)
global.fn_gm2_get_tab_spacing          = external_define(dll_name, "gm2_get_tab_spacing", dll_cdecl, ty_real, 0)
global.fn_gm2_get_trimming             = external_define(dll_name, "gm2_get_trimming", dll_cdecl, ty_real, 0)
global.fn_gm2_get_max_width            = external_define(dll_name, "gm2_get_max_width", dll_cdecl, ty_real, 0)
global.fn_gm2_get_max_height           = external_define(dll_name, "gm2_get_max_height", dll_cdecl, ty_real, 0)
global.fn_gm2_get_font                 = external_define(dll_name, "gm2_get_font", dll_cdecl, ty_string, 0)
global.fn_gm2_get_font_name            = external_define(dll_name, "gm2_get_font_name", dll_cdecl, ty_string, 0)
global.fn_gm2_get_font_size            = external_define(dll_name, "gm2_get_font_size", dll_cdecl, ty_real, 0)
global.fn_gm2_get_font_weight          = external_define(dll_name, "gm2_get_font_weight", dll_cdecl, ty_real, 0)
global.fn_gm2_get_font_style           = external_define(dll_name, "gm2_get_font_style", dll_cdecl, ty_real, 0)
global.fn_gm2_get_font_stretch         = external_define(dll_name, "gm2_get_font_stretch", dll_cdecl, ty_real, 0)
global.fn_gm2_get_font_locale          = external_define(dll_name, "gm2_get_font_locale", dll_cdecl, ty_string, 0)
global.fn_gm2_get_letter_spacing       = external_define(dll_name, "gm2_get_letter_spacing", dll_cdecl, ty_real, 0)
global.fn_gm2_get_line_spacing_type    = external_define(dll_name, "gm2_get_line_spacing_type", dll_cdecl, ty_real, 0)
global.fn_gm2_get_line_height          = external_define(dll_name, "gm2_get_line_height", dll_cdecl, ty_real, 0)
global.fn_gm2_get_baseline             = external_define(dll_name, "gm2_get_baseline", dll_cdecl, ty_real, 0)
global.fn_gm2_get_origin_x             = external_define(dll_name, "gm2_get_origin_x", dll_cdecl, ty_real, 0)
global.fn_gm2_get_origin_y             = external_define(dll_name, "gm2_get_origin_y", dll_cdecl, ty_real, 0)
global.fn_gm2_get_transform_a00        = external_define(dll_name, "gm2_get_transform_a00", dll_cdecl, ty_real, 0)
global.fn_gm2_get_transform_a01        = external_define(dll_name, "gm2_get_transform_a01", dll_cdecl, ty_real, 0)
global.fn_gm2_get_transform_a10        = external_define(dll_name, "gm2_get_transform_a10", dll_cdecl, ty_real, 0)
global.fn_gm2_get_transform_a11        = external_define(dll_name, "gm2_get_transform_a11", dll_cdecl, ty_real, 0)
global.fn_gm2_get_transform_dx         = external_define(dll_name, "gm2_get_transform_dx", dll_cdecl, ty_real, 0)
global.fn_gm2_get_transform_dy         = external_define(dll_name, "gm2_get_transform_dy", dll_cdecl, ty_real, 0)
global.fn_gm2_get_color_tl             = external_define(dll_name, "gm2_get_color_tl", dll_cdecl, ty_real, 0)
global.fn_gm2_get_color_tr             = external_define(dll_name, "gm2_get_color_tr", dll_cdecl, ty_real, 0)
global.fn_gm2_get_color_bl             = external_define(dll_name, "gm2_get_color_bl", dll_cdecl, ty_real, 0)
global.fn_gm2_get_color_br             = external_define(dll_name, "gm2_get_color_br", dll_cdecl, ty_real, 0)
global.fn_gm2_get_opacity              = external_define(dll_name, "gm2_get_opacity", dll_cdecl, ty_real, 0)

globalvar gm2_font_weight_thin       { gm2_font_weight_thin        = 100 }
globalvar gm2_font_weight_extra_light{ gm2_font_weight_extra_light = 200 }
globalvar gm2_font_weight_light      { gm2_font_weight_light       = 300 }
globalvar gm2_font_weight_semi_light { gm2_font_weight_semi_light  = 350 }
globalvar gm2_font_weight_normal     { gm2_font_weight_normal      = 400 }
globalvar gm2_font_weight_medium     { gm2_font_weight_medium      = 500 }
globalvar gm2_font_weight_semi_bold  { gm2_font_weight_semi_bold   = 600 }
globalvar gm2_font_weight_bold       { gm2_font_weight_bold        = 700 }
globalvar gm2_font_weight_extra_bold { gm2_font_weight_extra_bold  = 800 }
globalvar gm2_font_weight_black      { gm2_font_weight_black       = 900 }
globalvar gm2_font_weight_extra_black{ gm2_font_weight_extra_black = 950 }

globalvar gm2_font_style_normal { gm2_font_style_normal  = 0 << 12 }
globalvar gm2_font_style_italic { gm2_font_style_italic  = 2 << 12 }
globalvar gm2_font_style_oblique{ gm2_font_style_oblique = 1 << 12 }

globalvar gm2_font_stretch_ultra_condensed{ gm2_font_stretch_ultra_condensed = 1 << 16 }
globalvar gm2_font_stretch_extra_condensed{ gm2_font_stretch_extra_condensed = 2 << 16 }
globalvar gm2_font_stretch_condensed      { gm2_font_stretch_condensed       = 3 << 16 }
globalvar gm2_font_stretch_semi_condensed { gm2_font_stretch_semi_condensed  = 4 << 16 }
globalvar gm2_font_stretch_normal         { gm2_font_stretch_normal          = 5 << 16 }
globalvar gm2_font_stretch_semi_expanded  { gm2_font_stretch_semi_expanded   = 6 << 16 }
globalvar gm2_font_stretch_expanded       { gm2_font_stretch_expanded        = 7 << 16 }
globalvar gm2_font_stretch_extra_expanded { gm2_font_stretch_extra_expanded  = 8 << 16 }
globalvar gm2_font_stretch_ultra_expanded { gm2_font_stretch_ultra_expanded  = 9 << 16 }

globalvar gm2_text_direction_ltr{ gm2_text_direction_ltr = 0 }
globalvar gm2_text_direction_rtl{ gm2_text_direction_rtl = 1 }
globalvar gm2_text_direction_ttb{ gm2_text_direction_ttb = 2 }
globalvar gm2_text_direction_btt{ gm2_text_direction_btt = 3 }

globalvar gm2_par_direction_ttb{ gm2_par_direction_ttb = 0 << 4 }
globalvar gm2_par_direction_btt{ gm2_par_direction_btt = 1 << 4 }
globalvar gm2_par_direction_ltr{ gm2_par_direction_ltr = 2 << 4 }
globalvar gm2_par_direction_rtl{ gm2_par_direction_rtl = 3 << 4 }

globalvar gm2_text_alignment_leading  { gm2_text_alignment_leading   = 0 }
globalvar gm2_text_alignment_center   { gm2_text_alignment_center    = 2 }
globalvar gm2_text_alignment_trailing { gm2_text_alignment_trailing  = 1 }
globalvar gm2_text_alignment_justified{ gm2_text_alignment_justified = 3 }

globalvar gm2_par_alignment_near  { gm2_par_alignment_near   = 0 << 4 }
globalvar gm2_par_alignment_center{ gm2_par_alignment_center = 2 << 4 }
globalvar gm2_par_alignment_far   { gm2_par_alignment_far    = 1 << 4 }

globalvar gm2_infinity{ gm2_infinity = 100000 }

globalvar gm2_word_wrapping_none      { gm2_word_wrapping_none       = 1 }
globalvar gm2_word_wrapping_char      { gm2_word_wrapping_char       = 4 }
globalvar gm2_word_wrapping_word      { gm2_word_wrapping_word       = 2 }
globalvar gm2_word_wrapping_whole_word{ gm2_word_wrapping_whole_word = 3 }

globalvar gm2_trimming_none{ gm2_trimming_none = 0 }
globalvar gm2_trimming_char{ gm2_trimming_char = 1 }
globalvar gm2_trimming_word{ gm2_trimming_word = 2 }

globalvar gm2_line_spacing_type_proportional{ gm2_line_spacing_type_proportional = 2 }
globalvar gm2_line_spacing_type_uniform     { gm2_line_spacing_type_uniform      = 1 }

external_call(global.fn_gm2_hidden_init)
