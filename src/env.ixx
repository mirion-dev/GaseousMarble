module;

#include "log.h"

#include <d3d8.h>
#include <dwrite_3.h>
#include <eigen3/Eigen/Core>
#include <glaze/glaze_exceptions.hpp>
#include <glaze/toml.hpp>
#include <spdlog/spdlog.h>
#include <wil/com.h>

#undef interface

export module gm.env;

import std;
import gm.log;
import gm.types;
import gm.utils;

template <>
struct glz::meta<D3DTEXTUREFILTERTYPE> {
    static constexpr auto value{ enumerate("point", D3DTEXF_POINT, "linear", D3DTEXF_LINEAR) };
};

template <class T>
struct glz::meta<Eigen::Vector2<T>> {
    static constexpr auto value{ custom<
        [](Eigen::Vector2<T>& value, std::array<T, 2> raw) noexcept { value = { raw[0], raw[1] }; },
        [](const Eigen::Vector2<T>& value) noexcept { return std::array{ value[0], value[1] }; }
    > };
};

namespace gm {

    export struct AtlasUserOption {
        Eigen::Vector2<u32> texture_size{ 1024, 1024 };
        u32 max_texture_num{ 16 };

        bool is_valid() const noexcept {
            return (texture_size.array() > 0).all() && max_texture_num > 0;
        }
    };

}

namespace gm::env {

    constexpr auto CONFIG_PATH{ "gm2.toml" };

    export struct Config {
        D3DTEXTUREFILTERTYPE texture_filtering{ D3DTEXF_LINEAR };
        AtlasUserOption atlas;
        usize layout_cache_size{ 1024 };
        Eigen::Vector2f faux_italic_angle{ .2094395f, .2094395f };

        bool is_valid() const noexcept {
            return atlas.is_valid()
                   && layout_cache_size > 0
                   && (faux_italic_angle.array().abs() < std::numbers::pi_v<f32> / 2).all();
        }
    };

    export const Config& config() noexcept {
        static auto value{ [] noexcept -> Config {
            std::error_code error;
            if (!std::filesystem::exists(CONFIG_PATH, error)) {
                GM_INFO("Config not found, using the default config.");
                return {};
            }

            Config result;
            try {
                std::ifstream file{ CONFIG_PATH };
                std::string raw{ std::istreambuf_iterator{ file }, {} };
                glz::ex::read<glz::toml::toml_opts{ .error_on_unknown_keys = false }>(result, raw);
            } catch (const std::exception& error) {
                GM_ERROR("{}.", error.what());
                GM_WARN("Failed to read the config, falling back to the default config.");
                return {};
            }

            if (!result.is_valid()) {
                GM_WARN("Invalid config, falling back to the default config.");
                return {};
            }

            return result;
        }() };
        return value;
    }

    export struct SystemInfo {
        std::wstring user_locale;
    };

    export const SystemInfo& system() noexcept {
        static auto value{ [] noexcept -> SystemInfo {
            SystemInfo result;

            std::array<wchar_t, LOCALE_NAME_MAX_LENGTH> raw_locale;
            auto size{ static_cast<usize>(GetUserDefaultLocaleName(raw_locale.data(), raw_locale.size())) };
            if (size == 0) {
                result.user_locale = L"en-US";
                GM_WARN("Failed to get the user default locale, falling back to \"en-US\".");
            } else {
                result.user_locale = { raw_locale.data(), size - 1 };
                GM_INFO("Resolved the user default locale to \"{}\".", to_string(result.user_locale));
            }

            return result;
        }() };
        return value;
    }

    export struct D3dResource {
        IDirect3D8* interface;
        IDirect3DDevice8* device;
    };

    export const D3dResource& d3d() noexcept {
        return *reinterpret_cast<D3dResource*>(0x006886a4);
    }

    // The engine releases resources before detaching DLLs
    export bool is_d3d_active() noexcept {
        return d3d().interface != nullptr;
    }

    export {
        // Latest `IDWriteFactory7` requires Windows 10, Version 1803
        using DwFactory = IDWriteFactory6;
        using DwFontSetBuilder = IDWriteFontSetBuilder2;
        // Later `IDWriteFontSet2` requires Windows 10, Version 1803
        using DwFontSet = IDWriteFontSet1;
        // Latest `IDWriteFontCollection3` requires Windows 10, Version 1803
        using DwFontCollection = IDWriteFontCollection2;
        using DwFontFamily = IDWriteFontFamily2;
        using DwFont = IDWriteFont3;
        using DwFontFace = IDWriteFontFace5;
        using DwFontResource = IDWriteFontResource;
        using DwLocalizedStrings = IDWriteLocalizedStrings;
        using DwGlyphRunAnalysis = IDWriteGlyphRunAnalysis;
        using DwTextRenderer = IDWriteTextRenderer1;
        using DwTextFormat = IDWriteTextFormat3;
        using DwTextLayout = IDWriteTextLayout4;
    }

    export struct DwResource {
        wil::com_ptr<DwFactory> factory;
    };

    export const DwResource& dw() noexcept {
        static auto value{ [] noexcept -> DwResource {
            DwResource result;
            GM_ABORT_IF_FAILED(
                DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(DwFactory), result.factory.put_unknown())
            );
            return result;
        }() };
        return value;
    }

}
