// Exercises the library the way a consumer does: linked through vnm::fonts,
// with no source of the library in this target, no font bytes handled here and
// no family override written down here.
//
//   1. The resource initialiser makes ":/vnm_fonts/..." readable from a target
//      that merely links the static library. Without it the linker is free to
//      discard the generated resource initialiser and the fonts vanish.
//   2. Every shipped font registers by id and comes back with its documented
//      family, with the derivative retaining its published unmarked name.
//   3. Registering the same font twice returns the first registration rather
//      than registering the bytes again.
//   4. The Font Awesome 7 Free pair lands in two families, which is the case
//      that depends on the override the library resolves internally. A
//      consumer that had to supply that itself could forget it.
//
// Failures print to stderr and the process exits non-zero.

#include "vnm_font_namespace.h"

#include <QFile>
#include <QFontDatabase>
#include <QFontInfo>
#include <QRawFont>
#include <QGuiApplication>
#include <QSet>
#include <QString>
#include <cstdio>
#include <vector>

namespace {

int s_failures = 0;

bool check(bool condition, const QString& message)
{
    if (!condition) {
        std::fprintf(stderr, "FAIL %s\n", qPrintable(message));
        ++s_failures;
    }
    return condition;
}

std::vector<vnm_fonts::Shipped_font> every_shipped_font()
{
    using vnm_fonts::Shipped_font;
    return {
        Shipped_font::ROBOTO_CONDENSED_REGULAR,
        Shipped_font::ROBOTO_CONDENSED_LIGHT,
        Shipped_font::ROBOTO_CONDENSED_BOLD,
        Shipped_font::FONT_AWESOME_4,
        Shipped_font::FONT_AWESOME_7_BRANDS,
        Shipped_font::FONT_AWESOME_7_FREE_REGULAR,
        Shipped_font::FONT_AWESOME_7_FREE_SOLID,
        Shipped_font::NOTO_SANS_REGULAR,
        Shipped_font::NOTO_SANS_BOLD,
        Shipped_font::NOTO_SANS_SYMBOLS_2,
        Shipped_font::JULIAMONO,
        Shipped_font::ABEEZEE,
        Shipped_font::UBUNTU_SANS_MONO_DERIVATIVE_VNM_REGULAR,
        Shipped_font::JETBRAINS_MONO,
        Shipped_font::FIRA_CODE,
    };
}

void check_noto_face(vnm_fonts::Shipped_font id, const QString& file_name,
                     QFont::Weight requested_weight, QFont::Weight face_weight)
{
    const auto registered = vnm_fonts::register_shipped_font(id);
    if (!check(registered.is_valid(), QStringLiteral("Noto registration: %1").arg(registered.error))) {
        return;
    }
    QFile file(QStringLiteral(":/vnm_fonts/") + file_name);
    if (!check(file.open(QIODevice::ReadOnly), QStringLiteral("cannot read %1").arg(file_name))) {
        return;
    }
    const QRawFont original(file.readAll(), 13, QFont::PreferDefaultHinting);
    QFont request(registered.family);
    request.setPixelSize(13);
    request.setWeight(requested_weight);
    const QRawFont selected = QRawFont::fromFont(request);
    if (!check(original.isValid() && selected.isValid(), QStringLiteral("Noto face could not be decoded"))) {
        return;
    }
    // fromFont retains the requested weight even when Qt selects a different
    // available weight. The selected style and tables identify the real face.
    check(QFontInfo(request).family() == registered.family && original.weight() == face_weight &&
              selected.styleName() == original.styleName(),
          QStringLiteral("%1: Noto resolved family %2, style %3, original weight %4")
              .arg(file_name, QFontInfo(request).family(), selected.styleName()).arg(original.weight()));

    // Resolving a family must retain the original face's outlines, positioning
    // and hinting. A matching name alone could conceal a substituted face.
    for (const char* table : {"glyf", "hmtx", "hhea", "OS/2", "GPOS", "GSUB", "cmap", "cvt ", "fpgm", "prep"}) {
        check(selected.fontTable(table) == original.fontTable(table),
              QStringLiteral("%1: Qt selected a different %2 table").arg(file_name, QString::fromLatin1(table)));
    }
    const QString text = QStringLiteral("New folder README.md Workspace 123");
    const auto glyphs = original.glyphIndexesForString(text);
    check(selected.glyphIndexesForString(text) == glyphs &&
              selected.advancesForGlyphIndexes(glyphs) == original.advancesForGlyphIndexes(glyphs),
          QStringLiteral("%1: family isolation changed glyph advances").arg(file_name));
    check(selected.ascent() == original.ascent() && selected.descent() == original.descent() &&
              selected.leading() == original.leading(),
          QStringLiteral("%1: family isolation changed line metrics").arg(file_name));
}

}

