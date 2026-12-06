module;

#include "log.h"

#include <dwrite_3.h>
#include <spdlog/spdlog.h>
#include <wil/com.h>

export module gm.font;

import std;
import gm.log;
import gm.types;
import gm.utils;
import gm.env;
import gm.glyph;

namespace gm {

    export struct FontDesc {
        using Properties = Packed<u32, 12, 4, 4, 12>;

        wil::com_ptr<env::DwFontCollection> collection;
        std::wstring name;
        f32 size{};
        Properties properties{ DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL };
        std::wstring locale{ L"en-US" };
        DWRITE_FONT_SIMULATIONS simulations{};

    private:
        static DWRITE_FONT_SIMULATIONS
        _get_simulations(const wil::com_ptr<env::DwFontFamily>& family, const Properties properties) {
            wil::com_ptr<IDWriteFont> font_base;
            GM_THROW_IF_FAILED(family->GetFirstMatchingFont(
                static_cast<DWRITE_FONT_WEIGHT>(properties[0]),
                static_cast<DWRITE_FONT_STRETCH>(properties[2]),
                static_cast<DWRITE_FONT_STYLE>(properties[1]),
                &font_base
            ));
            wil::com_ptr font{ font_base.query<env::DwFont>() };
            return font->GetSimulations();
        }

    public:
        static FontDesc from(std::wstring_view path, f32 size, Properties properties, std::wstring_view locale) {
            wil::com_ptr<env::DwFontSetBuilder> builder;
            GM_THROW_IF_FAILED(env::dw().factory->CreateFontSetBuilder(&builder));

            auto abs_path{ std::filesystem::absolute(path) };
            wil::com_ptr<IDWriteFontSet> set_base;
            GM_THROW_IF_FAILED(builder->AddFontFile(abs_path.c_str()));
            GM_THROW_IF_FAILED(builder->CreateFontSet(&set_base));
            wil::com_ptr set{ set_base.query<env::DwFontSet>() };

            wil::com_ptr<env::DwFontCollection> collection;
            GM_THROW_IF_FAILED(
                env::dw().factory->CreateFontCollectionFromFontSet(
                    set.get(), DWRITE_FONT_FAMILY_MODEL_WEIGHT_STRETCH_STYLE, &collection
                )
            );

            wil::com_ptr<env::DwFontFamily> family;
            GM_THROW_IF_FAILED(collection->GetFontFamily(0, &family));

            wil::com_ptr<env::DwLocalizedStrings> names;
            GM_THROW_IF_FAILED(family->GetFamilyNames(&names));

            u32 name_size;
            GM_THROW_IF_FAILED(names->GetStringLength(0, &name_size));

            std::wstring name(name_size + 1, '\0');
            GM_THROW_IF_FAILED(names->GetString(0, name.data(), name.size()));
            name.pop_back();

            return { collection, std::move(name),        size,
                     properties, std::wstring{ locale }, _get_simulations(family, properties) };
        }

        static FontDesc from_system(std::wstring_view name, f32 size, Properties properties, std::wstring_view locale) {
            wil::com_ptr<IDWriteFontCollection> collection_base;
            GM_THROW_IF_FAILED(env::dw().factory->GetSystemFontCollection(&collection_base));
            wil::com_ptr collection{ collection_base.query<env::DwFontCollection>() };

            std::wstring name_str{ name };
            u32 index;
            BOOL exists;
            GM_THROW_IF_FAILED(collection->FindFamilyName(name_str.data(), &index, &exists));
            if (!exists) {
                throw std::runtime_error{ "Font name not found" };
            }

            wil::com_ptr<env::DwFontFamily> family;
            GM_THROW_IF_FAILED(collection->GetFontFamily(index, &family));

            return { collection, std::move(name_str),    size,
                     properties, std::wstring{ locale }, _get_simulations(family, properties) };
        }

        DWRITE_FONT_WEIGHT weight() const noexcept {
            return static_cast<DWRITE_FONT_WEIGHT>(properties[0]);
        }

        DWRITE_FONT_STYLE style() const noexcept {
            return static_cast<DWRITE_FONT_STYLE>(properties[1]);
        }

        DWRITE_FONT_STRETCH stretch() const noexcept {
            return static_cast<DWRITE_FONT_STRETCH>(properties[2]);
        }

        bool is_valid() const noexcept {
            return properties[3] == 0
                   && weight() >= 1
                   && weight() <= 999
                   && stretch() >= 1
                   && stretch() <= 9
                   && size > 0;
        }
    };

    export struct Font {
        FontDesc desc;
        GlyphAtlas atlas;
    };

    export class FontManager {
        static inline usize _next_id{};

        std::unordered_map<usize, Font> _data;

    public:
        FontManager() noexcept = default;
        FontManager(FontManager&&) noexcept = default;
        FontManager& operator=(FontManager&&) noexcept = default;

        template <class... Args>
        usize insert(Args&&... args) noexcept {
            return _data.try_emplace(_next_id++, std::forward<Args>(args)...).first->first;
        }

        bool erase(usize id) noexcept {
            return _data.erase(id);
        }

        Font* get(usize id) noexcept {
            auto iter{ _data.find(id) };
            return iter == _data.end() ? nullptr : &iter->second;
        }

        const Font* get(usize id) const noexcept {
            auto iter{ _data.find(id) };
            return iter == _data.end() ? nullptr : &iter->second;
        }
    };

}
