#ifndef SDIO_THEME_PREFERENCE_H
#define SDIO_THEME_PREFERENCE_H
#include <QString>
#include <QSettings>
#include <QSysInfo>
namespace ThemePreference {
inline bool resolve(const QString &mode,bool modernWindows,bool appsUseLightTheme){if(mode==QStringLiteral("dark"))return true;if(mode==QStringLiteral("light"))return false;return modernWindows && !appsUseLightTheme;}
inline QString mode(const QSettings &settings){const QString value=settings.value(QStringLiteral("theme/mode"),QStringLiteral("system")).toString();return value==QStringLiteral("dark") || value==QStringLiteral("light") || value==QStringLiteral("modern") || value==QStringLiteral("modern-dark")?value:QStringLiteral("system");}
// Modern Color carries the colours of the program; so does the look that follows Windows. Light and dark are neutral.
inline bool colored(const QString &mode){return mode!=QStringLiteral("light") && mode!=QStringLiteral("dark");}
// Before the new looks, light and dark carried the colours of the program, which is Modern Color now.
inline void upgrade(QSettings &settings){
    if(settings.contains(QStringLiteral("theme/look")))return;
    const QString old=mode(settings);
    if(old==QStringLiteral("light"))settings.setValue(QStringLiteral("theme/mode"),QStringLiteral("modern"));
    if(old==QStringLiteral("dark"))settings.setValue(QStringLiteral("theme/mode"),QStringLiteral("modern-dark"));
    // A chosen colour used to be saved as a whole theme as well; only an imported theme stays one.
    if(!settings.value(QStringLiteral("theme/accentStart")).toString().isEmpty())settings.remove(QStringLiteral("theme/document"));
    settings.setValue(QStringLiteral("theme/look"),2);
}
inline bool systemDark(){
#ifdef Q_OS_WIN
    if(QSysInfo::windowsVersion()<QSysInfo::WV_WINDOWS10)return false;
    QSettings personalize(QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"),QSettings::NativeFormat);personalize.setFallbacksEnabled(false);
    return resolve(QStringLiteral("system"),true,personalize.value(QStringLiteral("AppsUseLightTheme"),1).toInt()!=0);
#else
    return false;
#endif
}
inline bool effective(const QString &mode){return mode==QStringLiteral("system")?systemDark():mode==QStringLiteral("dark") || mode==QStringLiteral("modern-dark");}
}
#endif
