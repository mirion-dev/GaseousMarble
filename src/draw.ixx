module;

#include "log.h"

#include <cassert>
#include <d3d8.h>
#include <eigen3/Eigen/Geometry>
#include <spdlog/spdlog.h>
#include <wil/com.h>

export module gm.draw;

import std;
import gm.log;
import gm.types;
import gm.utils;
import gm.env;
import gm.glyph;
import gm.font;
import gm.layout;

namespace gm {

    export struct DrawOption : LayoutOption {
        Eigen::Vector2f origin{ 0, 0 };
        Eigen::Affine2f transform{ Eigen::Affine2f::Identity() };
        std::array<u32, 4> color{ 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff };
        f32 opacity{ 1 };

        bool is_valid() const noexcept {
            return LayoutOption::is_valid() && 0 <= opacity && opacity <= 1;
        }
    };

    export class Draw {
        static void _delete_state_block(DWORD state_block) noexcept {
            if (env::is_d3d_active()) {
                GM_WARN_IF_FAILED(env::d3d().device->DeleteStateBlock(state_block));
            }
        }

        using StateBlock = Handle<DWORD, _delete_state_block, -1>;

        struct Vertex {
            f32 x;
            f32 y;
            f32 z;
            f32 rhw;
            u32 color;
            f32 u;
            f32 v;
        };

        static inline auto _faux_italic_transforms{ [] noexcept {
            std::array<Eigen::Affine2f, 3> result;
            result.fill(Eigen::Affine2f::Identity());
            result[1].shear(0, -std::tan(env::config().faux_italic_angle.x()));
            result[2].shear(std::tan(env::config().faux_italic_angle.y()), 0);
            return result;
        }() };
        static inline std::array<Eigen::Affine2f, 4> _orientation_transforms{
            Eigen::Affine2f::Identity(),
            Eigen::Affine2f{ Eigen::Matrix2f{ { 0, -1 }, { 1, 0 } } },
            Eigen::Affine2f{ Eigen::Matrix2f{ { -1, 0 }, { 0, -1 } } },
            Eigen::Affine2f{ Eigen::Matrix2f{ { 0, 1 }, { -1, 0 } } }
        };

        DrawOption _option;

        StateBlock _state_block;
        LayoutCache* _cache{};

