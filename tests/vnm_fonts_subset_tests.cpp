#include "vnm_font_namespace.h"

#include <QFile>
#include <QGuiApplication>
#include <cstdio>

int main(int argc, char** argv)
{
    QGuiApplication application(argc, argv);
    const auto face = vnm_fonts::register_shipped_font(vnm_fonts::Shipped_font::FONT_AWESOME_4);
    if (!face.is_valid()) {
        std::fprintf(stderr, "%s\n", qPrintable(face.error));
        return 1;
    }

    QFile outline(QStringLiteral(":/vnm_fonts/msdf/RobotoCondensed-Light.ttf"));
    if (!outline.open(QIODevice::ReadOnly) || outline.size() == 0) {
        std::fprintf(stderr, "Missing selected MSDF resource\n");
        return 1;
    }
    if (QFile::exists(QStringLiteral(":/vnm_fonts/RobotoCondensed-Light.ttf"))) {
        std::fprintf(stderr, "The executable includes an unselected registered face\n");
        return 1;
    }
    return 0;
}
