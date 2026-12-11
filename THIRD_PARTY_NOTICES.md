# Third-Party Notices

The fonts in `fonts/` are redistributed unchanged from the upstream releases or
derivative builds identified in `THIRD_PARTY/*.toml`. The manifests record their
sources, licenses, file digests, and sizes.

The Qt library adjusts family names in memory to distinguish fonts from
installed families. Shipped files and their embedded copyright and license
records remain unchanged. Ubuntu Sans Mono derivative vnm retains its published
family name because it is already derivative-specific.

| Upstream family | File | Upstream project |
|---|---|---|
| Roboto Condensed | `RobotoCondensed-Regular.ttf` | Google Fonts |
| Roboto Condensed Light | `RobotoCondensed-Light.ttf` | Google Fonts |
| Roboto Condensed | `RobotoCondensed-Bold.ttf` | Google Fonts |
| FontAwesome | `FontAwesome.otf` | Font Awesome 4.7.0 |
| Font Awesome 7 Brands | `FontAwesome7Brands-Regular.otf` | Font Awesome 7.3.1 |
| Font Awesome 7 Free | `FontAwesome7Free-Regular.otf` | Font Awesome 7.3.1 |
| Font Awesome 7 Free Solid | `FontAwesome7Free-Solid.otf` | Font Awesome 7.3.1 |
| Noto Sans | `NotoSans-Regular.ttf` | Noto |
| Noto Sans | `NotoSans-Bold.ttf` | Noto |
| Noto Sans Symbols 2 | `NotoSansSymbols2-Regular.ttf` | Noto |
| JuliaMono | `JuliaMono-Regular.ttf` | JuliaMono |
| ABeeZee | `ABeeZee-Regular.ttf` | ABeeZee |
| Ubuntu Sans Mono derivative vnm | `UbuntuSansMonoDerivativeVnm-Regular.ttf` | Varinomics derivative |

## Roboto Condensed

Shipped files:

- `fonts/RobotoCondensed-Regular.ttf`
- `fonts/RobotoCondensed-Light.ttf`
- `fonts/RobotoCondensed-Bold.ttf`
- `fonts/msdf/RobotoCondensed-Regular.ttf`
- `fonts/msdf/RobotoCondensed-Light.ttf`

The top-level files are Roboto Condensed version 3.016 (2026), the release's
static hinted Regular, Light and Bold instances. The `msdf/` copies are Varinomics
derivatives for distance-field rendering: overlapping contours are merged
using their nonzero fill rule and hinting is removed. Names, character mapping,
advances, line metrics and layout tables are preserved. The original hinted
files remain the inputs to ordinary Qt font registration.

License: SIL Open Font License 1.1.
Local license text: `LICENSES/RobotoCondensed-OFL-1.1.txt`.

Copyright notice carried in the fonts and license:

