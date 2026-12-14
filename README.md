<h1>GaseousMarble</h1>

Professional, high-performance text rendering for [GameMaker 8.2](https://gm82.cherry-treehouse.com/#News), supporting RTL scripts, vertical writing and multilingual typesetting, with 80+ functions covering layout control, arbitrary affine transformations, and multi-directional gradients. See the [Reference](REFERENCE.md) for more details.

The example project is located at `projects/example.gm82`. You may need to place a [suitable font](https://github.com/adobe-fonts/source-han-serif/releases) named `default.ttf` alongside the built game to display CJK characters correctly.

- `Space`: Next page
- `Shift` + `Space`: Previous page
- Number: Nth page
- `A`: Show / Hide AABB
- `B`: Toggle bold font
- `I`: Toggle italic font
- `V`: Toggle vertical writing

> \[!warning\]
> 
> Minimum system requirement: Windows 10, Version 1709.

### Roadmap

- Support text effects.

### Development

1. `git clone --recurse-submodules https://github.com/mirion-dev/GaseousMarble.git`.
2. Install [DirectX 8.1b SDK](https://archive.org/details/dx81b_sdk) to `third_party/dx8.1b`.
3. Install [DirectX 9.0c SDK](https://archive.org/details/dxsdk_jun10) to `third_party/dx9.0c`.

### Credits

- [GMAPI](https://github.com/snakedeveloper/gmapi) (references their reverse engineering results only)
- [Boost.SmartPtr](https://github.com/boostorg/smart_ptr)
- [Eigen](https://gitlab.com/libeigen/eigen)
- [Glaze](https://github.com/stephenberry/glaze)
- [spdlog](https://github.com/gabime/spdlog)
- [rectpack2D](https://github.com/TeamHypersomnia/rectpack2D)
- [WIL](https://github.com/microsoft/wil)
