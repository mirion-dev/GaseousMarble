module;

#include "log.h"

#include <boost/smart_ptr/weak_ptr.hpp>
#include <dwrite_3.h>
#include <eigen3/Eigen/Geometry>
#include <spdlog/spdlog.h>
#include <wil/com.h>
#include <wil/cppwinrt.h>

export module gm.layout;

import std;
import gm.log;
import gm.types;
import gm.utils;
import gm.env;
import gm.glyph;
import gm.font;

namespace gm {

    export struct GlyphInstance : GlyphSpec {
        enum class FauxItalic {
            none,
            horizontal,
            vertical
        };

        Eigen::Vector2f pos;
        DWRITE_GLYPH_ORIENTATION_ANGLE orientation;
        FauxItalic faux_italic;
    };

    class LayoutCollector : public winrt::implements<LayoutCollector, env::DwTextRenderer> {
        static inline std::array<Eigen::Matrix2f, 4> _orientation_transforms{ Eigen::Matrix2f::Identity(),
                                                                              Eigen::Matrix2f{ { 0, -1 }, { 1, 0 } },
                                                                              Eigen::Matrix2f{ { -1, 0 }, { 0, -1 } },
                                                                              Eigen::Matrix2f{ { 0, 1 }, { -1, 0 } } };

    public:
        struct Context {
            std::vector<GlyphInstance>& glyphs;
        };

        STDMETHODIMP IsPixelSnappingDisabled(void* client_drawing_context, BOOL* is_disabled) noexcept override {
            *is_disabled = true;
            return S_OK;
        }

        STDMETHODIMP GetCurrentTransform(void* client_drawing_context, DWRITE_MATRIX* transform) noexcept override {
            *transform = { 1, 0, 0, 1 };
            return S_OK;
        }

        STDMETHODIMP GetPixelsPerDip(void* client_drawing_context, FLOAT* pixels_per_dip) noexcept override {
            *pixels_per_dip = 1;
            return S_OK;
        }

        STDMETHODIMP DrawGlyphRun(
            void* client_drawing_context,
            FLOAT baseline_origin_x,
            FLOAT baseline_origin_y,
            DWRITE_MEASURING_MODE measuring_mode,
            const DWRITE_GLYPH_RUN* glyph_run,
            const DWRITE_GLYPH_RUN_DESCRIPTION* glyph_run_description,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return DrawGlyphRun(
                client_drawing_context,
                baseline_origin_x,
                baseline_origin_y,
                DWRITE_GLYPH_ORIENTATION_ANGLE_0_DEGREES,
                measuring_mode,
                glyph_run,
                glyph_run_description,
                client_drawing_effect
            );
        }

        STDMETHODIMP DrawUnderline(
            void* client_drawing_context,
            FLOAT baseline_origin_x,
            FLOAT baseline_origin_y,
            const DWRITE_UNDERLINE* underline,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return DrawUnderline(
                client_drawing_context,
                baseline_origin_x,
                baseline_origin_y,
                DWRITE_GLYPH_ORIENTATION_ANGLE_0_DEGREES,
                underline,
                client_drawing_effect
            );
        }

        STDMETHODIMP DrawStrikethrough(
            void* client_drawing_context,
            FLOAT baseline_origin_x,
            FLOAT baseline_origin_y,
            const DWRITE_STRIKETHROUGH* strikethrough,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return DrawStrikethrough(
                client_drawing_context,
                baseline_origin_x,
                baseline_origin_y,
                DWRITE_GLYPH_ORIENTATION_ANGLE_0_DEGREES,
                strikethrough,
                client_drawing_effect
            );
        }

        STDMETHODIMP
        DrawInlineObject(
            void* client_drawing_context,
            FLOAT origin_x,
            FLOAT origin_y,
            IDWriteInlineObject* inline_object,
            BOOL is_sideways,
            BOOL is_right_to_left,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return DrawInlineObject(
                client_drawing_context,
                origin_x,
                origin_y,
                DWRITE_GLYPH_ORIENTATION_ANGLE_0_DEGREES,
                inline_object,
                is_sideways,
                is_right_to_left,
                client_drawing_effect
            );
        }

