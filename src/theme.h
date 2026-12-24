#ifndef SDIOMODERN_THEME_H
#define SDIOMODERN_THEME_H
#include <QString>
#include <QColor>
#include <QJsonObject>
class QWidget;
namespace Theme {
bool isDark(const QWidget *widget);
QString styleSheet(bool dark);
QJsonObject defaultDocument();
QJsonObject document();
QJsonObject readPack(const QString &path);
void validate(const QJsonObject &pack);
void setDocument(const QJsonObject &pack);
void writePack(const QString &path,const QJsonObject &pack);
QColor color(const char *role,bool dark=false);
// A complete readable theme made from one color or a two-color blend.
QJsonObject fromAccent(const QColor &start,const QColor &end);
QColor defaultAccent(bool second);
// Follows the chosen accent for fixed blue-green details; other hues are kept.
QColor tint(const QColor &color);
}
#endif
