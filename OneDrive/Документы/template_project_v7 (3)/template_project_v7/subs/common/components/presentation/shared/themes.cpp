#include "themes.h"

#include <QApplication>
#include <QFile>
#include <QStyleFactory>

static void initThemesResource()
{
    // The resource lives in a static library, so it has to be registered explicitly.
    Q_INIT_RESOURCE(themes);
}

namespace presentation::themes {

Accent defaultAccent()
{
    return {QColor("#41cd52"), QColor("#38b548"), QColor("#2e9a3c")};
}

Accent accentFor(const QString &subprojectName)
{
    if (subprojectName == "sender")
        return defaultAccent();
    if (subprojectName == "receiver")
        return {QColor("#2d7ff9"), QColor("#246ad6"), QColor("#1c55ad")};
    return defaultAccent();
}

QString styleSheet(const Accent &accent)
{
    initThemesResource();
    QFile file(":/themes/base.qss");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};

    QString qss = QString::fromUtf8(file.readAll());
    qss.replace("@accent-hover@", accent.hover.name());
    qss.replace("@accent-pressed@", accent.pressed.name());
    qss.replace("@accent@", accent.normal.name());
    return qss;
}

void apply(QApplication &app, const QString &subprojectName)
{
    app.setStyle(QStyleFactory::create("Fusion"));
    app.setStyleSheet(styleSheet(accentFor(subprojectName)));
}

} // namespace presentation::themes
