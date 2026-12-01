#include <doctest/doctest.h>

import std;
import gm.types;
import gm.utils;

using namespace gm;

template <class R, class T>
    requires std::is_arithmetic_v<R> && std::is_arithmetic_v<T>
R static_cast_check(T num) noexcept {
    return gm::saturating_cast<R>(num) == static_cast<R>(num);
}

template <std::floating_point T>
bool is_equal(T num1, T num2) noexcept {
    return std::abs(num1 - num2)
           < std::numeric_limits<T>::epsilon() * 8 * std::max({ std::abs(num1), std::abs(num2), T{ 1 } });
}

template <class T, int... Sizes>
concept packable = requires { typename Packed<T, Sizes...>; };

TEST_SUITE("gm2") {
    TEST_CASE("utils") {
        SUBCASE("saturating_cast") {
            static constexpr i32 i32_max{ std::numeric_limits<i32>::max() };
            static constexpr i32 i32_min{ std::numeric_limits<i32>::lowest() };
            static constexpr u32 u32_max{ std::numeric_limits<u32>::max() };
            static constexpr i64 i64_max{ std::numeric_limits<i64>::max() };
            static constexpr i64 i64_min{ std::numeric_limits<i64>::lowest() };
            static constexpr f32 f32_max{ std::numeric_limits<f32>::max() };
            static constexpr f32 f32_min{ std::numeric_limits<f32>::lowest() };
            static constexpr f64 f64_max{ std::numeric_limits<f64>::max() };
            static constexpr f64 f64_min{ std::numeric_limits<f64>::lowest() };

            CHECK(static_cast_check<i32>(i32{}));
            CHECK(static_cast_check<i32>(i32{ 1 }));
            CHECK(static_cast_check<i32>(i32{ -1 }));
            CHECK(static_cast_check<i32>(i32_max));
            CHECK(static_cast_check<i32>(i32_min));

            CHECK(static_cast_check<i64>(i32{}));
            CHECK(static_cast_check<i64>(i32{ 1 }));
            CHECK(static_cast_check<i64>(i32{ -1 }));
            CHECK(static_cast_check<i64>(i32_max));
            CHECK(static_cast_check<i64>(i32_min));

            CHECK(static_cast_check<i32>(i64{}));
            CHECK(static_cast_check<i32>(i64{ 1 }));
            CHECK(static_cast_check<i32>(i64{ -1 }));
            CHECK(static_cast_check<i32>(i64{ i32_max }));
            CHECK(static_cast_check<i32>(i64{ i32_min }));
            CHECK(saturating_cast<i32>(i64{ i32_max } + 1) == i32_max);
            CHECK(saturating_cast<i32>(i64{ i32_min } - 1) == i32_min);
            CHECK(saturating_cast<i32>(i64_max) == i32_max);
            CHECK(saturating_cast<i32>(i64_min) == i32_min);

            CHECK(static_cast_check<u32>(i32{}));
            CHECK(static_cast_check<u32>(i32{ 1 }));
            CHECK(saturating_cast<u32>(i32{ -1 }) == 0);
            CHECK(static_cast_check<u32>(i32_max));
            CHECK(saturating_cast<u32>(i32_min) == 0);

            CHECK(static_cast_check<i32>(u32{}));
            CHECK(static_cast_check<i32>(u32{ 1 }));
            CHECK(static_cast_check<i32>(u32{ i32_max }));
            CHECK(saturating_cast<i32>(static_cast<u32>(i32_max) + 1) == i32_max);
            CHECK(saturating_cast<i32>(u32_max) == i32_max);

            CHECK(static_cast_check<f64>(f32{}));
            CHECK(static_cast_check<f64>(f32{ 1 }));
            CHECK(static_cast_check<f64>(f32{ -1 }));
            CHECK(static_cast_check<f64>(f32_max));
            CHECK(static_cast_check<f64>(f32_min));
            CHECK(saturating_cast<f64>(std::numeric_limits<f32>::quiet_NaN()) == 0);
            CHECK(saturating_cast<f64>(std::numeric_limits<f32>::infinity()) == f64_max);
            CHECK(saturating_cast<f64>(-std::numeric_limits<f32>::infinity()) == f64_min);

            CHECK(static_cast_check<f32>(f64{}));
            CHECK(static_cast_check<f32>(f64{ 1 }));
            CHECK(static_cast_check<f32>(f64{ -1 }));
            CHECK(static_cast_check<f32>(f64{ f32_max }));
            CHECK(static_cast_check<f32>(f64{ f32_min }));
            CHECK(saturating_cast<f32>(std::nextafter(f64{ f32_max }, f64_max)) == f32_max);
            CHECK(saturating_cast<f32>(std::nextafter(f64{ f32_min }, f64_min)) == f32_min);
            CHECK(saturating_cast<f32>(f64_max) == f32_max);
            CHECK(saturating_cast<f32>(f64_min) == f32_min);
            CHECK(saturating_cast<f32>(std::numeric_limits<f64>::quiet_NaN()) == 0);
            CHECK(saturating_cast<f32>(std::numeric_limits<f64>::infinity()) == f32_max);
            CHECK(saturating_cast<f32>(-std::numeric_limits<f64>::infinity()) == f32_min);

            CHECK(static_cast_check<f32>(i32{}));
            CHECK(static_cast_check<f32>(i32{ 1 }));
            CHECK(static_cast_check<f32>(i32{ -1 }));
            CHECK(static_cast_check<f32>(i32_max));
            CHECK(static_cast_check<f32>(i32_min));

            CHECK(static_cast_check<i32>(f32{}));
            CHECK(static_cast_check<i32>(f32{ 1 }));
            CHECK(static_cast_check<i32>(f32{ -1 }));
            CHECK(static_cast_check<i32>(std::nextafter(static_cast<f32>(i32_max), f32_min)));
            CHECK(static_cast_check<i32>(f32{ i32_min }));
            CHECK(saturating_cast<i32>(static_cast<f32>(i32_max)) == i32_max);
            CHECK(saturating_cast<i32>(std::nextafter(f32{ i32_min }, f32_min)) == i32_min);
            CHECK(saturating_cast<i32>(f32_max) == i32_max);
            CHECK(saturating_cast<i32>(f32_min) == i32_min);
            CHECK(saturating_cast<i32>(std::numeric_limits<f32>::quiet_NaN()) == 0);
            CHECK(saturating_cast<i32>(std::numeric_limits<f32>::infinity()) == i32_max);
            CHECK(saturating_cast<i32>(-std::numeric_limits<f32>::infinity()) == i32_min);
        }

        SUBCASE("deg_to_rad") {
            CHECK(is_equal(deg_to_rad(0.), 0.));
            CHECK(is_equal(deg_to_rad(180.), std::numbers::pi));
            CHECK(is_equal(deg_to_rad(-180.), -std::numbers::pi));
        }

        SUBCASE("rad_to_deg") {
            CHECK(is_equal(rad_to_deg(0.), 0.));
            CHECK(is_equal(rad_to_deg(std::numbers::pi), 180.));
            CHECK(is_equal(rad_to_deg(-std::numbers::pi), -180.));
        }

        SUBCASE("make_rgb") {
            CHECK(make_rgb(0, 0, 0) == 0xff000000);
            CHECK(make_rgb(255, 255, 255) == 0xffffffff);
            CHECK(make_rgb(255, 0, 0) == 0xffff0000);
            CHECK(make_rgb(0, 255, 0) == 0xff00ff00);
            CHECK(make_rgb(0, 0, 255) == 0xff0000ff);
            CHECK(make_rgb(0x12, 0x34, 0x56) == 0xff123456);
            CHECK(make_rgb(0x12, 0x34, 0x56, 0) == 0x00123456);
            CHECK(make_rgb(0x12, 0x34, 0x56, .5) == 0x80123456);
            CHECK(make_rgb(0x12, 0x34, 0x56, 1) == 0xff123456);
            CHECK(make_rgb(0, 0, 0, 0) == 0x00000000);
        }

        SUBCASE("make_hsv") {
            CHECK(make_hsv(0, 0, 0) == 0xff000000);
            CHECK(make_hsv(0, 0, .5) == 0xff808080);
            CHECK(make_hsv(0, 0, 1) == 0xffffffff);
            CHECK(make_hsv(0, 1, 0) == 0xff000000);
            CHECK(make_hsv(0, 1, .5) == 0xff800000);
            CHECK(make_hsv(0, 1, 1) == 0xffff0000);
            CHECK(make_hsv(60, 1, 1) == 0xffffff00);
            CHECK(make_hsv(120, 1, 1) == 0xff00ff00);
            CHECK(make_hsv(180, 1, 1) == 0xff00ffff);
            CHECK(make_hsv(240, 1, 1) == 0xff0000ff);
            CHECK(make_hsv(300, 1, 1) == 0xffff00ff);
            CHECK(make_hsv(360, 1, 1) == 0xffff0000);
            CHECK(make_hsv(420, 1, 1) == 0xffffff00);
            CHECK(make_hsv(210, .793f, .337f) == 0xff123456);
            CHECK(make_hsv(210, .793f, .337f, .5) == 0x80123456);
            CHECK(make_hsv(0, 0, 0, 0) == 0x00000000);
        }

        SUBCASE("swap_red_blue") {
            CHECK(swap_red_blue(0) == 0);
            CHECK(swap_red_blue(0x12345678) == 0x12785634);
            CHECK(swap_red_blue(0x12785634) == 0x12345678);
        }

        SUBCASE("with_opacity") {
            CHECK(with_opacity(0x00112233, 0) == 0x00112233);
            CHECK(with_opacity(0x00112233, 1) == 0x00112233);
            CHECK(with_opacity(0xff112233, 0) == 0x00112233);
            CHECK(with_opacity(0xff112233, 1) == 0xff112233);
            CHECK(with_opacity(0xff112233, .5) == 0x80112233);
            CHECK(with_opacity(0x80112233, 1) == 0x80112233);
            CHECK(with_opacity(0x80112233, .5) == 0x40112233);
            CHECK(with_opacity(0xffffffff, .25) == 0x40ffffff);
        }

        SUBCASE("lerp_color") {
            CHECK(lerp_color(0x00000000, 0xffffffff, 0) == 0x00000000);
            CHECK(lerp_color(0x00000000, 0xffffffff, 1) == 0xffffffff);
            CHECK(lerp_color(0x11223344, 0x55667788, .25) == 0x22334455);
        }

        SUBCASE("bilerp_color") {
            CHECK(bilerp_color(0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff, 0, 0) == 0xff000000);
            CHECK(bilerp_color(0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff, 1, 0) == 0x00ff0000);
            CHECK(bilerp_color(0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff, 0, 1) == 0x0000ff00);
            CHECK(bilerp_color(0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff, 1, 1) == 0x000000ff);
            CHECK(bilerp_color(0x00000000, 0x00ff0000, 0x0000ff00, 0x000000ff, .25, .25) == 0x00303010);
        }

        SUBCASE("filename") {
            CHECK(filename("") == "");
            CHECK(filename("file.txt") == "file.txt");
            CHECK(filename("C:/path/to/file.txt") == "file.txt");
            CHECK(filename("C:\\path\\to\\file.txt") == "file.txt");
            CHECK(filename(std::source_location::current().file_name()) == "utils.cpp");
        }

        SUBCASE("Packed") {
            using PackedU8 = Packed<u8, 2, 2, 4>;
            using PackedU16 = Packed<u16, 10, 2, 4>;

            CHECK(packable<u8, 8>);
            CHECK(packable<u8, 2, 2, 4>);
            CHECK(packable<u16, 10, 2, 4>);
            CHECK(packable<u32, 32>);
            CHECK(packable<u64, 1, 31, 32>);
            CHECK(!packable<i8, 8>);
            CHECK(!packable<f32, 32>);
            CHECK(!packable<u8, 7>);
            CHECK(!packable<u8, 9>);
            CHECK(!packable<u8, 4, 4, 0>);
            CHECK(!packable<u8, 10, -2>);

            CHECK(std::constructible_from<PackedU8>);
            CHECK(std::constructible_from<PackedU8, u8>);
            CHECK(!std::convertible_to<u8, PackedU8>);
            CHECK(std::constructible_from<PackedU8, u8, u8>);
            CHECK(std::constructible_from<PackedU8, u8, u8, u8>);
            CHECK(!std::constructible_from<PackedU8, u8, u8, u8, u8>);

            PackedU8 arg0;
            CHECK(std::same_as<decltype(arg0.value()), u8&>);
            CHECK(arg0.offset(0) == 0);
            CHECK(arg0.offset(1) == 2);
            CHECK(arg0.offset(2) == 4);
            CHECK(arg0.mask(0) == 0x03);
            CHECK(arg0.mask(1) == 0x0c);
            CHECK(arg0.mask(2) == 0xf0);
            CHECK(arg0.value() == 0);
            CHECK(arg0[0] == 0);
            CHECK(arg0[1] == 0);
            CHECK(arg0[2] == 0);

            PackedU8 arg1{ 3 };
            CHECK(arg1.value() == 0x03);
            CHECK(arg1[0] == 3);
            CHECK(arg1[1] == 0);
            CHECK(arg1[2] == 0);

            PackedU8 arg2{ 1, 2 };
            CHECK(arg2.value() == 0x09);
            CHECK(arg2[0] == 1);
            CHECK(arg2[1] == 2);
            CHECK(arg2[2] == 0);

            PackedU8 arg3{ 1, 2, 10 };
            CHECK(arg3.value() == 0xa9);
            CHECK(arg3[0] == 1);
            CHECK(arg3[1] == 2);
            CHECK(arg3[2] == 10);

            PackedU8 masked{ 0xff, 0, 0xff };
            CHECK(masked.value() == 0xf3);
            CHECK(masked[0] == 3);
            CHECK(masked[1] == 0);
            CHECK(masked[2] == 15);

            PackedU8 raw{ from_value, 0xa9 };
            CHECK(raw.value() == 0xa9);
            CHECK(raw[0] == 1);
            CHECK(raw[1] == 2);
            CHECK(raw[2] == 10);
            CHECK(raw == arg3);
            CHECK(raw != arg2);

            {
                PackedU8 packed{ 1, 2, 10 };
                packed[1] = 3;
                CHECK(packed.value() == 0xad);
                CHECK(packed[0] == 1);
                CHECK(packed[1] == 3);
                CHECK(packed[2] == 10);
            }

            {
                PackedU8 packed{ 1, 0, 10 };
                packed[1] = 0xff;
                CHECK(packed.value() == 0xad);
                CHECK(packed[0] == 1);
                CHECK(packed[1] == 3);
                CHECK(packed[2] == 10);
            }

            {
                PackedU8 packed{ 1, 2, 10 };
                packed[0] = packed[2] = 14;
                CHECK(packed.value() == 0xea);
                CHECK(packed[0] == 2);
                CHECK(packed[1] == 2);
                CHECK(packed[2] == 14);
            }

            {
                PackedU8 packed{ 1, 2, 10 };
                packed[1] = packed[1];
                CHECK(packed.value() == 0xa9);
                CHECK(packed[0] == 1);
                CHECK(packed[1] == 2);
                CHECK(packed[2] == 10);
            }

            {
                PackedU8 packed{ 1, 2, 10 };
                packed.value() = 0x96;
                CHECK(packed[0] == 2);
                CHECK(packed[1] == 1);
                CHECK(packed[2] == 9);
            }

            const PackedU16 const_packed{ 400, 2, 5 };
            CHECK(std::same_as<decltype(const_packed.value()), const u16&>);
            CHECK(const_packed.offset(0) == 0);
            CHECK(const_packed.offset(1) == 10);
            CHECK(const_packed.offset(2) == 12);
            CHECK(const_packed.mask(0) == 0x03ff);
            CHECK(const_packed.mask(1) == 0x0c00);
            CHECK(const_packed.mask(2) == 0xf000);
            CHECK(const_packed.value() == 0x5990);
            CHECK(const_packed[0] == 400);
            CHECK(const_packed[1] == 2);
            CHECK(const_packed[2] == 5);
        }
    }
}
