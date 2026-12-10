#ifdef GASEOUSMARBLE_EXPORTS
#define API extern "C" __declspec(dllexport)
#else
#define API extern "C" __declspec(dllimport)
#endif

#include "log.h"

#include <boost/smart_ptr/make_shared.hpp>
#include <boost/smart_ptr/weak_ptr.hpp>
#include <d3d8.h>
#include <dwrite_3.h>
#include <eigen3/Eigen/Geometry>
#include <spdlog/spdlog.h>
#include <wil/resource.h>

import std;
import gm;

using namespace gm;

auto no_bad_alloc{ std::set_new_handler([] noexcept { std::abort(); }) };

String string_value;
std::unordered_map<std::string, DrawOption> option_map;
std::unordered_map<std::string, boost::shared_ptr<Font>> font_map;
std::unordered_map<boost::weak_ptr<Font>, std::string_view> key_map;
LayoutCache layout_cache{ env::config().layout_cache_size };
Draw draw{ layout_cache };

template <std::floating_point R>
R saturating_cast(Real value) noexcept {
    return gm::saturating_cast<R>(value, -LayoutOption::INFINITY_, LayoutOption::INFINITY_);
}

API Real gm2_hidden_init() noexcept {
    hook::d3d_reset([](D3DPRESENT_PARAMETERS*) noexcept { draw.dx_reset(); });
    return S_OK;
}

API Real gm2_hidden_to_real(StringRef string) noexcept {
    return reinterpret_cast<usize>(string);
}

StringRef from_real(Real real) noexcept {
    return reinterpret_cast<const char*>(static_cast<usize>(real));
}

API Real gm2_hidden_new_font(Real raw_key, Real raw_name, Real raw_size, Real raw_properties, Real raw_locale) noexcept
    try {
    std::string key{ from_real(raw_key) };
    if (key.empty()) {
        throw std::invalid_argument{ "Font key must not be empty" };
    }

    std::wstring name{ to_wstring(from_real(raw_name)) };
    FontDesc::Properties properties{ from_value, saturating_cast<u32>(raw_properties, 0) };
    if (properties[0] == 0) {
        properties[0] = DWRITE_FONT_WEIGHT_NORMAL;
    }
    if (properties[2] == 0) {
        properties[2] = DWRITE_FONT_STRETCH_NORMAL;
    }

    f32 size{ saturating_cast<f32>(raw_size) };
    std::wstring locale{ to_wstring(from_real(raw_locale)) };
    if (locale.empty()) {
        locale = env::system().user_locale;
    }

    FontDesc desc{ std::filesystem::is_regular_file(name) ? FontDesc::from(name, size, properties, locale)
                                                          : FontDesc::from_system(name, size, properties, locale) };
    if (!desc.is_valid()) {
        throw std::invalid_argument{ "Invalid font description" };
    }

    GlyphAtlas atlas;
    if (env::config().texture_filtering == D3DTEXF_POINT) {
        atlas = { { env::config().atlas } };
    } else {
        atlas = { { env::config().atlas, 2, 1, .5f } };
    }

    auto font{ boost::make_shared<Font>(std::move(desc), std::move(atlas)) };
    auto [iter, inserted]{ font_map.try_emplace(std::move(key), font) };
    key_map.try_emplace(font, iter->first);
    if (!inserted) {
        key_map.erase(iter->second);
        iter->second = std::move(font);
    }

    return S_OK;
}
GM_CATCH_RETURN()

API Real gm2_delete_font(StringRef raw_key) noexcept {
    auto iter{ font_map.find(raw_key) };
    if (iter == font_map.end()) {
        return S_FALSE;
    }

    key_map.erase(iter->second);
    font_map.erase(iter);
    return S_OK;
}

API Real gm2_hidden_draw_text(Real raw_x, Real raw_y, StringRef raw_text) noexcept try {
    draw.text({ saturating_cast<f32>(raw_x), saturating_cast<f32>(raw_y) }, to_wstring(raw_text));
    return S_OK;
}
GM_CATCH_RETURN()