- Copyright 2011 The Roboto Project Authors (https://github.com/googlefonts/roboto-classic)

Source:

- https://github.com/googlefonts/roboto-3-classic
- Revision 5166f3d07889bf7d3732fb72e09623d7e52f862b
- https://github.com/googlefonts/roboto-3-classic/releases/download/v3.016/Roboto_v3.016.zip
- Archive paths: `hinted/static/RobotoCondensed-Regular.ttf`,
  `hinted/static/RobotoCondensed-Light.ttf` and `hinted/static/RobotoCondensed-Bold.ttf`
- https://raw.githubusercontent.com/googlefonts/roboto-3-classic/5166f3d07889bf7d3732fb72e09623d7e52f862b/OFL.txt

Details in `THIRD_PARTY/roboto_condensed_fonts.toml`.

## Font Awesome 4.7.0

Shipped file:

- `fonts/FontAwesome.otf`

License: SIL Open Font License 1.1, declared in the project's `README.md` at the
pinned revision. The 4.7.0 tree ships no licence file of its own, so the
unmodified SIL OFL 1.1 text is carried in its place.
Local license text: `LICENSES/OFL-1.1.txt`.

Copyright notice carried in the font:

- Copyright Dave Gandy 2016. All rights reserved.

Source:

- https://github.com/FortAwesome/Font-Awesome
- Revision a8386aae19e200ddb0f6845b5feeee5eb7013687
- https://raw.githubusercontent.com/FortAwesome/Font-Awesome/a8386aae19e200ddb0f6845b5feeee5eb7013687/fonts/FontAwesome.otf
- http://scripts.sil.org/OFL

Details in `THIRD_PARTY/font_awesome_4_font.toml`.

## Font Awesome 7.3.1

Shipped files:

- `fonts/FontAwesome7Brands-Regular.otf`
- `fonts/FontAwesome7Free-Regular.otf`
- `fonts/FontAwesome7Free-Solid.otf`

License: SIL Open Font License 1.1.
Local license text: `LICENSES/FontAwesome-7.3.1-OFL-1.1.txt`, the release's own
licence file.

Copyright notice carried in the fonts:

- Copyright (c) Font Awesome. The release's licence file states the notice as
  `Copyright (c) 2026 Fonticons, Inc. (https://fontawesome.com)`.

Upstream files the Solid face under the typographic family
`Font Awesome 7 Free`, the same family as the Regular face, which puts two
different icon sets in one family entry. The manifest carries a family override
that the load-time patch applies so the two register as separate families. The
shipped files themselves are unmodified.

Source:

- https://github.com/FortAwesome/Font-Awesome
- Revision 14c65a3747d0f3b751f15831fc719236aea8729d
- https://github.com/FortAwesome/Font-Awesome/releases/download/7.3.1/fontawesome-free-7.3.1-desktop.zip
- https://fontawesome.com/license/free

Details in `THIRD_PARTY/font_awesome_7_fonts.toml`.

## Noto Sans

Shipped files:

- `fonts/NotoSans-Regular.ttf`
- `fonts/NotoSans-Bold.ttf`

These are the unchanged hinted static Noto Sans 2.004 faces. They match the
native Linux Explorer reference, including its Regular text and the Bold face
selected for its DemiBold headings. Both register under the same isolated
family token; the name-table isolation preserves outlines, metrics, layout and
hinting.

License: SIL Open Font License 1.1.
Local license text: `LICENSES/NotoSans-OFL-1.1.txt`, copied unchanged from the
upstream repository at the source revision.

Copyright notice carried in the fonts:

- Copyright 2015 Google LLC. All Rights Reserved.

The upstream license text additionally carries:

- Copyright 2018 The Noto Project Authors (github.com/googlei18n/noto-fonts)

Source:

- https://github.com/notofonts/noto-fonts
- Revision c58682b28b18fd5d3755f4371635f862870c1531
- https://raw.githubusercontent.com/notofonts/noto-fonts/c58682b28b18fd5d3755f4371635f862870c1531/hinted/ttf/NotoSans/NotoSans-Regular.ttf
- https://raw.githubusercontent.com/notofonts/noto-fonts/c58682b28b18fd5d3755f4371635f862870c1531/hinted/ttf/NotoSans/NotoSans-Bold.ttf
- https://raw.githubusercontent.com/notofonts/noto-fonts/c58682b28b18fd5d3755f4371635f862870c1531/LICENSE

Details in `THIRD_PARTY/noto_sans_fonts.toml`.

## Noto Sans Symbols 2

Shipped file:

- `fonts/NotoSansSymbols2-Regular.ttf`, version 2.008.

License: SIL Open Font License 1.1.
Local license text: `LICENSES/NotoSansSymbols2-OFL-1.1.txt`, the family's own
OFL.

Copyright notice carried in the font:

- Copyright 2022 The Noto Project Authors (https://github.com/notofonts/symbols)

Source:

- https://github.com/notofonts/symbols
- https://fonts.gstatic.com/s/notosanssymbols2/v25/I_uyMoGduATTei9eI8daxVHDyfisHr71ypPqfX71-AI.ttf
- https://openfontlicense.org

The bytes are a Google Fonts CDN build rather than a checked-in artifact.
`THIRD_PARTY/noto_sans_symbols_2_font.toml` records the CDN URL, how it was
found, the google/fonts revision the build was compiled from, and the candidates
that were ruled out.

## JuliaMono

Shipped file:

- `fonts/JuliaMono-Regular.ttf`, v0.63.2.

License: SIL Open Font License 1.1.
Local license text: `LICENSES/JuliaMono-OFL-1.1.txt`.

Copyright notice carried in the font:

- Copyright 2020 - 2026 The JuliaMono Project Authors
  (https://github.com/cormullion/juliamono)

Source:

- https://github.com/cormullion/juliamono
- Revision 0dfc749503778730d6af79183a17fcde668ae626
- https://raw.githubusercontent.com/cormullion/juliamono/0dfc749503778730d6af79183a17fcde668ae626/JuliaMono-Regular.ttf
- http://scripts.sil.org/OFL

Details in `THIRD_PARTY/juliamono_font.toml`.

## ABeeZee

Shipped file:

- `fonts/ABeeZee-Regular.ttf`, version 1.003.

License: SIL Open Font License 1.1.
Local license text: `LICENSES/ABeeZee-OFL-1.1.txt`.

Copyright notice carried in the font:

- Copyright 2011 The ABeeZee Project Authors
  (https://github.com/googlefonts/abeezee) with Reserved Font Name ABeeZee

Source:

- https://github.com/google/fonts
- Revision a8bc01c6dcb2933dca0f37180df6c516e226b346
- https://raw.githubusercontent.com/google/fonts/a8bc01c6dcb2933dca0f37180df6c516e226b346/ofl/abeezee/ABeeZee-Regular.ttf
- https://scripts.sil.org/OFL

Details in `THIRD_PARTY/abeezee_font.toml`.

## Ubuntu Sans Mono derivative vnm

Shipped file:

- `fonts/UbuntuSansMonoDerivativeVnm-Regular.ttf`, version 1.106, derivative version 0.1.5.

The typeface is a Varinomics derivative of Canonical's Ubuntu Sans Mono v1.100
and Chris Wendt's Ubuntu Mono - Bront. The byte-verbatim file includes the
terminal and keyboard symbols added by the derivative project, including the
directional arrows and Powerline symbols. The original procedural activity
symbols U+2722, U+2733, U+2736, U+273B and U+273D use a 560-unit character
advance with ink contained inside one cell. U+21E7 retains its hollow Shift
arrow. Existing glyph outlines, character advances and line metrics match the
preceding shipped 0.1.4 output.
All Braille patterns U+2800-U+28FF use
a 280-unit horizontal dot pitch across adjacent character cells and a 300-unit
vertical pitch across adjacent lines at the unchanged nominal 1200-unit line
height. The original dot outlines, vertical center and nonblank character
advances are retained. Blank Braille U+2800 uses the same character advance as
the other patterns. Application-added line spacing and pixel snapping can alter
the rendered spacing.

License: Ubuntu Font Licence 1.0.
Local license text: `LICENSES/Ubuntu-Font-Licence-1.0.txt`.

Copyright notice carried in the font:

- Copyright 2011, 2022, 2023 Canonical Ltd. Licensed under the Ubuntu Font Licence 1.0. Bront modifications by Chris Wendt; vnm derivative 2026.

Source and provenance:

- https://github.com/Varinomics/ubuntu-sans-mono-derivative-vnm
- Locally built from derivative builder version 0.1.5; no published release artifact.
- Builder `vnm_font.py` SHA-256 5725ffcef86d84b2b432757b0f56ada5463e482df8b9d7453282a67c6ee4c7c6
- https://github.com/canonical/Ubuntu-Sans-Mono-fonts
- Ubuntu Sans Mono source revision c57353c1772eb8aaab9c539e3d42c971a03a5fcd
- Bront source revision aef23d9a11416655a8351230edb3c2377061c077
- Output SHA-256 86f23c1188625152b280df59a63d870b20d4dcd53295c34eac60c070480ce361
- https://ubuntu.com/legal/font-licence

The output is a locally built static Regular font from the derivative project.
The build report records the source inputs, the licence input, the added
symbols and the derivative builder version.

Details in `THIRD_PARTY/ubuntu_sans_mono_derivative_vnm_font.toml`.

## JetBrains Mono

Shipped file: `fonts/JetBrainsMono-Regular.ttf`, byte-verbatim upstream release.

License: OFL-1.1. Local license: `LICENSES/JetBrainsMono-OFL-1.1.txt`.

Copyright 2020 The JetBrains Mono Project Authors (https://github.com/JetBrains/JetBrainsMono)

Source: https://github.com/JetBrains/JetBrainsMono

Revision: cd5227bd1f61dff3bbd6c814ceaf7ffd95e947d9

https://raw.githubusercontent.com/JetBrains/JetBrainsMono/cd5227bd1f61dff3bbd6c814ceaf7ffd95e947d9/fonts/ttf/JetBrainsMono-Regular.ttf

Details in `THIRD_PARTY/jetbrains_mono_fonts.toml`.

## Fira Code

Shipped file: `fonts/FiraCode-Regular.ttf`, byte-verbatim upstream release.

License: OFL-1.1. Local license: `LICENSES/FiraCode-OFL-1.1.txt`.

Copyright (c) 2014, The Fira Code Project Authors (https://github.com/tonsky/FiraCode)

Source: https://github.com/tonsky/FiraCode

Revision: eee6db993696aba61ff4eef03698e2987d79910c

https://github.com/tonsky/FiraCode/releases/download/6.2/Fira_Code_v6.2.zip

Details in `THIRD_PARTY/fira_code_fonts.toml`.