        STDMETHODIMP DrawGlyphRun(
            void* client_drawing_context,
            FLOAT baseline_origin_x,
            FLOAT baseline_origin_y,
            DWRITE_GLYPH_ORIENTATION_ANGLE orientation_angle,
            DWRITE_MEASURING_MODE measuring_mode,
            const DWRITE_GLYPH_RUN* glyph_run,
            const DWRITE_GLYPH_RUN_DESCRIPTION* glyph_run_description,
            IUnknown* client_drawing_effect
        ) noexcept override {
            assert(client_drawing_context != nullptr);

            Context& context{ *static_cast<Context*>(client_drawing_context) };
            Eigen::Vector2f origin{ baseline_origin_x, baseline_origin_y };

            wil::com_ptr_nothrow face_base{ glyph_run->fontFace };
            wil::com_ptr<env::DwFontFace> face;
            GM_RETURN_IF_FAILED(face_base.query_to<env::DwFontFace>(&face));

            DWRITE_FONT_METRICS face_metrics;
            face->GetMetrics(&face_metrics);

            f32 size{ glyph_run->fontEmSize };
            bool is_sideways{ static_cast<bool>(glyph_run->isSideways) };
            bool is_rtl{ glyph_run->bidiLevel % 2 == 1 };
            f32 scale{ size / static_cast<f32>(face_metrics.designUnitsPerEm) };
            usize orientation{ (static_cast<usize>(orientation_angle) + is_sideways) % 4 };
            GlyphInstance::FauxItalic faux_italic{};
            if (face->GetSimulations() & DWRITE_FONT_SIMULATIONS_OBLIQUE) {
                faux_italic = is_sideways ? GlyphInstance::FauxItalic::vertical : GlyphInstance::FauxItalic::horizontal;
            }

            std::vector<DWRITE_GLYPH_METRICS> metrics;
            if (is_sideways || is_rtl) {
                metrics.resize(glyph_run->glyphCount);
                GM_RETURN_IF_FAILED(face->GetDesignGlyphMetrics(
                    glyph_run->glyphIndices, glyph_run->glyphCount, metrics.data(), is_sideways
                ));
            }

            f32 cursor{};
            for (usize i{}; i < glyph_run->glyphCount; ++i) {
                GlyphSpec spec{ face, glyph_run->glyphIndices[i], size };
                f32 advance{ glyph_run->glyphAdvances != nullptr ? glyph_run->glyphAdvances[i] : 0 };
                f32 offset_x{ glyph_run->glyphOffsets != nullptr ? glyph_run->glyphOffsets[i].advanceOffset : 0 };
                f32 offset_y{ glyph_run->glyphOffsets != nullptr ? -glyph_run->glyphOffsets[i].ascenderOffset : 0 };

                Eigen::Vector2f pos{ cursor, offset_y };
                if (!is_sideways) {
                    if (!is_rtl) {
                        pos.x() += offset_x;
                    } else {
                        pos.x() -= offset_x + static_cast<f32>(metrics[i].advanceWidth) * scale;
                    }
                } else {
                    pos.x() += static_cast<f32>(metrics[i].verticalOriginY) * scale;
                    pos.y() += static_cast<f32>(metrics[i].advanceWidth) * scale / 2;
                    if (!is_rtl) {
                        pos.x() += offset_x;
                    } else {
                        pos.x() -= offset_x + static_cast<f32>(metrics[i].advanceHeight) * scale;
                    }
                }

                if (!is_rtl) {
                    cursor += advance;
                } else {
                    cursor -= advance;
                }

                context.glyphs.emplace_back(
                    spec, origin + _orientation_transforms[orientation] * pos, orientation_angle, faux_italic
                );
            }

            return S_OK;
        }

        STDMETHODIMP DrawUnderline(
            void* client_drawing_context,
            FLOAT baseline_origin_x,
            FLOAT baseline_origin_y,
            DWRITE_GLYPH_ORIENTATION_ANGLE orientation_angle,
            const DWRITE_UNDERLINE* underline,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return S_OK;
        }

        STDMETHODIMP DrawStrikethrough(
            void* client_drawing_context,
            FLOAT baseline_origin_x,
            FLOAT baseline_origin_y,
            DWRITE_GLYPH_ORIENTATION_ANGLE orientation_angle,
            const DWRITE_STRIKETHROUGH* strikethrough,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return S_OK;
        }

        STDMETHODIMP DrawInlineObject(
            void* client_drawing_context,
            FLOAT origin_x,
            FLOAT origin_y,
            DWRITE_GLYPH_ORIENTATION_ANGLE orientation_angle,
            IDWriteInlineObject* inline_object,
            BOOL is_sideways,
            BOOL is_right_to_left,
            IUnknown* client_drawing_effect
        ) noexcept override {
            return S_OK;
        }
    };

