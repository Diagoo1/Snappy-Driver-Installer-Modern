// SPDX-License-Identifier: GPL-3.0-or-later
#include "opening_page.h"
#include "about_page.h"
#include "app_version.h"
#include "appearance.h"
#include "opening_scene.h"
#include "theme.h"
#include "ui_language.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>
static QString t(const char *en, const char *ar) { return UiLanguage::text(QString::fromUtf8(en), QString::fromUtf8(ar)); }
static QLabel *words(const QString &text, const char *role, QWidget *parent)
{
    auto label = new QLabel(text, parent);
    label->setTextFormat(Qt::PlainText);
    label->setObjectName(QString::fromLatin1(role));
    label->setAlignment(Qt::AlignCenter);
    return label;
}
OpeningPage::OpeningPage(QWidget *parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("openingPage"));
    auto whole = new QVBoxLayout(this);
    whole->setContentsMargins(0, 0, 0, 0);
    m_stage = new OpeningStage(this);
    m_stage->setObjectName(QStringLiteral("openingStage"));
    whole->addWidget(m_stage);
    auto body = new QVBoxLayout(m_stage);
    body->setContentsMargins(40, 12, 40, 20);
    body->setSpacing(8);
    body->addStretch(5);
    m_art = new OpeningArt(m_stage);
    m_art->run();
    body->addWidget(m_art, 0, Qt::AlignHCenter);
    body->addSpacing(12);
    m_name = words(t("Snappy Driver Installer", "مدير تعريفات الأجهزة"), "openingName", m_stage);
    body->addWidget(m_name, 0, Qt::AlignHCenter);
    body->addSpacing(6);
    m_heading = words(t("Getting to know your computer", "جارٍ التعرّف على جهازك"), "openingHeading", m_stage);
    m_heading->setWordWrap(true);
    body->addWidget(m_heading);
    m_text = words(t("Reading your devices and matching driver packages…", "جارٍ قراءة أجهزتك ومطابقة حزم التعريفات…"), "openingText", m_stage);
    m_text->setWordWrap(true);
    body->addWidget(m_text);
    body->addSpacing(16);
    m_finds = new OpeningFinds(m_stage);
    body->addWidget(m_finds);
    body->addStretch(6);
    auto designer = new QWidget(m_stage);
    designer->setObjectName(QStringLiteral("designerCapsule"));
    designer->setFixedHeight(40);
    auto signature = new QHBoxLayout(designer);
    signature->setContentsMargins(18, 5, 18, 5);
    signature->setSpacing(7);
    signature->addWidget(words(t("Made with", "صُنع بكل"), "openingNote", designer));
    signature->addWidget(createSignatureHeart(designer));
    signature->addWidget(words(t("by", "بواسطة"), "openingNote", designer));
    signature->addWidget(words(t("Tarek Sadek · Diagoo1", "طارق صادق · Diagoo1"), "openingAuthor", designer));
    signature->addWidget(words(QStringLiteral("·"), "openingNote", designer));
    signature->addWidget(words(QStringLiteral(SDIO_APP_VERSION), "openingNote", designer));
    body->addWidget(designer, 0, Qt::AlignHCenter);
}
void OpeningPage::restyle(bool dark)
{
    m_stage->setStyleSheet(
        QStringLiteral("QLabel{background:transparent;color:%1;} QLabel#openingName{font-size:32px;font-weight:700;} "
                       "QLabel#openingHeading{font-size:20px;font-weight:700;} QLabel#openingText{font-size:15px;color:%2;} "
                       "QLabel#openingNote{font-size:13px;color:%2;} QLabel#openingAuthor{font-size:14px;font-weight:700;}")
            .arg(Theme::frameInk(dark).name(), Theme::stageNote(dark).name()));
    m_stage->refresh();
}
void OpeningPage::say(const QString &heading, const QString &text)
{
    m_heading->setText(heading);
    m_text->setText(text);
}
void OpeningPage::setText(const QString &text) { m_text->setText(text); }
void OpeningPage::showFinds(const QStringList &names)
{
    if (!names.isEmpty() && !m_finds->count())
        m_finds->show(names);
}
