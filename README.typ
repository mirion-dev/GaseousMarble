#set quote(block: true)
#show link: set text(fill: blue)

#title[GaseousMarble]

Professional, high-performance text rendering for #link("https://gm82.cherry-treehouse.com/#News")[GameMaker 8.2], with 80+ functions covering layout control, arbitrary transformations, and multi-directional gradients.

The example project is located at `projects/example.gm82`. You may need to place a #link("https://github.com/adobe-fonts/source-han-serif/releases")[suitable font] named `default.ttf` alongside the built game to display CJK characters correctly.

- `Space`: Next page
- `Shift` + `Space`: Previous page
- Number: Nth page
- `B`: Bold font
- `I`: Italic font

#quote[
    [!warning]

    Minimum system requirement: Windows 10, Version 1709.
]

== Roadmap

- Support text effects.

== Development

+ `git clone --recurse-submodules https://github.com/mirion-dev/GaseousMarble.git`.
+ Install #link("https://archive.org/details/dx81b_sdk")[DirectX 8.1b SDK] to `third_party/dx8.1b`.
+ Install #link("https://archive.org/details/dxsdk_jun10")[DirectX 9.0c SDK] to `third_party/dx9.0c`.

== Credits

- #link("https://github.com/snakedeveloper/gmapi")[GMAPI] (references their reverse engineering results only)
- #link("https://github.com/boostorg/smart_ptr")[Boost.SmartPtr]
- #link("https://gitlab.com/libeigen/eigen")[Eigen]
- #link("https://github.com/stephenberry/glaze")[Glaze]
- #link("https://github.com/gabime/spdlog")[spdlog]
- #link("https://github.com/TeamHypersomnia/rectpack2D")[rectpack2D]
- #link("https://github.com/microsoft/wil")[WIL]

#title[Reference]

#show heading.where(level: 1): el => {
    if sys.inputs.at("x-target", default: "pdf") == "md" {
        html.h2(el.body)
    } else {
        el
    }
}

= `gm2.toml`

```toml
texture_filtering = "linear"                # "point" | "linear": Texture filtering mode
layout_cache_size = 1024                    # Integer: Maximum number of cached layouts
faux_italic_angle = [0.2094395, 0.2094395]  # Float[2]: Faux italic angles in *radians*

[atlas]
texture_size = [1024, 1024]  # Integer[2]: Texture size of glyph atlases
max_texture_num = 16         # Integer: Maximum number of textures for each glyph atlas
```

= `gm2_new_font(key, name, size, properties = 0, locale = "")`

Add a font from system fonts or font files.

/ Parameters:
    - `key` should be non-empty.
    - `name` can be either a system font name or a font file path, with the latter preferred.
    - If `locale` is empty, the user's default locale applies.
/ Note: Adding to an existing key *still requires* setting the font.

#table(
    columns: 2,
    table.header[*Constant*][*Value*],
    `gm2_font_weight_thin`, `100`,
    `gm2_font_weight_extra_light`, `200`,
    `gm2_font_weight_light`, `300`,
    `gm2_font_weight_semi_light`, `350`,
    `gm2_font_weight_normal`, `400`,
    `gm2_font_weight_medium`, `500`,
    `gm2_font_weight_semi_bold`, `600`,
    `gm2_font_weight_bold`, `700`,
    `gm2_font_weight_extra_bold`, `800`,
    `gm2_font_weight_black`, `900`,
    `gm2_font_weight_extra_black`, `950`,
)

#table(
    table.header[*Constant*],
    `gm2_font_style_normal`,
    `gm2_font_style_italic`,
    `gm2_font_style_oblique`,
)

#table(
    table.header[*Constant*],
    `gm2_font_stretch_ultra_condensed`,
    `gm2_font_stretch_extra_condensed`,
    `gm2_font_stretch_condensed`,
    `gm2_font_stretch_semi_condensed`,
    `gm2_font_stretch_normal`,
    `gm2_font_stretch_semi_expanded`,
    `gm2_font_stretch_expanded`,
    `gm2_font_stretch_extra_expanded`,
    `gm2_font_stretch_ultra_expanded`,
)

= `gm2_delete_font(key)`

Remove a font.

= #[
    `gm2_draw_text(x, y, text)`\
    `gm2_draw_text(x, y, text, color)`\
    `gm2_get_aabb_x(text)`\
    `gm2_get_aabb_y(text)`\
    `gm2_get_aabb_width(text)`\
    `gm2_get_aabb_height(text)`
]

Draw UTF-8 text in a given color or get its layout AABB.

/ Note: For gradients, see `gm2_set_color()`.

= #[
    `gm2_save_options(key)`\
    `gm2_load_options(key)`
]

Save or load the current draw options.

= #[
    `gm2_make_rgb(rgb, alpha = 1)`\
    `gm2_make_rgb(red, green, blue, alpha = 1)`\
    `gm2_make_hsv(hue, saturation, value, alpha = 1)`
]

Create a color.

/ Parameters:
    - The range of `red`, `green` and `blue` is *0 to 255*.
    - The range of `hue` is *0 to 360*.
    - The range of `saturation`, `value` and `alpha` is *0 to 1*.

= #[
    `gm2_set_font(key)`\
    `gm2_get_font()`\
    `gm2_get_font_name()`\
    `gm2_get_font_weight()`\
    `gm2_get_font_style()`\
    `gm2_get_font_stretch()`\
    `gm2_get_font_size()`\
    `gm2_get_font_locale()`
]

Set or get the current font.

= #[
    `gm2_set_direction(direction)`\
    `gm2_set_text_direction(text_direction)`\
    `gm2_set_par_direction(par_direction)`\
    `gm2_get_text_direction()`\
    `gm2_get_par_direction()`
]