    export struct LayoutOption {
        using Direction = Packed<u32, 4, 4, 24>;
        using Alignment = Packed<u32, 4, 4, 24>;

        static constexpr f32 INFINITY_{ 1e5 };

        // `DEFAULT` is disabled because it is a special case of `PROPORTIONAL`
        // NOT PLANNED: Advanced typography properties (`leadingBefore` and `fontLineGapUsage`)
        struct LineSpacing {
            DWRITE_LINE_SPACING_METHOD type{ DWRITE_LINE_SPACING_METHOD_PROPORTIONAL };
            f32 line_height{ 1 };
            f32 baseline{ 1 };

            bool is_valid() const noexcept {
                return type != DWRITE_LINE_SPACING_METHOD_DEFAULT && line_height >= 0;
            }

            friend bool operator==(const LineSpacing&, const LineSpacing&) noexcept = default;
        };

        // [IDWriteTextFormat]
        Direction direction;
        Alignment alignment;
        // `WRAP` is disabled because `EMERGENCY_BREAK` and `WHOLE_WORD` are more specific
        DWRITE_WORD_WRAPPING word_wrapping{ DWRITE_WORD_WRAPPING_WHOLE_WORD };
        // NOT PLANNED: Delimiters (`trimmingOptions.{delimiter,delimiterCount}`) and inline objects (`trimmingSign`)
        DWRITE_TRIMMING_GRANULARITY trimming{};
        f32 tab_spacing{};

        // [IDWriteTextLayout]
        boost::weak_ptr<Font> font;
        Eigen::Vector2f max_size{ 0, 0 };
        // NOT PLANNED: Decorations (`Underline`, `Strikethrough` and `DrawingEffect`),
        //              inline objects (`InlineObject`) and advanced typography properties (`Typography`)

        // [IDWriteTextLayout1]
        f32 letter_spacing{}; // Simulated by `CharacterSpacing`
        // NOT PLANNED: Advanced typography properties (`PairKerning`)

        // [IDWriteTextLayout2]
        // NOT PLANNED: All methods are used for advanced typography properties

        // [IDWriteTextLayout3]
        LineSpacing line_spacing;

        // [IDWriteTextLayout4]
        // NOT PLANNED: All methods are used for VF

        DWRITE_READING_DIRECTION text_direction() const noexcept {
            return static_cast<DWRITE_READING_DIRECTION>(direction[0]);
        }

        DWRITE_FLOW_DIRECTION par_direction() const noexcept {
            return static_cast<DWRITE_FLOW_DIRECTION>(direction[1]);
        }

        DWRITE_TEXT_ALIGNMENT text_alignment() const noexcept {
            return static_cast<DWRITE_TEXT_ALIGNMENT>(alignment[0]);
        }

        DWRITE_PARAGRAPH_ALIGNMENT par_alignment() const noexcept {
            return static_cast<DWRITE_PARAGRAPH_ALIGNMENT>(alignment[1]);
        }

        bool is_text_forward() const noexcept {
            return text_direction() % 2 == 0;
        }

        bool is_par_forward() const noexcept {
            return par_direction() % 2 == 0;
        }

        bool is_vertical_writing() const noexcept {
            return text_direction() >> 1;
        }

        bool is_box_model() const noexcept {
            return (max_size.array() > 0).all();
        }

        bool is_valid() const noexcept {
            return direction[2] == 0
                   && text_direction() >> 1 == par_direction() >> 1
                   && alignment[2] == 0
                   && word_wrapping != DWRITE_WORD_WRAPPING_WRAP
                   && tab_spacing >= 0
                   && !font.expired()
                   && (max_size.array() >= 0).all()
                   && line_spacing.is_valid();
        }

        friend bool operator==(const LayoutOption& left, const LayoutOption& right) noexcept {
            return left.direction == right.direction
                   && left.alignment == right.alignment
                   && left.word_wrapping == right.word_wrapping
                   && left.trimming == right.trimming
                   && left.tab_spacing == right.tab_spacing
                   && left.font.owner_equals(right.font)
                   && left.max_size == right.max_size
                   && left.letter_spacing == right.letter_spacing
                   && left.line_spacing == right.line_spacing;
        }
    };

}