int main(int argc, char** argv)
{
    QGuiApplication application(argc, argv);
    const QString mark = QString::fromLatin1(vnm_fonts::k_family_mark);

    // Property 1: the resource is reachable from a linking target once the
    // initialiser has been called, and the only path a consumer is told about
    // is the documented prefix.
    vnm_fonts::initialize_resources();
    QFile carried(QStringLiteral(":/vnm_fonts/RobotoCondensed-Regular.ttf"));
    check(carried.open(QIODevice::ReadOnly),
          QStringLiteral("the built-in font resource is not readable from a consumer target"));
    check(carried.size() > 0, QStringLiteral("the built-in font resource is empty"));

    QSet<QString> families;
    for (const vnm_fonts::Shipped_font font : every_shipped_font()) {
        const vnm_fonts::Registered_font registered = vnm_fonts::register_shipped_font(font);
        if (!check(registered.is_valid(),
                   QStringLiteral("shipped font %1: %2")
                       .arg(static_cast<int>(font)).arg(registered.error))) {
            continue;
        }
        if (font == vnm_fonts::Shipped_font::UBUNTU_SANS_MONO_DERIVATIVE_VNM_REGULAR) {
            check(registered.family == QStringLiteral("Ubuntu Sans Mono derivative vnm"),
                  QStringLiteral("the derivative registered as %1, not under its published name")
                      .arg(registered.family));
            check(!registered.family.endsWith(mark),
                  QStringLiteral("the derivative family unexpectedly carries the vnm mark"));
        } else {
            check(registered.family.endsWith(mark),
                  QStringLiteral("%1 does not carry the mark").arg(registered.family));
        }
        check(QFontDatabase::families().contains(registered.family),
              QStringLiteral("%1 is not in the font database").arg(registered.family));

        // Property 3: the second registration is the first one.
        const vnm_fonts::Registered_font again = vnm_fonts::register_shipped_font(font);
        check(again.is_valid() && again.family == registered.family &&
                  again.font_id == registered.font_id,
              QStringLiteral("registering %1 twice produced %2 (id %3), not %4 (id %5)")
                  .arg(registered.family, again.family)
                  .arg(again.font_id)
                  .arg(registered.family)
                  .arg(registered.font_id));

        const auto data = vnm_fonts::read_shipped_font(font);
        if (!check(data.is_valid(), QStringLiteral("detached face %1: %2").arg(registered.family, data.error))) {
            continue;
        }
        check(data.family == registered.family, QStringLiteral("detached and Qt family tokens differ"));
        const QRawFont detached(data.bytes, 16, QFont::PreferDefaultHinting);
        const int detached_id = QFontDatabase::addApplicationFontFromData(data.bytes);
        check(detached.isValid() && detached_id >= 0 &&
                  QFontDatabase::applicationFontFamilies(detached_id).contains(registered.family),
              QStringLiteral("the detached bytes do not declare the registered family"));
        if (detached_id >= 0) {
            QFontDatabase::removeApplicationFont(detached_id);
        }
        check(data.weight == detached.weight() && data.style == detached.style(),
              QStringLiteral("the detached face metadata differs from its font tables"));
        auto changed = data;
        changed.bytes[0] = char(changed.bytes[0] ^ 0xff);
        check(vnm_fonts::read_shipped_font(font).bytes == data.bytes,
              QStringLiteral("a consumer changed the cached face bytes"));
        if (font == vnm_fonts::Shipped_font::ROBOTO_CONDENSED_BOLD) {
            check(data.weight == QFont::Bold, QStringLiteral("the bold face lost its real weight"));
        }

        families.insert(registered.family);
    }

    // The Roboto and Noto weights deliberately share their respective families.
    // Anything fewer than twelve families means unrelated faces merged.
    check(families.size() == 12,
          QStringLiteral("the shipped fonts registered %1 families, expected 12: %2")
              .arg(families.size())
              .arg(QStringList(families.values()).join(QLatin1String(", "))));

    // Property 4: the pair the override exists for.
    check(families.contains(QStringLiteral("Font Awesome 7 Free (vnm)")) &&
              families.contains(QStringLiteral("Font Awesome 7 Free Solid (vnm)")),
          QStringLiteral("the two Font Awesome 7 Free faces did not register as two families"));

    check_noto_face(vnm_fonts::Shipped_font::NOTO_SANS_REGULAR, QStringLiteral("NotoSans-Regular.ttf"),
                    QFont::Normal, QFont::Normal);
    check_noto_face(vnm_fonts::Shipped_font::NOTO_SANS_BOLD, QStringLiteral("NotoSans-Bold.ttf"),
                    QFont::DemiBold, QFont::Bold);

    if (s_failures > 0) {
        std::fprintf(stderr, "%d check(s) failed.\n", s_failures);
        return 1;
    }
    std::printf("PASS %zu shipped fonts register by id into 12 families.\n", every_shipped_font().size());
    return 0;
}
