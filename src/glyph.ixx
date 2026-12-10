module;

#include "log.h"

#include <d3d8.h>
#include <dwrite_3.h>
#include <eigen3/Eigen/Core>
#include <rectpack2D/finders_interface.h>
#include <spdlog/spdlog.h>
#include <wil/com.h>

export module gm.glyph;

import std;
import gm.log;
import gm.types;
import gm.utils;
import gm.env;

namespace gm {

    class TextureLock {
        wil::com_ptr<IDirect3DTexture8> _texture;
        std::mdspan<u8, std::dextents<usize, 2>, std::layout_stride> _data;

    public:
        TextureLock() noexcept = default;

        TextureLock(const wil::com_ptr<IDirect3DTexture8>& texture) {
            assert(texture);

            D3DSURFACE_DESC desc;
            GM_THROW_IF_FAILED(texture->GetLevelDesc(0, &desc));

            D3DLOCKED_RECT lock;
            GM_THROW_IF_FAILED(texture->LockRect(0, &lock, nullptr, D3DLOCK_NO_DIRTY_UPDATE));

            _texture = texture;
            _data = { static_cast<u8*>(lock.pBits),
                      { std::extents{ desc.Height, desc.Width }, std::array{ static_cast<usize>(lock.Pitch), 1uz } } };
        }

        TextureLock(TextureLock&& other) noexcept {
            std::ranges::swap(*this, other);
        }

        ~TextureLock() noexcept {
            if (env::is_d3d_active() && _texture) {
                GM_WARN_IF_FAILED(_texture->UnlockRect(0));
            }
        }

        TextureLock& operator=(TextureLock&& other) noexcept {
            std::ranges::swap(*this, other);
            return *this;
        }

        operator bool() const noexcept {
            return _texture != nullptr;
        }

        friend void swap(TextureLock& left, TextureLock& right) noexcept {
            std::ranges::swap(left._texture, right._texture);
            std::ranges::swap(left._data, right._data);
        }

        void update(Eigen::Vector2<usize> pos, const std::mdspan<const u8, std::dextents<usize, 2>>& data) const {
            assert(*this);

            RECT rect{ static_cast<isize>(pos.x()),
                       static_cast<isize>(pos.y()),
                       static_cast<isize>(pos.x() + data.extent(1)),
                       static_cast<isize>(pos.y() + data.extent(0)) };
            GM_THROW_IF_FAILED(_texture->AddDirtyRect(&rect));

            for (usize j{}; j < data.extent(0); ++j) {
                std::ranges::copy_n(&data[j, 0], static_cast<isize>(data.extent(1)), &_data[pos.y() + j, pos.x()]);
            }
        }
    };

    export struct GlyphSpec {
        wil::com_ptr<env::DwFontFace> face;
        u16 gid;
        f32 size;

        friend bool operator==(const GlyphSpec& left, const GlyphSpec& right) noexcept = default;
    };

}

template <>
struct std::hash<gm::GlyphSpec> {
    gm::usize operator()(const gm::GlyphSpec& value) const noexcept {
        return gm::hash_combine(gm::Hash{}, value.face, value.gid, value.size);
    }
};

namespace gm {

    export struct GlyphMeta {
        wil::com_ptr<IDirect3DTexture8> texture;
        Eigen::Vector2<usize> start{ 0, 0 };
        Eigen::Vector2<usize> end{ 0, 0 };
        Eigen::Vector2<isize> offset{ 0, 0 };
        bool orientation{};
    };

    export struct AtlasOption : AtlasUserOption {
        f32 scale{ 1 };
        usize padding{};
        f32 gamma{ 1 };
    };

    export class GlyphAtlas {
        AtlasOption _option{ { .max_texture_num = 0 } };

        std::array<u8, 256> _alpha_map{ [&] noexcept {
            std::array<u8, 256> result;
            for (usize i{}; i < result.size(); ++i) {
                result[i] = fast_round<u8>(std::pow(static_cast<f32>(i) / 255.f, _option.gamma) * 255.f);
            }
            return result;
        }() };

        std::unordered_map<GlyphSpec, GlyphMeta> _data;
        std::unordered_map<env::DwFontFace*, wil::com_ptr<env::DwFontFace>> _face_map;
        usize _texture_num{};
        wil::com_ptr<IDirect3DTexture8> _current_texture;
        rectpack2D::empty_spaces<true> _current_bin{ {} };

    public:
        GlyphAtlas() noexcept = default;

        GlyphAtlas(AtlasOption option) noexcept
            : _option{ std::move(option) } {

            assert(_option.is_valid());
        }

        GlyphAtlas(GlyphAtlas&&) noexcept = default;
        GlyphAtlas& operator=(GlyphAtlas&&) noexcept = default;

        operator bool() const noexcept {
            return _option.max_texture_num > 0;
        }

        const AtlasOption& option() const noexcept {
            assert(*this);
            return _option;
        }