template <>
struct std::hash<gm::LayoutOption::LineSpacing> {
    gm::usize operator()(const gm::LayoutOption::LineSpacing& value) const noexcept {
        return gm::hash_combine(gm::Hash{}, value.type, value.line_height, value.baseline);
    }
};

template <>
struct std::hash<gm::LayoutOption> {
    gm::usize operator()(const gm::LayoutOption& value) const noexcept {
        return gm::hash_combine(
            gm::Hash{},
            value.alignment,
            value.direction,
            value.word_wrapping,
            value.trimming,
            value.tab_spacing,
            value.font,
            value.max_size,
            value.letter_spacing,
            value.line_spacing
        );
    }
};

namespace gm {

    export struct LayoutSpecRef {
        std::wstring_view text;
        const LayoutOption& option;

        friend bool operator==(const LayoutSpecRef& left, const LayoutSpecRef& right) noexcept {
            return left.text == right.text && left.option == right.option;
        }
    };

}

template <>
struct std::hash<gm::LayoutSpecRef> {
    gm::usize operator()(const gm::LayoutSpecRef& value) const noexcept {
        return gm::hash_combine(gm::Hash{}, value.text, value.option);
    }
};

namespace gm {

    export struct LayoutSpec {
        std::wstring text;
        LayoutOption option;

        template <std::convertible_to<LayoutSpecRef> R>
        static LayoutSpec from(R&& spec) noexcept {
            auto [text, option]{ static_cast<LayoutSpecRef>(spec) };
            return { std::wstring{ text }, option };
        }

        operator LayoutSpecRef() const noexcept {
            return { text, option };
        }
    };

    export struct Layout {
        std::vector<GlyphInstance> glyphs;
        Eigen::AlignedBox2f aabb;

