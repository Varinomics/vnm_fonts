# vnm_fonts

A collection of font files used by Varinomics applications, with an optional
Qt library for loading them under distinct family names.

## Fonts

| Face | File |
|---|---|
| Roboto Condensed Regular | `RobotoCondensed-Regular.ttf` |
| Roboto Condensed Light | `RobotoCondensed-Light.ttf` |
| Roboto Condensed Bold | `RobotoCondensed-Bold.ttf` |
| Font Awesome 4 | `FontAwesome.otf` |
| Font Awesome 7 Brands | `FontAwesome7Brands-Regular.otf` |
| Font Awesome 7 Free Regular | `FontAwesome7Free-Regular.otf` |
| Font Awesome 7 Free Solid | `FontAwesome7Free-Solid.otf` |
| Noto Sans Regular | `NotoSans-Regular.ttf` |
| Noto Sans Bold | `NotoSans-Bold.ttf` |
| Noto Sans Symbols 2 | `NotoSansSymbols2-Regular.ttf` |
| JuliaMono | `JuliaMono-Regular.ttf` |
| ABeeZee | `ABeeZee-Regular.ttf` |
| Ubuntu Sans Mono derivative vnm | `UbuntuSansMonoDerivativeVnm-Regular.ttf` |
| JetBrains Mono | `JetBrainsMono-Regular.ttf` |
| Fira Code | `FiraCode-Regular.ttf` |

The top-level files in [fonts/](fonts/) are unchanged copies of upstream releases or,
for Ubuntu Sans Mono derivative vnm, the derivative project's build output.
[Third-party notices](THIRD_PARTY_NOTICES.md) describe their sources and
licenses; the [manifests](THIRD_PARTY/) record individual file provenance.

MSDF consumers use the Roboto Condensed copies in `fonts/msdf/`, available as
`:/vnm_fonts/msdf/RobotoCondensed-Regular.ttf` and
`:/vnm_fonts/msdf/RobotoCondensed-Light.ttf` through the Qt resources. These
copies have merged overlapping outlines and no hinting, so distance fields
follow the filled glyph boundary. Normal Qt font registration retains the
hinted originals. To regenerate the MSDF copies, install `fonttools` and
`skia-pathops`, then run `python tools/normalize_msdf_fonts.py`.

## Using the font files

Download or clone this repository and use the TTF or OTF files in `fonts/`:

```sh
git clone https://github.com/Varinomics/vnm_fonts.git
```

Using the files directly requires no Qt or build. CMake projects can add the
source with `add_subdirectory(vnm_fonts)` and locate the fonts through
`VNM_FONTS_DIRECTORY`.

## Qt library

The `vnm::fonts` library embeds the fonts and registers them with Qt.
It isolates their family names from installed fonts to avoid collisions,
without changing the files on disk.

The library requires CMake 3.21 or newer, C++17, and Qt 6.12 or newer with Core
and Gui. Include it as a source subdirectory:

```cmake
add_subdirectory(vnm_fonts)
target_link_libraries(my_app PRIVATE vnm::fonts)
```

Or use an installed package:

```cmake
find_package(vnm_fonts REQUIRED)
target_link_libraries(my_app PRIVATE vnm::fonts)
```

After creating the application's `QGuiApplication`, register fonts on its GUI
thread and use the returned family name:

```cpp
#include <vnm_font_namespace.h>
#include <QDebug>
#include <QFont>

const auto font = vnm_fonts::register_shipped_font(
    vnm_fonts::Shipped_font::ROBOTO_CONDENSED_REGULAR);
if (!font.is_valid()) {
    qWarning().noquote() << font.error;
}
else {
    label->setFont(QFont(font.family));
}
```

Registration errors are reported in `font.error`; failed isolation does not
fall back to an unmarked font. Successful registrations are reused when the
same face is requested again.

Registered family names have a ` (vnm)` suffix, except for the already distinct
`Ubuntu Sans Mono derivative vnm`. Roboto Condensed Regular, Light and Bold share one
family with separate styles, as do Noto Sans Regular and Bold. Font Awesome 7
Free Regular and Solid register as separate families.

`register_shipped_font()` initializes the embedded resources. Applications
reading `:/vnm_fonts/` directly call `vnm_fonts::initialize_resources()` first.
The [public header](src/vnm_font_namespace.h) lists the font IDs and API.
[Building, installing, and packaging](cmake/integration.md) covers the CMake
options for consumers.

## Detached renderers

After creating `QGuiApplication`, `read_shipped_font(Shipped_font)` returns the
same isolated face bytes and family token used by `register_shipped_font()`,
plus MIME type, weight and style read from the face. Call it on the GUI thread.
A browser or another process can load those bytes under the returned family;
it does not need its own font path, name, override or fallback table. The bytes
are prepared in memory through the existing registration policy. Shipped files
and their upstream provenance are unchanged.

The returned `Shipped_font_data` owns a shared byte value. Changing a caller's
copy cannot change a later result. Registration, resource and decoding failures
are reported in `error`; consumers must check `is_valid()` before publishing a
face. Distribution of the embedded originals and their in-memory derivatives
retains the same license and notice obligations below.

## Licenses

The fonts use SIL Open Font License 1.1 or Ubuntu Font Licence 1.0. When
redistributing them, include their license texts and copyright notices from
[LICENSES/](LICENSES/) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
CMake installation includes these texts; see the
[packaging instructions](cmake/integration.md#including-licenses-in-application-packages)
if your application selects CPack components or copies files directly.
