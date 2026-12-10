#ifndef THEMES_H
#define THEMES_H

#include <QColor>
#include <QString>

class QApplication;

namespace presentation::themes {

/*!
 * \brief Colors of one theme: the accent (main buttons, focus, title)
 *        and its darker variants for hover and pressed states.
 */
struct Accent
{
    QColor normal;
    QColor hover;
    QColor pressed;
};

/*!
 * \brief Qt brand green, used when a subproject has no own accent.
 */
Accent defaultAccent();

/*!
 * \brief Accent of a subproject: "sender" is green, "receiver" is blue,
 *        any other name gets defaultAccent().
 */
Accent accentFor(const QString &subprojectName);

/*!
 * \brief The common style sheet (:/themes/base.qss) with the accent filled in.
 */
QString styleSheet(const Accent &accent);

/*!
 * \brief Switches \a app to the Fusion style and applies the theme
 *        of \a subprojectName.
 */
void apply(QApplication &app, const QString &subprojectName);

} // namespace presentation::themes

#endif // THEMES_H