API Real gm2_hidden_draw_text4(Real raw_x, Real raw_y, StringRef raw_text, Real raw_color) noexcept {
    auto old_color{ draw.option().color };
    auto _{ wil::scope_exit([&] noexcept { draw.option().color = old_color; }) };

    draw.option().color.fill(swap_red_blue(saturating_cast<u32>(raw_color)));
    return gm2_hidden_draw_text(raw_x, raw_y, raw_text);
}

API Real gm2_save_options(StringRef raw_key) noexcept {
    option_map.insert_or_assign(raw_key, draw.option());
    return S_OK;
}

API Real gm2_load_options(StringRef raw_key) noexcept try {
    auto iter{ option_map.find(raw_key) };
    if (iter == option_map.end()) {
        throw std::runtime_error{ "Options not found" };
    }

    draw.option() = iter->second;
    return S_OK;
}
GM_CATCH_RETURN()

API Real gm2_hidden_make_rgb(Real raw_red, Real raw_green, Real raw_blue, Real raw_alpha) noexcept {
    return swap_red_blue(make_rgb(
        saturating_cast<u8>(raw_red),
        saturating_cast<u8>(raw_green),
        saturating_cast<u8>(raw_blue),
        std::clamp(saturating_cast<f32>(raw_alpha), 0.f, 1.f)
    ));
}

API Real gm2_hidden_make_hsv(Real raw_hue, Real raw_saturation, Real raw_value, Real raw_alpha) noexcept {
    return swap_red_blue(make_hsv(
        saturating_cast<f32>(raw_hue),
        std::clamp(saturating_cast<f32>(raw_saturation), 0.f, 1.f),
        std::clamp(saturating_cast<f32>(raw_value), 0.f, 1.f),
        std::clamp(saturating_cast<f32>(raw_alpha), 0.f, 1.f)
    ));
}

API Real gm2_set_text_direction(Real raw_text_direction) noexcept {
    LayoutOption::Direction direction{ from_value, saturating_cast<u32>(raw_text_direction, 0) };
    if (direction[0] == DWRITE_READING_DIRECTION_TOP_TO_BOTTOM) {
        direction[0] = DWRITE_READING_DIRECTION_LEFT_TO_RIGHT;
    } else if (direction[0] == DWRITE_READING_DIRECTION_BOTTOM_TO_TOP) {
        direction[0] = DWRITE_READING_DIRECTION_RIGHT_TO_LEFT;
    }

    draw.option().direction[0] = direction[0];
    return S_OK;
}

API Real gm2_set_par_direction(Real raw_par_direction) noexcept {
    LayoutOption::Direction direction{ from_value, saturating_cast<u32>(raw_par_direction, 0) };
    if (direction[1] == DWRITE_FLOW_DIRECTION_LEFT_TO_RIGHT) {
        direction[1] = DWRITE_FLOW_DIRECTION_TOP_TO_BOTTOM;
    } else if (direction[1] == DWRITE_FLOW_DIRECTION_RIGHT_TO_LEFT) {
        direction[1] = DWRITE_FLOW_DIRECTION_BOTTOM_TO_TOP;
    }

    draw.option().direction[1] = direction[1];
    return S_OK;
}

API Real gm2_set_direction(Real raw_direction) noexcept {
    gm2_set_text_direction(raw_direction);
    gm2_set_par_direction(raw_direction);
    return S_OK;
}

API Real gm2_set_text_alignment(Real raw_text_alignment) noexcept {
    draw.option().alignment[0] = LayoutOption::Alignment{ from_value, saturating_cast<u32>(raw_text_alignment, 0) }[0];
    return S_OK;
}

API Real gm2_set_par_alignment(Real raw_par_alignment) noexcept {
    draw.option().alignment[1] = LayoutOption::Alignment{ from_value, saturating_cast<u32>(raw_par_alignment, 0) }[1];
    return S_OK;
}

API Real gm2_set_alignment(Real raw_alignment) noexcept {
    gm2_set_text_alignment(raw_alignment);
    gm2_set_par_alignment(raw_alignment);
    return S_OK;
}