        static Layout from(const LayoutSpecRef& spec) {
            assert(spec.option.is_valid());

            const FontDesc& font_desc{ spec.option.font.lock()->desc };
            wil::com_ptr<IDWriteTextFormat> format_base;
            GM_THROW_IF_FAILED(
                env::dw().factory->CreateTextFormat(
                    font_desc.name.data(),
                    font_desc.collection.get(),
                    font_desc.weight(),
                    font_desc.style(),
                    font_desc.stretch(),
                    font_desc.size,
                    font_desc.locale.data(),
                    &format_base
                )
            );
            wil::com_ptr format{ format_base.query<env::DwTextFormat>() };

            wil::com_ptr<IDWriteTextLayout> layout_base;
            GM_THROW_IF_FAILED(
                env::dw().factory->CreateTextLayout(
                    spec.text.data(),
                    spec.text.size(),
                    format.get(),
                    LayoutOption::INFINITY_,
                    LayoutOption::INFINITY_,
                    &layout_base
                )
            );
            wil::com_ptr layout{ layout_base.query<env::DwTextLayout>() };

            DWRITE_TEXT_RANGE range{ 0, spec.text.size() };
            Eigen::Vector2f draw_pos{ 0, 0 };
            Eigen::Vector2f pos{ 0, 0 };

            // [IDWriteTextFormat]
            GM_THROW_IF_FAILED(layout->SetReadingDirection(spec.option.text_direction()));
            GM_THROW_IF_FAILED(layout->SetFlowDirection(spec.option.par_direction()));
            GM_THROW_IF_FAILED(layout->SetTextAlignment(spec.option.text_alignment()));
            GM_THROW_IF_FAILED(layout->SetParagraphAlignment(spec.option.par_alignment()));
            GM_THROW_IF_FAILED(layout->SetWordWrapping(spec.option.word_wrapping));

            DWRITE_TRIMMING trimming{ spec.option.trimming };
            GM_THROW_IF_FAILED(layout->SetTrimming(&trimming, nullptr));

            f32 tab_spacing{ spec.option.tab_spacing };
            if (tab_spacing == 0) {
                tab_spacing = font_desc.size * 4;
            }
            GM_THROW_IF_FAILED(layout->SetIncrementalTabStop(tab_spacing));

            // [IDWriteTextLayout]
            Eigen::Vector2f max_size{
                (spec.option.max_size.array() > 0).select(spec.option.max_size, LayoutOption::INFINITY_)
            };
            f32 extra_width{ spec.option.is_vertical_writing() ? 0 : spec.option.letter_spacing };
            f32 extra_height{ spec.option.letter_spacing - extra_width };
            GM_THROW_IF_FAILED(layout->SetMaxWidth(max_size.x() + extra_width));
            GM_THROW_IF_FAILED(layout->SetMaxHeight(max_size.y() + extra_height));

            bool insert_text_both{ spec.option.text_alignment() == DWRITE_TEXT_ALIGNMENT_CENTER };
            bool insert_text_before{ spec.option.is_text_forward()
                                     == (spec.option.text_alignment() == DWRITE_TEXT_ALIGNMENT_TRAILING) };
            bool insert_par_both{ spec.option.par_alignment() == DWRITE_PARAGRAPH_ALIGNMENT_CENTER };
            bool insert_par_before{ spec.option.is_par_forward()
                                    == (spec.option.par_alignment() == DWRITE_PARAGRAPH_ALIGNMENT_FAR) };
            isize index_text{ spec.option.is_vertical_writing() };
            isize index_par{ 1 - index_text };
            if (!spec.option.is_box_model()) {
                draw_pos[index_text] -= insert_text_both     ? max_size[index_text] / 2
                                        : insert_text_before ? max_size[index_text]
                                                             : 0;
                draw_pos[index_par] -= insert_par_both     ? max_size[index_par] / 2
                                       : insert_par_before ? max_size[index_par]
                                                           : 0;
                pos = draw_pos;
            }

            // [IDWriteTextLayout1]
            f32 leading_spacing{ insert_text_both     ? spec.option.letter_spacing / 2
                                 : insert_text_before ? spec.option.letter_spacing
                                                      : 0 };
            f32 trailing_spacing{ spec.option.letter_spacing - leading_spacing };
            GM_THROW_IF_FAILED(layout->SetCharacterSpacing(leading_spacing, trailing_spacing, 0, range));

            draw_pos[index_text] -= spec.option.is_text_forward() ? leading_spacing : trailing_spacing;

            // [IDWriteTextLayout3]
            DWRITE_LINE_SPACING line_spacing{ spec.option.line_spacing.type,
                                              spec.option.line_spacing.line_height,
                                              spec.option.line_spacing.baseline,
                                              0,
                                              DWRITE_FONT_LINE_GAP_USAGE_ENABLED };
            GM_THROW_IF_FAILED(layout->SetLineSpacing(&line_spacing));

            Layout result;
            LayoutCollector::Context context{ result.glyphs };
            wil::com_ptr<LayoutCollector> collector;
            collector.attach(winrt::make_self<LayoutCollector>().detach());
            GM_THROW_IF_FAILED(layout->Draw(&context, collector.get(), draw_pos.x(), draw_pos.y()));

            DWRITE_TEXT_METRICS metrics;
            GM_THROW_IF_FAILED(layout->GetMetrics(&metrics));

            Eigen::Vector2f start{ pos + Eigen::Vector2f{ metrics.left, metrics.top } };
            Eigen::Vector2f size{ std::max(metrics.width - extra_width, 0.f),
                                  std::max(metrics.height - extra_height, 0.f) };
            result.aabb = { start, start + size };

            return result;
        }
    };

    export class LayoutCache {
        usize _cache_size{};

        std::list<std::pair<LayoutSpec, Layout>> _data;
        std::unordered_map<LayoutSpecRef, decltype(_data)::iterator> _map;

    public:
        LayoutCache() noexcept = default;

        explicit LayoutCache(usize cache_size) noexcept
            : _cache_size{ cache_size } {

            assert(_cache_size > 0);
        }

        LayoutCache(LayoutCache&&) noexcept = default;
        LayoutCache& operator=(LayoutCache&&) noexcept = default;

        operator bool() const noexcept {
            return _cache_size > 0;
        }

        usize cache_size() const noexcept {
            assert(*this);
            return _cache_size;
        }

        const Layout& get(const LayoutSpecRef& spec) {
            assert(*this && spec.option.is_valid());

            auto map_iter{ _map.find(spec) };
            if (map_iter != _map.end()) {
                auto iter{ map_iter->second };
                _data.splice(_data.end(), _data, iter);
                return iter->second;
            }

            auto iter{ _data.emplace(_data.end(), LayoutSpec::from(spec), Layout::from(spec)) };
            _map.try_emplace(iter->first, iter);

            if (_data.size() > _cache_size) {
                _map.erase(_data.front().first);
                _data.pop_front();
            }

            return iter->second;
        }
    };

}
