module;

#include <cassert>
#include <eigen3/Eigen/Core>
#include <wil/com.h>

export module gm.utils;

import std;
import gm.types;

namespace gm {

    export template <std::unsigned_integral R, std::floating_point T>
    R fast_round(T x) noexcept {
        assert(x >= 0);
        return static_cast<R>(x + T{ .5 });
    }

    export template <std::unsigned_integral T, std::floating_point U>
    T fast_lerp(T a, T b, U k) noexcept {
        return gm::fast_round<T>(static_cast<U>(a) + (static_cast<U>(b) - static_cast<U>(a)) * k);
    }

    template <class T>
        requires std::is_arithmetic_v<T>
    constexpr T pow(T x, unsigned n) noexcept {
        T result{ 1 };
        while (n != 0) {
            if (n % 2 == 1) {
                result *= x;
            }
            x *= x;
            n >>= 1;
        }
        return result;
    }

    template <std::floating_point T>
    T mod(T a, T b) noexcept {
        T m{ std::fmod(a, b) };
        return m < 0 ? m + b : m;
    }

    struct Bound {
        int a{};
        int b{};

        constexpr friend bool operator<(Bound left, Bound right) noexcept {
            int max_diff{ std::max(left.a, right.b) - std::max(left.b, right.a) };
            int min_diff{ std::min(left.a, right.b) - std::min(left.b, right.a) };
            return max_diff < 0 || max_diff == 0 && min_diff < 0;
        }
    };

    template <class T>
        requires std::is_arithmetic_v<T>
    constexpr Bound upper_bound() noexcept {
        static constexpr int D{ std::numeric_limits<T>::digits };
        static constexpr int E{ std::numeric_limits<T>::max_exponent };
        return std::integral<T> ? Bound{ D, 0 } : Bound{ E, E - D };
    }

    template <class T>
        requires std::is_arithmetic_v<T>
    constexpr Bound neg_lower_bound() noexcept {
        static constexpr int D{ std::numeric_limits<T>::digits };
        static constexpr int E{ std::numeric_limits<T>::max_exponent };
        return std::unsigned_integral<T> ? Bound{ 0, 0 }
               : std::signed_integral<T> ? Bound{ D, D + 1 }
                                         : Bound{ E - D, E };
    }

    export template <class R, class T>
        requires std::is_arithmetic_v<R> && std::is_arithmetic_v<T>
    R saturating_cast(T num, R neg_overflow, R pos_overflow) noexcept {
        if constexpr (std::floating_point<T>) {
            if (std::isnan(num)) {
                return R{};
            }

            if (std::isinf(num)) {
                return num > T{} ? pos_overflow : neg_overflow;
            }
        }

        if constexpr (neg_lower_bound<T>() < neg_lower_bound<R>()) {
            if (num < static_cast<T>(std::numeric_limits<R>::lowest())) {
                return neg_overflow;
            }
        }

        if constexpr (upper_bound<R>() < upper_bound<T>()) {
            if constexpr (
                std::floating_point<T>
                && std::integral<R>
                && std::numeric_limits<T>::digits < std::numeric_limits<R>::digits
            ) {
                static constexpr T r_max{ gm::pow(T{ 2 }, std::numeric_limits<R>::digits) };
                if (num >= r_max) {
                    return pos_overflow;
                }
            } else {
                if (num > static_cast<T>(std::numeric_limits<R>::max())) {
                    return pos_overflow;
                }
            }
        }

        return static_cast<R>(num);
    }

    export template <class R, class T>
        requires std::is_arithmetic_v<R> && std::is_arithmetic_v<T>
    R saturating_cast(T num, R overflow) noexcept {
        return gm::saturating_cast(num, overflow, overflow);
    }

    export template <class R, class T>
        requires std::is_arithmetic_v<R> && std::is_arithmetic_v<T>
    R saturating_cast(T num) noexcept {
        return gm::saturating_cast(num, std::numeric_limits<R>::lowest(), std::numeric_limits<R>::max());
    }

    export u32 make_rgb(u8 red, u8 green, u8 blue, f32 alpha = 1) noexcept {
        assert(0 <= alpha && alpha <= 1);
        return fast_round<u32>(alpha * 255) << 24 | static_cast<u32>(red) << 16 | static_cast<u32>(green) << 8 | blue;
    }

    export u32 make_hsv(f32 hue, f32 saturation, f32 value, f32 alpha = 1) noexcept {
        assert(0 <= saturation && saturation <= 1 && 0 <= value && value <= 1 && 0 <= alpha && alpha <= 1);

        f32 h{ mod(hue, 360.f) / 60 };
        f32 c{ value * saturation };
        f32 x{ c * (1 - std::abs(mod(h, 2.f) - 1)) };
        f32 m{ value - c };
        f32 r, g, b;
        if (h < 1) {
            std::tie(r, g, b) = std::tuple{ c, x, 0 };
        } else if (h < 2) {
            std::tie(r, g, b) = std::tuple{ x, c, 0 };
        } else if (h < 3) {
            std::tie(r, g, b) = std::tuple{ 0, c, x };
        } else if (h < 4) {
            std::tie(r, g, b) = std::tuple{ 0, x, c };
        } else if (h < 5) {
            std::tie(r, g, b) = std::tuple{ x, 0, c };
        } else {
            std::tie(r, g, b) = std::tuple{ c, 0, x };
        }

        return make_rgb(
            fast_round<u8>((r + m) * 255), fast_round<u8>((g + m) * 255), fast_round<u8>((b + m) * 255), alpha
        );
    }