        static void _init() {
            auto device{ env::d3d().device };
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_CLIPPING, true));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_CLIPPLANEENABLE, 0));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_EDGEANTIALIAS, false));

            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_FOGENABLE, false));

            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_ALPHATESTENABLE, false));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_STENCILENABLE, false));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_ZENABLE, false));

            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_ALPHABLENDENABLE, true));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA));
            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA));
            GM_THROW_IF_FAILED(device->SetRenderState(
                D3DRS_COLORWRITEENABLE,
                D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE
                    | D3DCOLORWRITEENABLE_ALPHA
            ));

            GM_THROW_IF_FAILED(device->SetPixelShader(0));
            GM_THROW_IF_FAILED(device->SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1));

            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE));

            GM_THROW_IF_FAILED(device->SetRenderState(D3DRS_WRAP0, 0));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_MAGFILTER, env::config().texture_filtering));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_MINFILTER, env::config().texture_filtering));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_NONE));

            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE));
            GM_THROW_IF_FAILED(device->SetTextureStageState(0, D3DTSS_RESULTARG, D3DTA_CURRENT));
            GM_THROW_IF_FAILED(device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE));

            GM_THROW_IF_FAILED(device->SetTexture(0, nullptr));
            GM_THROW_IF_FAILED(device->SetStreamSource(0, nullptr, 0));
        }

    public:
        Draw() noexcept = default;

        explicit Draw(LayoutCache& cache) noexcept
            : _cache{ &cache } {}

        operator bool() const noexcept {
            return _cache != nullptr;
        }

        void dx_reset() noexcept {
            assert(*this);
            _state_block.reset();
        }

        template <class Self>
        auto& option(this Self& self) noexcept {
            assert(self);
            return self._option;
        }

        void text(Eigen::Vector2f pos, std::wstring_view text) {
            assert(*this);

            if (!_option.is_valid()) {
                throw std::invalid_argument{ "Invalid draw options" };
            }

            auto& [glyphs, text_aabb]{ _cache->get({ text, _option }) };
            GlyphAtlas& atlas{ _option.font.lock()->atlas };
            auto glyph_meta{ atlas.get(glyphs, [](const GlyphInstance& glyph) noexcept -> const GlyphSpec& {
                return glyph;
            }) };

            auto device{ env::d3d().device };
            D3DVIEWPORT8 d3d_view;
            GM_THROW_IF_FAILED(device->GetViewport(&d3d_view));

            Eigen::Vector2f view_start{ static_cast<f32>(d3d_view.X), static_cast<f32>(d3d_view.Y) };
            Eigen::Vector2f view_size{ static_cast<f32>(d3d_view.Width), static_cast<f32>(d3d_view.Height) };
            Eigen::AlignedBox2f view{ view_start, view_start + view_size };

            Eigen::Affine2f user_transform{ _option.transform };
            if (_option.is_box_model()) {
                user_transform.translate((-_option.max_size.array() * _option.origin.array()).matrix());
            }
            user_transform.pretranslate((pos.array() - .5f).matrix());

            static constexpr std::array UV_ORIENTATION_MAP{ std::array{ 0, 1, 2, 3 }, std::array{ 1, 3, 0, 2 } };

            f32 padding{ atlas.option().padding > 0 ? .5f : 0 };
            Eigen::Vector2f texture_size{ atlas.option().texture_size.cast<f32>() };
            Eigen::Vector2f inv_text_size{ (text_aabb.sizes().array() > 0).select(1 / text_aabb.sizes().array(), 0) };
            std::unordered_map<wil::com_ptr<IDirect3DTexture8>, std::vector<Vertex>> batches;
            for (auto [glyph, meta] : std::views::zip(glyphs, glyph_meta)) {
                if (!meta->texture) {
                    continue;
                }

                Eigen::Vector2f start{ meta->offset.cast<f32>() };
                Eigen::Vector2<usize> size{ meta->end - meta->start };
                if (meta->orientation) {
                    size.reverseInPlace();
                }

                Eigen::AlignedBox2f raw_aabb{ (start.array() - padding) / atlas.option().scale,
                                              ((start + size.cast<f32>()).array() + padding) / atlas.option().scale };
                auto& orientation_transform{ _orientation_transforms[glyph.orientation] };
                auto& faux_italic_transform{ _faux_italic_transforms[static_cast<usize>(glyph.faux_italic)] };
                Eigen::Affine2f transform{ user_transform * Eigen::Translation2f{ glyph.pos } * orientation_transform
                                           * faux_italic_transform };
                if (!view.intersects(raw_aabb.transformed(transform))) {
                    continue;
                }

                Eigen::AlignedBox2f uv_aabb{ (meta->start.cast<f32>().array() - padding) / texture_size.array(),
                                             (meta->end.cast<f32>().array() + padding) / texture_size.array() };
                auto& uv_map{ UV_ORIENTATION_MAP[meta->orientation] };
                Eigen::Affine2f norm_transform{ Eigen::Scaling(inv_text_size)
                                                * Eigen::Translation2f{ glyph.pos - text_aabb.min() }
                                                * orientation_transform };
                std::array<Vertex, 4> vertices;
                for (usize i{}; i < vertices.size(); ++i) {
                    Eigen::Vector2f raw_corner{ raw_aabb.corner(static_cast<Eigen::AlignedBox2f::CornerType>(i)) };
                    Eigen::Vector2f corner{ transform * raw_corner };
                    Eigen::Vector2f uv{ uv_aabb.corner(static_cast<Eigen::AlignedBox2f::CornerType>(uv_map[i])) };
                    Eigen::Vector2f factor{ (norm_transform * raw_corner).array().max(0).min(1) };
                    u32 color{ with_opacity(
                        bilerp_color(
                            _option.color[0],
                            _option.color[1],
                            _option.color[2],
                            _option.color[3],
                            factor.x(),
                            factor.y()
                        ),
                        _option.opacity
                    ) };
                    vertices[i] = { corner.x(), corner.y(), 0, 1, color, uv.x(), uv.y() };
                }

                batches[meta->texture].append_range(
                    std::array{ vertices[0], vertices[1], vertices[2], vertices[3], vertices[2], vertices[1] }
                );
            }

            if (!_state_block) {
                StateBlock state_block;
                {
                    GM_THROW_IF_FAILED(device->BeginStateBlock());
                    auto _{ wil::scope_exit([&] noexcept { GM_WARN_IF_FAILED(device->EndStateBlock(&state_block)); }) };
                    _init();
                }
                _state_block = std::move(state_block);
            }

            GM_THROW_IF_FAILED(device->CaptureStateBlock(_state_block.get()));
            auto _{ wil::scope_exit([&] noexcept { GM_WARN_IF_FAILED(device->ApplyStateBlock(_state_block.get())); }) };
            _init();

            for (auto& [texture, vertices] : batches) {
                GM_THROW_IF_FAILED(device->SetTexture(0, texture.get()));
                GM_THROW_IF_FAILED(
                    device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, vertices.size() / 3, vertices.data(), sizeof(Vertex))
                );
            }
        }

        Eigen::AlignedBox2f text_aabb(std::wstring_view text) const {
            assert(*this);

            if (!_option.is_valid()) {
                throw std::invalid_argument{ "Invalid draw options" };
            }

            Eigen::AlignedBox2f aabb{ _cache->get({ text, _option }).aabb };
            if (_option.is_box_model()) {
                aabb.translate((-_option.max_size.array() * _option.origin.array()).matrix());
            }

            aabb.transform(_option.transform);
            aabb.translate(Eigen::Vector2f::Constant(-.5f));
            return aabb;
        }
    };

}