API Real gm2_set_word_wrapping(Real raw_word_wrapping) noexcept {
    int word_wrapping{ saturating_cast<u8>(raw_word_wrapping, DWRITE_WORD_WRAPPING_WHOLE_WORD) };
    if (word_wrapping == DWRITE_WORD_WRAPPING_WRAP) {
        word_wrapping = DWRITE_WORD_WRAPPING_WHOLE_WORD;
    }

    draw.option().word_wrapping = static_cast<DWRITE_WORD_WRAPPING>(word_wrapping);
    return S_OK;
}

API Real gm2_set_trimming(Real raw_trimming) noexcept {
    draw.option().trimming = static_cast<DWRITE_TRIMMING_GRANULARITY>(saturating_cast<u8>(raw_trimming, 0));
    return S_OK;
}

API Real gm2_set_tab_spacing(Real raw_tab_spacing) noexcept {
    draw.option().tab_spacing = std::max(saturating_cast<f32>(raw_tab_spacing), 0.f);
    return S_OK;
}

API Real gm2_set_font(StringRef raw_key) noexcept try {
    auto iter{ font_map.find(raw_key) };
    if (iter == font_map.end()) {
        throw std::invalid_argument{ "Font not found" };
    }

    draw.option().font = iter->second;
    return S_OK;
}
GM_CATCH_RETURN()

API Real gm2_set_max_width(Real raw_max_width) noexcept {
    f32 max_width{ saturating_cast<f32>(raw_max_width) };
    if (max_width < 0) {
        max_width = LayoutOption::INFINITY_;
    }

    draw.option().max_size.x() = max_width;
    return S_OK;
}

API Real gm2_set_max_height(Real raw_max_height) noexcept {
    f32 max_height{ saturating_cast<f32>(raw_max_height) };
    if (max_height < 0) {
        max_height = LayoutOption::INFINITY_;
    }

    draw.option().max_size.y() = max_height;
    return S_OK;
}

API Real gm2_set_max_size(Real raw_max_width, Real raw_max_height) noexcept {
    gm2_set_max_width(raw_max_width);
    gm2_set_max_height(raw_max_height);
    return S_OK;
}

API Real gm2_set_letter_spacing(Real raw_letter_spacing) noexcept {
    draw.option().letter_spacing = saturating_cast<f32>(raw_letter_spacing);
    return S_OK;
}

API Real gm2_set_line_height(Real raw_line_height) noexcept {
    draw.option().line_spacing.line_height = std::max(saturating_cast<f32>(raw_line_height), 0.f);
    return S_OK;
}

API Real gm2_set_baseline(Real raw_baseline) noexcept {
    draw.option().line_spacing.baseline = saturating_cast<f32>(raw_baseline);
    return S_OK;
}

API Real gm2_set_line_spacing(Real raw_line_height, Real raw_baseline) noexcept {
    draw.option().line_spacing.type = DWRITE_LINE_SPACING_METHOD_PROPORTIONAL;
    gm2_set_line_height(raw_line_height);
    gm2_set_baseline(raw_baseline);
    return S_OK;
}

API Real gm2_set_uniform_line_spacing(Real raw_line_height, Real raw_baseline) noexcept {
    draw.option().line_spacing.type = DWRITE_LINE_SPACING_METHOD_UNIFORM;
    gm2_set_line_height(raw_line_height);
    gm2_set_baseline(raw_baseline);
    return S_OK;
}

API Real gm2_set_origin(Real raw_origin_x, Real raw_origin_y) noexcept {
    draw.option().origin = { saturating_cast<f32>(raw_origin_x), saturating_cast<f32>(raw_origin_y) };
    return S_OK;
}

Eigen::Affine2f to_affine(Real raw_a00, Real raw_a01, Real raw_a10, Real raw_a11, Real raw_dx, Real raw_dy) noexcept {
    Eigen::Affine2f result;
    result.linear() = Eigen::Matrix2f{ { saturating_cast<f32>(raw_a00), saturating_cast<f32>(raw_a01) },
                                       { saturating_cast<f32>(raw_a10), saturating_cast<f32>(raw_a11) } };
    result.translation() = Eigen::Vector2f{ saturating_cast<f32>(raw_dx), saturating_cast<f32>(raw_dy) };
    return result;
}