Set or get the text direction and the paragraph direction.

#table(
    table.header[*Constant*],
    `gm2_text_direction_ltr`,
    `gm2_text_direction_rtl`,
    `gm2_text_direction_ttb`,
    `gm2_text_direction_btt`,
)

#table(
    table.header[*Constant*],
    `gm2_par_direction_ttb`,
    `gm2_par_direction_btt`,
    `gm2_par_direction_ltr`,
    `gm2_par_direction_rtl`,
)

= #[
    `gm2_set_alignment(alignment)`\
    `gm2_set_text_alignment(text_alignment)`\
    `gm2_set_par_alignment(par_alignment)`\
    `gm2_get_text_alignment()`\
    `gm2_get_par_alignment()`
]

Set or get the text alignment and the paragraph alignment.

/ Note: The point model aligns by the drawing point, while the box model aligns by the box. For the text model, see `gm2_set_max_size()`.

#table(
    table.header[*Constant*],
    `gm2_text_alignment_leading`,
    `gm2_text_alignment_center`,
    `gm2_text_alignment_trailing`,
    `gm2_text_alignment_justified`,
)

#table(
    table.header[*Constant*],
    `gm2_par_alignment_near`,
    `gm2_par_alignment_center`,
    `gm2_par_alignment_far`,
)

= #[
    `gm2_set_max_size(max_width, max_height)`\
    `gm2_set_max_width(max_width)`\
    `gm2_set_max_height(max_height)`\
    `gm2_get_max_width()`\
    `gm2_get_max_height()`
]

Set or get the maximum size of the text.

/ Note: If `max_width` or `max_height` is 0, the text model is a point model; otherwise, it is a box model.

#table(
    columns: 2,
    table.header[*Constant*][*Value*],
    `gm2_infinity`, `1e5`,
)

= #[
    `gm2_set_word_wrapping(word_wrapping)`\
    `gm2_get_word_wrapping()`
]

Set or get the word wrapping of the text.

#table(
    table.header[*Constant*],
    `gm2_word_wrapping_none`,
    `gm2_word_wrapping_char`,
    `gm2_word_wrapping_word`,
    `gm2_word_wrapping_whole_word`,
)

= #[
    `gm2_set_trimming(trimming)`\
    `gm2_get_trimming()`
]

Set or get the text trimming.

#table(
    table.header[*Constant*],
    `gm2_trimming_none`,
    `gm2_trimming_char`,
    `gm2_trimming_word`,
)

= #[
    `gm2_set_line_spacing(line_height, baseline)`\
    `gm2_set_uniform_line_spacing(line_height, baseline)`\
    `gm2_set_line_height(line_height)`\
    `gm2_set_baseline(baseline)`\
    `gm2_get_line_spacing_type()`\
    `gm2_get_line_height()`\
    `gm2_get_baseline()`
]

Set or get the line spacing of the text.

#table(
    table.header[*Constant*],
    `gm2_line_spacing_type_proportional`,
    `gm2_line_spacing_type_uniform`,
)

= #[
    `gm2_set_tab_spacing(tab_spacing)`\
    `gm2_get_tab_spacing()`
]

Set or get the tab spacing of the text.

/ Parameters: If `tab_spacing` is 0, `font_size * 4` applies.

= #[
    `gm2_set_letter_spacing(letter_spacing)`\
    `gm2_get_letter_spacing()`
]

Set or get the letter spacing of the text.

= #[
    `gm2_set_origin(x, y)`\
    `gm2_get_origin_x()`\
    `gm2_get_origin_y()`
]

Set or get the text origin.

/ Parameters: `origin` should be *normalized*.
/ Note: No effect on the point model whose origin is the drawing point. For the text model, see `gm2_set_max_size()`.

= #[
    `gm2_set_transform()`\
    `gm2_set_transform(a00, a01, a10, a11)`\
    `gm2_set_transform(a00, a01, a10, a11, dx, dy)`\
    `gm2_add_transform(a00, a01, a10, a11)`\
    `gm2_add_transform(a00, a01, a10, a11, dx, dy)`\
    `gm2_add_translation(x, y)`\
    `gm2_add_translation_x(x)`\
    `gm2_add_translation_y(y)`\
    `gm2_add_scale(x, y)`\
    `gm2_add_scale_x(x)`\
    `gm2_add_scale_y(y)`\
    `gm2_add_rotation(theta)`\
    `gm2_add_skew(theta_x, theta_y)`\
    `gm2_add_skew_x(theta_x)`\
    `gm2_add_skew_y(theta_y)`\
    `gm2_get_transform_a00()` \
    `gm2_get_transform_a01()` \
    `gm2_get_transform_a10()` \
    `gm2_get_transform_a11()` \
    `gm2_get_transform_dx()` \
    `gm2_get_transform_dy()`
]

Set or get the text transformation.

/ Parameters: Angles are in *radians*.
/ Note: For the effect, see #link("https://developer.mozilla.org/en-US/docs/Web/CSS/Reference/Properties/transform")[CSS `transform`].

= #[
    `gm2_set_color(color)`\
    `gm2_set_color(top, bottom)`\
    `gm2_set_color(tl, tr, bl, br)`\
    `gm2_get_color_tl()`\
    `gm2_get_color_tr()`\
    `gm2_get_color_bl()`\
    `gm2_get_color_br()`
]

Set or get the text color.

/ Parameters: The alpha channel is *respected*.
/ Note: For color creation, see `gm2_make_rgb()` and `gm2_make_hsv()`.

= #[
    `gm2_set_opacity(opacity)`\
    `gm2_get_opacity()`
]

Set or get the text opacity.