    export u32 swap_red_blue(u32 color) noexcept {
        return color & 0xff00ff00 | color >> 16 & 0xff | (color & 0xff) << 16;
    }

    export u32 with_opacity(u32 color, f32 opacity) noexcept {
        assert(0 <= opacity && opacity <= 1);
        return color & 0x00ffffff | fast_round<u32>(static_cast<f32>(color >> 24) * opacity) << 24;
    }

    export u32 lerp_color(u32 from, u32 to, f32 factor) noexcept {
        assert(0 <= factor && factor <= 1);
        return fast_lerp(from & 0xff, to & 0xff, factor) | fast_lerp(from >> 8 & 0xff, to >> 8 & 0xff, factor) << 8
               | fast_lerp(from >> 16 & 0xff, to >> 16 & 0xff, factor) << 16
               | fast_lerp(from >> 24, to >> 24, factor) << 24;
    }

    export u32 bilerp_color(u32 tl, u32 tr, u32 bl, u32 br, f32 factor_x, f32 factor_y) noexcept {
        assert(0 <= factor_x && factor_x <= 1 && 0 <= factor_y && factor_y <= 1);
        return lerp_color(lerp_color(tl, tr, factor_x), lerp_color(bl, br, factor_x), factor_y);
    }

    export std::string to_string(std::wstring_view str) {
        std::u8string str_u8{ std::filesystem::path{ str }.u8string() };
        return { reinterpret_cast<char*>(str_u8.data()), str_u8.size() };
    }

    export std::wstring to_wstring(std::string_view str) {
        std::u8string str_u8{ str.begin(), str.end() };
        return std::filesystem::path{ str_u8 }.wstring();
    }

    export HRESULT win32_bool_to_hr(BOOL value) noexcept {
        return value ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    }

    export std::string filename(std::string_view path) noexcept {
        usize pos{ path.find_last_of("/\\") };
        return std::string{ pos == -1 ? path : path.substr(pos + 1) };
    }

    export template <class T, auto Deleter, T Null = {}>
    using Handle = wil::unique_any<T, decltype(Deleter), Deleter, wil::details::pointer_access_all, T, T, Null>;

    export struct FromValue {
        explicit FromValue() noexcept = default;
    };

    export constexpr FromValue from_value;

    export template <std::unsigned_integral T, int... Sizes>
        requires(std::numeric_limits<T>::digits == (... + Sizes) && (... && (Sizes > 0)))
    class Packed {
        static constexpr usize N{ sizeof...(Sizes) };
        static constexpr auto OFFSETS{ [] noexcept {
            int sum{};
            return std::array{ std::exchange(sum, sum + Sizes)... };
        }() };
        static constexpr auto MASKS{ [] noexcept {
            usize i{};
            return std::array{
                static_cast<T>(static_cast<T>(-1) >> (std::numeric_limits<T>::digits - Sizes) << OFFSETS[i++])...
            };
        }() };

    public:
        class Ref {
            friend Packed;

            T& _value;
            usize _index;

            Ref(T& value, usize index) noexcept
                : _value{ value }, _index{ index } {}

        public:
            Ref(const Ref& value) noexcept = default;

            Ref& operator=(Ref value) noexcept {
                return *this = static_cast<T>(value);
            }

            Ref& operator=(T value) noexcept {
                _value = _value & ~MASKS[_index] | value << OFFSETS[_index] & MASKS[_index];
                return *this;
            }

            operator T() const noexcept {
                return (_value & MASKS[_index]) >> OFFSETS[_index];
            }
        };

    private:
        T _value{};

    public:
        template <std::convertible_to<T>... Args>
            requires(sizeof...(Args) <= N)
        explicit(sizeof...(Args) == 1) Packed(Args&&... args) noexcept {
            usize i{};
            (..., (_value |= static_cast<T>(std::forward<Args>(args)) << OFFSETS[i] & MASKS[i], ++i));
        }

        Packed(FromValue, T value) noexcept
            : _value{ value } {}

        Ref operator[](usize index) noexcept {
            assert(index < N);
            return { _value, index };
        }

        T operator[](usize index) const noexcept {
            assert(index < N);
            return (_value & MASKS[index]) >> OFFSETS[index];
        }

        friend bool operator==(const Packed&, const Packed&) noexcept = default;

        template <class Self>
        auto& value(this Self& self) noexcept {
            return self._value;
        }

        int offset(usize index) const noexcept {
            assert(index < N);
            return OFFSETS[index];
        }

        T mask(usize index) const noexcept {
            assert(index < N);
            return MASKS[index];
        }
    };

    export struct Hash {
        template <class T>
        usize operator()(const T& value) const noexcept {
            return std::hash<T>{}(value);
        }
    };

    export template <class H, class... Args>
    usize hash_combine(H&& hash, Args&&... values) noexcept {
        usize result{};
        (...,
         (result ^= std::forward<H>(hash)(std::forward<Args>(values)) + 0x9e3779b9 + (result << 6) + (result >> 2)));
        return result;
    }

}

template <class T>
struct std::hash<Eigen::Vector2<T>> {
    gm::usize operator()(const Eigen::Vector2<T>& value) const noexcept {
        return gm::hash_combine(gm::Hash{}, value.x(), value.y());
    }
};

template <class T>
struct std::hash<wil::com_ptr<T>> {
    gm::usize operator()(const wil::com_ptr<T>& value) const noexcept {
        return gm::Hash{}(value.get());
    }
};

template <class T, int... Sizes>
struct std::hash<gm::Packed<T, Sizes...>> {
    gm::usize operator()(const gm::Packed<T, Sizes...>& value) const noexcept {
        return gm::Hash{}(value.value());
    }
};