        template <std::ranges::input_range R, class SpecFn>
        std::vector<const GlyphMeta*> get(R&& items, SpecFn&& spec_func) {
            assert(*this);

            TextureLock lock;
            std::vector<const GlyphMeta*> result;
            for (auto& item : std::forward<R>(items)) {
                GlyphSpec spec{ std::forward<SpecFn>(spec_func)(item) };
                auto iter{ _data.find(spec) };
                if (iter != _data.end()) {
                    result.push_back(&iter->second);
                    continue;
                }

                wil::com_ptr face{ spec.face };
                bool is_new_face{};
                DWRITE_FONT_SIMULATIONS simulations{ face->GetSimulations() };
                if (simulations & DWRITE_FONT_SIMULATIONS_OBLIQUE) {
                    simulations &= ~DWRITE_FONT_SIMULATIONS_OBLIQUE;

                    auto face_iter{ _face_map.find(face.get()) };
                    if (face_iter != _face_map.end()) {
                        face = face_iter->second;
                    } else {
                        wil::com_ptr<env::DwFontResource> resource;
                        GM_THROW_IF_FAILED(face->GetFontResource(&resource));
                        GM_THROW_IF_FAILED(resource->CreateFontFace(simulations, nullptr, 0, &face));
                        is_new_face = true;
                    }
                }

                DWRITE_GLYPH_RUN run{ face.get(), spec.size, 1, &spec.gid };
                DWRITE_MATRIX transform{ _option.scale, 0, 0, _option.scale };
                wil::com_ptr<env::DwGlyphRunAnalysis> rasterizer;
                GM_THROW_IF_FAILED(
                    env::dw().factory->CreateGlyphRunAnalysis(
                        &run,
                        &transform,
                        DWRITE_RENDERING_MODE1_NATURAL_SYMMETRIC,
                        DWRITE_MEASURING_MODE_NATURAL,
                        DWRITE_GRID_FIT_MODE_DISABLED,
                        DWRITE_TEXT_ANTIALIAS_MODE_GRAYSCALE,
                        0,
                        0,
                        &rasterizer
                    )
                );

                RECT aabb;
                GM_THROW_IF_FAILED(rasterizer->GetAlphaTextureBounds(DWRITE_TEXTURE_ALIASED_1x1, &aabb));

                Eigen::Vector2<isize> start{ aabb.left, aabb.top };
                Eigen::Vector2<isize> end{ aabb.right, aabb.bottom };
                Eigen::Vector2<usize> size{ (end - start).cast<usize>() };
                if ((size.array() == 0).any()) {
                    result.push_back(&_data.try_emplace(spec).first->second);
                } else {
                    Eigen::Vector2<usize> padded_size{ size + Eigen::Vector2<usize>::Constant(_option.padding * 2) };
                    if ((padded_size.array() > _option.texture_size.array()).any()
                        && (padded_size.reverse().array() > _option.texture_size.array()).any()) {
                        throw std::runtime_error{ "Glyph too large" };
                    }

                    usize texture_num{ _texture_num };
                    wil::com_ptr texture{ _current_texture };
                    rectpack2D::empty_spaces bin{ _current_bin };
                    rectpack2D::rect_wh box{ static_cast<isize>(size.x() + _option.padding),
                                             static_cast<isize>(size.y() + _option.padding) };
                    auto insert_result{ bin.insert(box) };
                    if (!insert_result) {
                        if (texture_num++ >= _option.max_texture_num) {
                            throw std::runtime_error{ "Too many textures" };
                        }

                        GM_THROW_IF_FAILED(
                            env::d3d().device->CreateTexture(
                                _option.texture_size.x(),
                                _option.texture_size.y(),
                                1,
                                0,
                                D3DFMT_A8,
                                D3DPOOL_MANAGED,
                                &texture
                            )
                        );

                        lock = texture;
                        bin.reset(
                            { static_cast<isize>(_option.texture_size.x() - _option.padding),
                              static_cast<isize>(_option.texture_size.y() - _option.padding) }
                        );
                        insert_result = bin.insert(box);
                    }

                    std::vector<u8> alpha(size.prod());
                    GM_THROW_IF_FAILED(
                        rasterizer->CreateAlphaTexture(DWRITE_TEXTURE_ALIASED_1x1, &aabb, alpha.data(), alpha.size())
                    );
                    std::mdspan alpha_view{ alpha.data(), size.y(), size.x() };

                    if (insert_result->flipped) {
                        size.reverseInPlace();
                        padded_size.reverseInPlace();
                    }

                    std::vector<u8> padded(padded_size.prod());
                    std::mdspan padded_view{ padded.data(), padded_size.y(), padded_size.x() };
                    if (!insert_result->flipped) {
                        for (usize j{}; j < size.y(); ++j) {
                            for (usize i{}; i < size.x(); ++i) {
                                padded_view[j + _option.padding, i + _option.padding] = _alpha_map[alpha_view[j, i]];
                            }
                        }
                    } else {
                        for (usize j{}; j < size.y(); ++j) {
                            for (usize i{}; i < size.x(); ++i) {
                                padded_view[j + _option.padding, i + _option.padding]
                                    = _alpha_map[alpha_view[size.x() - 1 - i, j]];
                            }
                        }
                    }

                    if (!lock) {
                        lock = _current_texture;
                    }

                    Eigen::Vector2<usize> pos{ static_cast<usize>(insert_result->x) + _option.padding,
                                               static_cast<usize>(insert_result->y) + _option.padding };
                    lock.update(pos - Eigen::Vector2<usize>::Constant(_option.padding), padded_view);

                    _texture_num = texture_num;
                    _current_texture = texture;
                    _current_bin = std::move(bin);

                    result.push_back(
                        &_data.try_emplace(spec, _current_texture, pos, pos + size, start, insert_result->flipped)
                             .first->second
                    );
                }

                if (is_new_face) {
                    _face_map.try_emplace(spec.face.get(), face);
                }
            }

            return result;
        }
    };

}