API Real
gm2_hidden_set_transform(Real raw_a00, Real raw_a01, Real raw_a10, Real raw_a11, Real raw_dx, Real raw_dy) noexcept {
    draw.option().transform = to_affine(raw_a00, raw_a01, raw_a10, raw_a11, raw_dx, raw_dy);
    return S_OK;
}

API Real
gm2_hidden_add_transform(Real raw_a00, Real raw_a01, Real raw_a10, Real raw_a11, Real raw_dx, Real raw_dy) noexcept {
    draw.option().transform = to_affine(raw_a00, raw_a01, raw_a10, raw_a11, raw_dx, raw_dy) * draw.option().transform;
    return S_OK;
}

API Real gm2_add_translation(Real raw_x, Real raw_y) noexcept {
    draw.option().transform.pretranslate(Eigen::Vector2f{ saturating_cast<f32>(raw_x), saturating_cast<f32>(raw_y) });
    return S_OK;
}

API Real gm2_add_translation_x(Real raw_x) noexcept {
    return gm2_add_translation(raw_x, 0);
}

API Real gm2_add_translation_y(Real raw_y) noexcept {
    return gm2_add_translation(0, raw_y);
}

API Real gm2_add_scale(Real raw_x, Real raw_y) noexcept {
    draw.option().transform.prescale(Eigen::Vector2f{ saturating_cast<f32>(raw_x), saturating_cast<f32>(raw_y) });
    return S_OK;
}

API Real gm2_add_scale_x(Real raw_x) noexcept {
    return gm2_add_scale(raw_x, 1);
}

API Real gm2_add_scale_y(Real raw_y) noexcept {
    return gm2_add_scale(1, raw_y);
}

API Real gm2_add_rotation(Real raw_theta) noexcept {
    draw.option().transform.prerotate(Eigen::Rotation2Df{ saturating_cast<f32>(raw_theta) });
    return S_OK;
}

API Real gm2_add_skew(Real raw_theta_x, Real raw_theta_y) noexcept {
    draw.option().transform.preshear(
        std::tan(saturating_cast<f32>(raw_theta_y)), std::tan(saturating_cast<f32>(raw_theta_x))
    );
    return S_OK;
}

API Real gm2_add_skew_x(Real raw_theta_x) noexcept {
    return gm2_add_skew(raw_theta_x, 0);
}

API Real gm2_add_skew_y(Real raw_theta_y) noexcept {
    return gm2_add_skew(0, raw_theta_y);
}

API Real gm2_hidden_set_color(Real raw_tl, Real raw_tr, Real raw_bl, Real raw_br) noexcept {
    draw.option().color = { swap_red_blue(saturating_cast<u32>(raw_tl)),
                            swap_red_blue(saturating_cast<u32>(raw_tr)),
                            swap_red_blue(saturating_cast<u32>(raw_bl)),
                            swap_red_blue(saturating_cast<u32>(raw_br)) };
    return S_OK;
}

API Real gm2_set_opacity(Real raw_opacity) noexcept {
    draw.option().opacity = std::clamp(saturating_cast<f32>(raw_opacity), 0.f, 1.f);
    return S_OK;
}

API Real gm2_get_aabb_x(StringRef raw_text) noexcept try { return draw.text_aabb(to_wstring(raw_text)).min().x(); }
GM_CATCH_RETURN()

API Real gm2_get_aabb_y(StringRef raw_text) noexcept try { return draw.text_aabb(to_wstring(raw_text)).min().y(); }
GM_CATCH_RETURN()

API Real gm2_get_aabb_width(StringRef raw_text) noexcept try {
    return draw.text_aabb(to_wstring(raw_text)).sizes().x();
}
GM_CATCH_RETURN()

API Real gm2_get_aabb_height(StringRef raw_text) noexcept try {
    return draw.text_aabb(to_wstring(raw_text)).sizes().y();
}
GM_CATCH_RETURN()

