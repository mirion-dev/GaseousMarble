#set quote(block: true)
#show link: set text(fill: blue)

#title[GaseousMarble]

Professional, high-performance text rendering for #link("https://gm82.cherry-treehouse.com/#News")[GameMaker 8.2], supporting RTL scripts, vertical writing and multilingual typesetting, with 80+ functions covering layout control, arbitrary affine transformations, and multi-directional gradients. See the #link("REFERENCE.md")[Reference] for more details.

The example project is located at `projects/example.gm82`. You may need to place a #link("https://github.com/adobe-fonts/source-han-serif/releases")[suitable font] named `default.ttf` alongside the built game to display CJK characters correctly.

- `Space`: Next page
- `Shift` + `Space`: Previous page
- Number: Nth page
- `A`: Show / Hide AABB
- `B`: Toggle bold font
- `I`: Toggle italic font
- `V`: Toggle vertical writing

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