API Real gm2_get_text_alignment() noexcept {
    return draw.option().alignment[0] << draw.option().alignment.offset(0);
}

API Real gm2_get_par_alignment() noexcept {
    return draw.option().alignment[1] << draw.option().alignment.offset(1);
}

API Real gm2_get_word_wrapping() noexcept {
    return draw.option().word_wrapping;
}

API Real gm2_get_text_direction() noexcept {
    return draw.option().direction[0] << draw.option().direction.offset(0);
}

API Real gm2_get_par_direction() noexcept {
    return draw.option().direction[1] << draw.option().direction.offset(1);
}

API Real gm2_get_tab_spacing() noexcept {
    return draw.option().tab_spacing;
}

API Real gm2_get_trimming() noexcept {
    return draw.option().trimming;
}

API Real gm2_get_max_width() noexcept {
    return draw.option().max_size.x();
}

API Real gm2_get_max_height() noexcept {
    return draw.option().max_size.y();
}

API StringRef gm2_get_font() noexcept {
    auto iter{ key_map.find(draw.option().font) };
    string_value = iter == key_map.end() ? String{} : String{ iter->second };
    return string_value.data();
}

API StringRef gm2_get_font_name() noexcept {
    auto font{ draw.option().font.lock() };
    string_value = font == nullptr ? String{} : String{ to_string(font->desc.name) };
    return string_value.data();
}

API Real gm2_get_font_weight() noexcept {
    auto font{ draw.option().font.lock() };
    return font == nullptr ? -1. : font->desc.properties[0] << font->desc.properties.offset(0);
}

API Real gm2_get_font_style() noexcept {
    auto font{ draw.option().font.lock() };
    return font == nullptr ? -1. : font->desc.properties[1] << font->desc.properties.offset(1);
}

API Real gm2_get_font_stretch() noexcept {
    auto font{ draw.option().font.lock() };
    return font == nullptr ? -1. : font->desc.properties[2] << font->desc.properties.offset(2);
}

API Real gm2_get_font_size() noexcept {
    auto font{ draw.option().font.lock() };
    return font == nullptr ? -1 : font->desc.size;
}

API StringRef gm2_get_font_locale() noexcept {
    auto font{ draw.option().font.lock() };
    string_value = font == nullptr ? String{} : String{ to_string(font->desc.locale) };
    return string_value.data();
}

API Real gm2_get_letter_spacing() noexcept {
    return draw.option().letter_spacing;
}

API Real gm2_get_line_spacing_type() noexcept {
    return draw.option().line_spacing.type;
}

API Real gm2_get_line_height() noexcept {
    return draw.option().line_spacing.line_height;
}

API Real gm2_get_baseline() noexcept {
    return draw.option().line_spacing.baseline;
}

API Real gm2_get_origin_x() noexcept {
    return draw.option().origin.x();
}

API Real gm2_get_origin_y() noexcept {
    return draw.option().origin.y();
}

API Real gm2_get_transform_a00() noexcept {
    return draw.option().transform(0, 0);
}

API Real gm2_get_transform_a01() noexcept {
    return draw.option().transform(0, 1);
}

API Real gm2_get_transform_a10() noexcept {
    return draw.option().transform(1, 0);
}

API Real gm2_get_transform_a11() noexcept {
    return draw.option().transform(1, 1);
}

API Real gm2_get_transform_dx() noexcept {
    return draw.option().transform.translation().x();
}

API Real gm2_get_transform_dy() noexcept {
    return draw.option().transform.translation().y();
}

API Real gm2_get_color_tl() noexcept {
    return swap_red_blue(draw.option().color[0]);
}

API Real gm2_get_color_tr() noexcept {
    return swap_red_blue(draw.option().color[1]);
}

API Real gm2_get_color_bl() noexcept {
    return swap_red_blue(draw.option().color[2]);
}

API Real gm2_get_color_br() noexcept {
    return swap_red_blue(draw.option().color[3]);
}

API Real gm2_get_opacity() noexcept {
    return draw.option().opacity;
}
