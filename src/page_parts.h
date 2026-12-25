// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SDIOMODERN_PAGE_PARTS_H
#define SDIOMODERN_PAGE_PARTS_H
// What every page is made of: the soft band with the title and the drawing of the page, tabs, switches,
// the buttons on the band, and the cards with their rows.
#include "appearance.h"
#include "motion.h"
#include "page_art.h"
#include "page_scroll.h"
#include "page_widgets.h"
#include "shell_frame.h"
#include "theme.h"
#include "ui_elements.h"
#include "vector_icons.h"
#include <QtWidgets>
#include <functional>

namespace shellui
{
inline int hiddenWidth(const QWidget *part)
{
    for (QWidget *up = part->parentWidget(); up; up = up->parentWidget())
        if (auto area = qobject_cast<QScrollArea *>(up))
            return area->widget() ? qMax(0, area->widget()->width() - area->viewport()->width()) : 0;
    return 0;
}
// A symbol in the colour of the words beside it, whatever colour it was made in.
inline void paintTinted(QPainter *painter, const QIcon &icon, const QRect &spot, const QColor &ink, qreal dpr)
{
    QPixmap face(spot.size() * dpr);
    face.setDevicePixelRatio(dpr);
    face.fill(Qt::transparent);
    {
        QPainter tint(&face);
        const QRect whole(QPoint(), spot.size());
        icon.paint(&tint, whole);
        tint.setCompositionMode(QPainter::CompositionMode_SourceIn);
        tint.fillRect(whole, ink);
    }
    painter->drawPixmap(spot.topLeft(), face);
}
class PillTabBar : public QTabBar
{
    QVariantAnimation slide;
    QRectF highlight;
    // As wide as its words; all of one width when the bar is too narrow for that.
    QRect place(int index) const
    {
        const int gap = 6;
        QFont label = font();
        label.setPixelSize(count() > 4 ? 13 : 14);
        label.setWeight(QFont::Bold);
        const QFontMetrics metrics(label);
        int total = -gap, before = 0, own = 0;
        for (int i = 0; i < count(); ++i)
        {
            const int wide = metrics.width(tabText(i)) + 70;
            total += wide + gap;
            if (i < index)
                before += wide + gap;
            if (i == index)
                own = wide;
        }
        if (total > width())
        {
            const int room = width() + gap;
            before = room * index / count();
            own = room * (index + 1) / count() - gap - before;
        }
        return QRect(layoutDirection() == Qt::RightToLeft ? width() - before - own : before, 0, own, height());
    }
    QRectF face(int index) const
    {
        if (index < 0 || index >= count())
            return QRectF();
        return QRectF(place(index)).adjusted(0, 16, 0, 0);
    }

  public:
    explicit PillTabBar(QWidget *parent) : QTabBar(parent), slide(this)
    {
        setDrawBase(false);
        setExpanding(true);
        setUsesScrollButtons(false);
        setFixedHeight(62);
        setMouseTracking(true);
        setCursor(Qt::PointingHandCursor);
        slide.setDuration(190);
        slide.setEasingCurve(QEasingCurve::OutCubic);
        connect(&slide, &QVariantAnimation::valueChanged, this,
                [this](const QVariant &value)
                {
                    highlight = value.toRectF();
                    update();
                });
        connect(this, &QTabBar::currentChanged, this,
                [this](int index)
                {
                    if (index < 0)
                        return;
                    const QRectF destination = face(index);
                    slide.stop();
                    if (!isVisible() || highlight.isEmpty() || qApp->property("reduceMotion").toBool())
                    {
                        highlight = destination;
                        update();
                        return;
                    }
                    slide.setStartValue(highlight);
                    slide.setEndValue(destination);
                    slide.start();
                });
    }
    bool isTransitioning() const { return slide.state() == QAbstractAnimation::Running; }
    QRect tabArea(int index) const
    {
        if (index < 0 || index >= count())
            return QRect();
        return place(index);
    }

  protected:
    bool event(QEvent *event) Q_DECL_OVERRIDE
    {
        if (event->type() == QEvent::ToolTip)
        {
            auto help = static_cast<QHelpEvent *>(event);
            for (int index = 0; index < count(); ++index)
                if (tabArea(index).contains(help->pos()))
                {
                    showProjectToolTip(this,tabToolTip(index).isEmpty()?tabText(index):tabToolTip(index),help->globalPos());
                    event->accept();
                    return true;
                }
            return true;
        }
        return QTabBar::event(event);
    }
    void mousePressEvent(QMouseEvent *event) Q_DECL_OVERRIDE
    {
        if (event->button() == Qt::LeftButton)
        {
            for (int index = 0; index < count(); ++index)
                if (tabArea(index).contains(event->pos()) && isTabEnabled(index))
                {
                    setCurrentIndex(index);
                    setFocus(Qt::MouseFocusReason);
                    event->accept();
                    return;
                }
        }
        QTabBar::mousePressEvent(event);
    }
    void mouseReleaseEvent(QMouseEvent *event) Q_DECL_OVERRIDE
    {
        if (event->button() == Qt::LeftButton)
        {
            event->accept();
            return;
        }
        QTabBar::mouseReleaseEvent(event);
    }
  public:
    // 0: usual; 1: smaller words; 2: words without their symbols; 3: still too long.
    int squeeze() const
    {
        const int room[] = {44, 36, 12};
        for (int step = 0; step < 3; ++step)
        {
            QFont label = font();
            label.setPixelSize(step ? 12 : count() > 4 ? 13 : 14);
            label.setWeight(QFont::Bold);
            const QFontMetrics metrics(label);
            bool fits = true;
            for (int i = 0; i < count(); ++i)
                fits = fits && metrics.width(tabText(i)) <= tabArea(i).width() - 10 - room[step];
            if (fits)
                return step;
        }
        return 3;
    }

  protected:
    QSize tabSizeHint(int) const Q_DECL_OVERRIDE { return QSize(qMax(1, width() / qMax(1, count())), 62); }
    QSize minimumTabSizeHint(int index) const Q_DECL_OVERRIDE { return tabSizeHint(index); }
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE
    {
        QTabBar::resizeEvent(event);
        slide.stop();
        highlight = face(currentIndex());
    }
    void showEvent(QShowEvent *event) Q_DECL_OVERRIDE
    {
        QTabBar::showEvent(event);
        highlight = face(currentIndex());
    }
    void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const bool dark = Theme::isDark(this), rtl = layoutDirection() == Qt::RightToLeft;
        for (int i = 0; i < count(); ++i)
            paintTab(&painter, face(i), dark, false, i != currentIndex() && face(i).contains(mapFromGlobal(QCursor::pos())) ? 1 : 0);
        if (!highlight.isEmpty())
            paintTab(&painter, highlight, dark, true, 0);
        const int step = squeeze(), symbol = step < 2 ? 28 : 0;
        for (int i = 0; i < count(); ++i)
        {
            const QRectF area = face(i);
            QFont label = font();
            label.setPixelSize(step ? 12 : count() > 4 ? 13 : 14);
            label.setWeight(i == currentIndex() ? QFont::Bold : QFont::Normal);
            painter.setFont(label);
            const QColor ink = Theme::color(i == currentIndex() ? "link" : "text", dark);
            painter.setPen(ink);
            const QString caption = painter.fontMetrics().elidedText(tabText(i), Qt::ElideRight,
                                                                     qMax(1, int(area.width()) - (symbol ? 34 : 8)));
            const int textWidth = painter.fontMetrics().width(caption) + 2;
            const qreal start = area.center().x() - (textWidth + symbol) / 2.;
            if (symbol)
            {
                const QRect spot(qRound(rtl ? start + textWidth + 8 : start), qRound(area.center().y()) - 10, 20, 20);
                paintTinted(&painter, tabIcon(i), spot, Theme::color("link", dark), devicePixelRatioF());
            }
            painter.drawText(QRectF(rtl ? start : start + symbol, area.top(), textWidth, area.height()),
                             Qt::AlignCenter, caption);
        }
    }
};
class SettingsTabs : public QTabWidget
{
    void fitBar()
    {
        tabBar()->setFixedWidth(width());
        tabBar()->setGeometry(0, 0, width(), 62);
    }

    // As tall as the open tab, so the page around it does all the scrolling.
    int m_last = 0;
    // The new tab takes the place of the old one: what both share stands still, the rest fades over.
    void slide(int index)
    {
        if (prepare)
            prepare(index);
        const bool still = window()->property("readOnlyPreview").toBool() && !window()->property("pageMotion").toBool();
        QWidget *before = widget(m_last), *now = currentWidget();
        m_last = index;
        if (!before || !now || before == now || still || !isVisible() || !Motion::allowed())
        {
            fitPage();
            return;
        }
        // Over everything below the tabs that can be seen, so the other height of the new tab never shows as a jump.
        QWidget *host = this;
        for (QWidget *up = parentWidget(); up; up = up->parentWidget())
            if (auto area = qobject_cast<QScrollArea *>(up))
            {
                host = area->viewport();
                break;
            }
        const int top = qMax(0, tabBar()->mapTo(host, QPoint(0, tabBar()->height())).y());
        const QRect whole(0, top, host->width(), host->height() - top);
        if (whole.isEmpty())
        {
            fitPage();
            return;
        }
        const QPixmap page = Curtain::picture(before, before->rect());
        QPixmap old(whole.size() * page.devicePixelRatio());
        old.setDevicePixelRatio(page.devicePixelRatio());
        old.fill(Theme::color("background", Theme::isDark(this)));
        QPainter(&old).drawPixmap(now->mapTo(host, QPoint()) - whole.topLeft(), page);
        for (QObject *child : host->children())
            if (auto last = dynamic_cast<Curtain *>(child))
            {
                last->hide();
                last->deleteLater();
            }
        auto cover = Curtain::holding(host, whole, old);
        fitPage();
        cover->reveal(host, 0);
    }
    void fitPage()
    {
        auto page = currentWidget();
        auto content = page ? page->layout() : 0;
        if (!content || width() <= 0)
            return;
        const int wanted = content->hasHeightForWidth() ? content->totalHeightForWidth(width())
                                                        : content->totalSizeHint().height();
        // The smallest height of wrapped words is the one they have in the narrowest column; it says nothing here.
        const int full = qMax(62, tabBar()->sizeHint().height()) + 8 +
                         (content->hasHeightForWidth() ? wanted : qMax(wanted, content->totalMinimumSize().height()));
        if (full != height() || minimumHeight() != full)
            setFixedHeight(full);
    }

  public:
    // Called before a tab opens, for tabs that are filled only then.
    std::function<void(int)> prepare;
    explicit SettingsTabs(QWidget *parent) : QTabWidget(parent)
    {
        setTabBar(new PillTabBar(this));
        tabBar()->setProperty("pageBand", true);
        setDocumentMode(true);
        setAutoFillBackground(false);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        connect(this, &QTabWidget::currentChanged, this, [this](int index) { slide(index); });
    }
    // The tabs go one by one while the page is taken down; nobody should follow them any more.
    ~SettingsTabs() { blockSignals(true); }
    PillTabBar *navigation() const { return static_cast<PillTabBar *>(tabBar()); }
    QSize minimumSizeHint() const Q_DECL_OVERRIDE
    {
        return QSize(320, QTabWidget::minimumSizeHint().height());
    }

  protected:
    void tabInserted(int index) Q_DECL_OVERRIDE
    {
        QTabWidget::tabInserted(index);
        widget(index)->installEventFilter(this);
    }
    bool eventFilter(QObject *object, QEvent *event) Q_DECL_OVERRIDE
    {
        if (event->type() == QEvent::LayoutRequest && object == currentWidget())
            fitPage();
        return QTabWidget::eventFilter(object, event);
    }
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE
    {
        QTabWidget::resizeEvent(event);
        fitBar();
        fitPage();
    }
    void showEvent(QShowEvent *event) Q_DECL_OVERRIDE
    {
        QTabWidget::showEvent(event);
        fitBar();
        fitPage();
    }
};
class DrpSwitch : public QCheckBox
{
    bool userGesture = false;
    bool controlDark = false;
    ToggleSwitch *control;

  public:
    explicit DrpSwitch(const QString &text, QWidget *parent)
        : QCheckBox(text, parent), control(new ToggleSwitch(this))
    {
        setMinimumHeight(28);
        setToolTip(text);
        setAccessibleName(text);
        setCursor(Qt::PointingHandCursor);
        control->setAttribute(Qt::WA_TransparentForMouseEvents);
        control->setFocusPolicy(Qt::NoFocus);
        control->setMotionEnabled(false);
        connect(this, &QCheckBox::toggled, this,
                [this](bool value)
                {
                    control->setMotionEnabled(userGesture && isVisible() &&
                                              !qApp->property("reduceMotion").toBool());
                    control->setChecked(value);
                    update();
                });
    }
    bool isAnimating() const
    {
        auto animation = control->findChild<QPropertyAnimation *>();
        return animation && animation->state() == QAbstractAnimation::Running;
    }
    QSize sizeHint() const Q_DECL_OVERRIDE
    {
        return QSize(text().isEmpty() ? 50 : 62 + fontMetrics().width(text()), qMax(28, fontMetrics().height() + 6));
    }

  protected:
    void nextCheckState() Q_DECL_OVERRIDE
    {
        userGesture = true;
        QCheckBox::nextCheckState();
        userGesture = false;
    }
    void showEvent(QShowEvent *event) Q_DECL_OVERRIDE
    {
        control->setMotionEnabled(false);
        control->setChecked(isChecked());
        control->setPosition(isChecked() ? 1. : 0.);
        QCheckBox::showEvent(event);
    }
    bool hitButton(const QPoint &point) const Q_DECL_OVERRIDE { return rect().contains(point); }
    void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE
    {
        const bool rtl = layoutDirection() == Qt::RightToLeft;
        const bool dark = Theme::isDark(this);
        if (dark != controlDark)
        {
            controlDark = dark;
            control->setDark(dark);
        }
        control->move(rtl ? width() - control->width() : 0, (height() - control->height()) / 2);
        QPainter painter(this);
        painter.setFont(font());
        painter.setPen(palette().color(QPalette::WindowText));
        painter.drawText(rect().adjusted(rtl ? 0 : 62, 0, rtl ? -62 : 0, 0),
                         Qt::AlignVCenter | (rtl ? Qt::AlignRight : Qt::AlignLeft), text());
    }
};
class HeroButton : public QPushButton
{
    QVariantAnimation hover;
    qreal amount = 0;
    void animate(qreal target)
    {
        hover.stop();
        if (!Motion::allowed())
        {
            amount = target;
            update();
            return;
        }
        hover.setStartValue(amount);
        hover.setEndValue(target);
        hover.start();
    }

  public:
    HeroButton(const QString &text, QWidget *parent) : QPushButton(text, parent), hover(this)
    {
        setFixedHeight(48);
        setCursor(Qt::PointingHandCursor);
        setToolTip(text);
        hover.setDuration(150);
        hover.setEasingCurve(QEasingCurve::OutCubic);
        connect(&hover, &QVariantAnimation::valueChanged, this,
                [this](const QVariant &value)
                {
                    amount = value.toReal();
                    update();
                });
    }
    QSize sizeHint() const Q_DECL_OVERRIDE
    {
        QFont face = font();
        face.setPixelSize(15);
        return QSize(QFontMetrics(face).width(text()) + 48 + (icon().isNull() ? 0 : 28), 48);
    }

  protected:
    void enterEvent(QEvent *event) Q_DECL_OVERRIDE
    {
        animate(1);
        QPushButton::enterEvent(event);
    }
    void leaveEvent(QEvent *event) Q_DECL_OVERRIDE
    {
        animate(0);
        QPushButton::leaveEvent(event);
    }
    void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!isEnabled())
            painter.setOpacity(.45);
        painter.setPen(Qt::NoPen);
        // Light glass on the deep card of Modern Color, a plain button on the neutral cards.
        const bool dark = Theme::isDark(this), prominent = property("prominent").toBool(), banner = prominent || property("onBanner").toBool();
        const QRectF whole = QRectF(rect()).adjusted(.5, .5, -.5, -.5);
        QColor ink = Theme::stageInk(dark), mark = Theme::modern() ? Theme::glow() : Theme::color("link", dark);
        if (banner)
        {
            ink = Theme::color("text", dark);
            mark = Theme::color("link", dark);
            paintChoice(&painter, whole, dark, prominent, amount);
            if (prominent)
            {
                ink = mark = Theme::fillInk(dark);
                painter.setPen(Qt::NoPen);
                painter.setBrush(QColor(255, 255, 255, qRound(38 * amount)));
                painter.drawRoundedRect(whole, 12, 12);
            }
        }
        else
        {
        painter.setBrush(Theme::modern() ? QColor(255, 255, 255, qRound(34 + amount * 16 + (isDown() ? 12 : 0)))
                                         : Theme::mix(Theme::color("elevated", dark), Theme::color("link", dark), .04 + amount * .06 + (isDown() ? .05 : 0)));
        painter.drawRoundedRect(QRectF(rect()), 12, 12);
        }
        QFont face = font();
        face.setPixelSize(15);
        painter.setFont(face);
        painter.setPen(ink);
        const int iconWidth = icon().isNull() ? 0 : 20;
        const int textWidth = painter.fontMetrics().width(text());
        const int total = textWidth + (iconWidth ? iconWidth + 8 : 0);
        const int start = (width() - total) / 2;
        const bool rtl = layoutDirection() == Qt::RightToLeft;
        if (iconWidth)
            paintTinted(&painter, icon(), QRect(rtl ? start + textWidth + 8 : start, (height() - 20) / 2, 20, 20), mark, devicePixelRatioF());
        painter.drawText(QRect(start + (!rtl && iconWidth ? 28 : 0), 0, textWidth, height()), Qt::AlignCenter,
                         text());
    }
};
// One line that shortens with an ellipsis, so cards in a list keep the same height.
class OneLineLabel : public QLabel
{
  public:
    OneLineLabel(const QString &text, QWidget *parent, const char *role) : QLabel(text, parent)
    {
        setTextFormat(Qt::PlainText);
        setObjectName(QString::fromLatin1(role));
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    QSize minimumSizeHint() const Q_DECL_OVERRIDE { return QSize(0, QLabel::minimumSizeHint().height()); }

  protected:
    void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE
    {
        QPainter painter(this);
        style()->drawItemText(&painter, contentsRect(),
                              QStyle::visualAlignment(layoutDirection(), alignment()), palette(), isEnabled(),
                              fontMetrics().elidedText(text(), Qt::ElideRight, contentsRect().width()),
                              foregroundRole());
    }
};
// The header of a page: its title, a line of words and the buttons of the page, on the soft band of the page.
class PageHero : public AccentCard
{
    QHBoxLayout *line = 0, *foot = 0;
    QList<QPushButton *> buttons;
    bool roomy = true;

  public:
    enum { Side = 28, Top = 22, Under = 22 };
    explicit PageHero(QWidget *parent) : AccentCard(parent)
    {
        setObjectName(QStringLiteral("pageHero"));
        QSizePolicy policy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        policy.setHeightForWidth(true);
        setSizePolicy(policy);
    }
    void setLines(QHBoxLayout *title, QHBoxLayout *under)
    {
        line = title;
        foot = under;
    }

  protected:
    // The band behind it belongs to the page, see PageCanvas.
    void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE {}
    // Another language or a button that comes or goes needs another arrangement.
    bool event(QEvent *event) Q_DECL_OVERRIDE
    {
        const bool done = AccentCard::event(event);
        if (event->type() == QEvent::LayoutRequest)
            placeButtons();
        return done;
    }
    // The second line steps aside when the title and buttons need the room.
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE
    {
        QWidget::resizeEvent(event);
        if (parentWidget())
            parentWidget()->update();
        if (roomy != (width() >= 860))
        {
            roomy = !roomy;
            if (auto note = findChild<QLabel *>(QStringLiteral("subText"), Qt::FindDirectChildrenOnly))
                note->setVisible(roomy);
            if (auto title = findChild<QLabel *>(QStringLiteral("pageTitle"), Qt::FindDirectChildrenOnly))
                title->setStyleSheet(roomy ? QString() : QStringLiteral("font-size:20px;"));
        }
        placeButtons();
    }
    // Buttons with long names in some languages move under the title instead of pushing the page wider.
    void placeButtons()
    {
        if (!line || !foot)
            return;
        if (buttons.isEmpty())
            for (int i = 0; i < line->count(); ++i)
                if (auto button = qobject_cast<QPushButton *>(line->itemAt(i)->widget()))
                    buttons << button;
        if (buttons.isEmpty())
            return;
        const int space = width() - hiddenWidth(this);
        int room = 2 * Side + 16;
        if (auto title = findChild<QLabel *>(QStringLiteral("pageTitle"), Qt::FindDirectChildrenOnly))
            room += qMax(230, title->minimumSizeHint().width());
        for (auto button : buttons)
            if (!button->isHidden())
                room += button->sizeHint().width() + line->spacing();
        const bool under = foot->count() > 0;
        if (under == (room > space))
            return;
        for (auto button : buttons)
        {
            (under ? foot : line)->removeWidget(button);
            if (under)
                line->addWidget(button, 0, Qt::AlignVCenter);
            else
                foot->addWidget(button, 1);
        }
    }
};
inline QLabel *countChip(int count, QWidget *parent)
{
    auto chip = new QLabel(QString::number(count), parent);
    chip->setObjectName(QStringLiteral("sectionCount"));
    chip->setAlignment(Qt::AlignCenter);
    chip->setFixedHeight(26);
    return chip;
}
// The smallest height of wrapped words is the one they have in the narrowest column. A scroll area would
// keep that much room under the page, so the page gives only the height for the width it really has.
// One rule for all pages: the band at the top holds the title and what the page is steered with, the ground below
// holds the content. The band has a soft colour from edge to edge with a drawing about the page.
class PageCanvas : public QWidget
{
    // The place of the scroll bar belongs to the band as well.
    class Edge : public QWidget
    {
        PageCanvas *canvas;

      public:
        Edge(PageCanvas *page, QScrollArea *area) : QWidget(area), canvas(page)
        {
            setAttribute(Qt::WA_TransparentForMouseEvents);
            area->installEventFilter(this);
            connect(area->verticalScrollBar(), &QScrollBar::valueChanged, this, [this]() { update(); });
            lower();
        }

      protected:
        bool eventFilter(QObject *object, QEvent *event) Q_DECL_OVERRIDE
        {
            if (event->type() == QEvent::Resize)
                resize(static_cast<QWidget *>(object)->size());
            return QWidget::eventFilter(object, event);
        }
        void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE
        {
            QPainter painter(this);
            const int top = canvas->mapTo(parentWidget(), QPoint()).y();
            canvas->paintBand(&painter, QRect(0, top, width(), height()), canvas->bandEnd() + top);
        }
    };
    // The soft colour and the drawing of the page; whole is the page with the place of its scroll bar.
    void paintBand(QPainter *painter, const QRect &whole, int end) const
    {
        if (end <= whole.top())
            return;
        const bool dark = Theme::isDark(this);
        const QRect area(whole.left(), whole.top(), whole.width(), end - whole.top());
        painter->fillRect(area, Theme::band(dark));
        PageArt::paint(painter, area, art(), dark, layoutDirection() == Qt::RightToLeft);
    }
    QString art() const
    {
        for (auto part : findChildren<QWidget *>())
            if (part->property("pageArt").isValid())
                return part->property("pageArt").toString();
        return QString();
    }
    QWidget *edge;
    int painted = -1;

  public:
    explicit PageCanvas(QScrollArea *area) : QWidget(area), edge(new Edge(this, area)) {}
    // The lower end of the title, or of the tabs or choices that belong to it.
    int bandEnd() const
    {
        auto hero = findChild<QWidget *>(QStringLiteral("pageHero"));
        int end = hero ? hero->mapTo(this, QPoint(0, hero->height())).y() : 0;
        for (auto part : findChildren<QWidget *>())
            if (part->property("pageBand").toBool() && !part->isHidden())
                end = qMax(end, part->mapTo(this, QPoint(0, part->height())).y());
        return end;
    }
    QSize minimumSizeHint() const Q_DECL_OVERRIDE
    {
        QSize size = QWidget::minimumSizeHint();
        if (layout() && layout()->hasHeightForWidth())
            size.setHeight(0);
        return size;
    }

  protected:
    void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE
    {
        QPainter painter(this);
        auto area = window();
        for (QWidget *up = parentWidget(); up; up = up->parentWidget())
            if (qobject_cast<QScrollArea *>(up))
            {
                area = up;
                break;
            }
        const int end = bandEnd();
        paintBand(&painter, QRect(-mapTo(area, QPoint()).x(), 0, area->width(), height()), end);
        // The edge lies under this page, so painting it paints the page again: only for a band of another height.
        if (end != painted)
        {
            painted = end;
            edge->update();
        }
    }
};

inline QWidget *pageBody(QWidget *page, QVBoxLayout **layout)
{
    auto host = new QVBoxLayout(page);
    host->setContentsMargins(0, 0, 0, 0);
    host->setSpacing(0);
    auto scroll = new PageScroll(page);
    scroll->setObjectName(QStringLiteral("drpPageScroll"));
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    // The bar shows only when there is something to scroll, but its place is always kept: a short page
    // or tab after a long one would become wider and move all its words.
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    auto whole = new PageCanvas(scroll);
    whole->setObjectName(QStringLiteral("drpPage"));
    auto parts = new QVBoxLayout(whole);
    parts->setContentsMargins(0, 0, 0, 0);
    parts->setSpacing(0);
    auto body = new QWidget(whole);
    body->setObjectName(QStringLiteral("drpBody"));
    parts->addWidget(body, 1);
    *layout = new QVBoxLayout(body);
    (*layout)->setContentsMargins(28, 24, 28, 30);
    (*layout)->setSpacing(16);
    scroll->setWidget(whole);
    host->addWidget(scroll);
    return body;
}
// A button of the band. The prominent one is the main action of the page.
inline QPushButton *bandButton(const QString &text, const QString &symbol, bool prominent, QWidget *parent)
{
    auto button = new HeroButton(text, parent);
    button->setProperty(prominent ? "prominent" : "onBanner", true);
    button->setFixedHeight(44);
    button->setAccessibleName(text);
    button->setIcon(VectorIcons::icon(symbol, QColor("#17A69B"), 20));
    button->setIconSize(QSize(20, 20));
    return button;
}
// Every page starts the same way: the title, one line about the page and its buttons.
inline PageHero *pageHero(QWidget *page, const char *art, QLabel *title, QLabel *note, QHBoxLayout **line)
{
    auto hero = new PageHero(page);
    hero->setProperty("pageArt", QString::fromLatin1(art));
    auto stack = new QVBoxLayout(hero);
    stack->setContentsMargins(PageHero::Side, PageHero::Top, PageHero::Side, PageHero::Under);
    stack->setSpacing(12);
    *line = new QHBoxLayout;
    (*line)->setSpacing(10);
    stack->addLayout(*line);
    auto words = new QVBoxLayout;
    words->setSpacing(4);
    title->setObjectName(QStringLiteral("pageTitle"));
    note->setObjectName(QStringLiteral("subText"));
    title->setWordWrap(true);
    note->setWordWrap(true);
    words->addWidget(title);
    words->addWidget(note);
    (*line)->addLayout(words, 1);
    auto foot = new QHBoxLayout;
    foot->setSpacing(12);
    stack->addLayout(foot);
    hero->setLines(*line, foot);
    // It is the first thing on the page and scrolls away with it.
    auto scroll = page->findChild<QScrollArea *>(QStringLiteral("drpPageScroll"));
    static_cast<QVBoxLayout *>(scroll->widget()->layout())->insertWidget(0, hero);
    return hero;
}
// A section of a page: one card with its title band. Rows added with groupRows() stand below the band.
inline GroupCard *sectionFace(QWidget *parent, const QString &symbol, QLabel *title, QLabel *note = 0)
{
    auto card = new GroupCard(parent);
    auto head = new QWidget(card);
    head->setObjectName(QStringLiteral("sectionHead"));
    head->setMinimumHeight(48);
    auto line = new QHBoxLayout(head);
    line->setContentsMargins(14, 7, 14, 7);
    line->setSpacing(12);
    if (!symbol.isEmpty())
        line->addWidget(new IconTile(symbol, Tone::update(), head, 34));
    auto words = new QVBoxLayout;
    words->setSpacing(1);
    title->setObjectName(QStringLiteral("groupTitle"));
    words->addWidget(title);
    if (note)
        words->addWidget(note);
    line->addLayout(words, 1);
    line->setAlignment(words, Qt::AlignVCenter);
    card->setHead(head);
    return card;
}
inline QVBoxLayout *sectionCard(QVBoxLayout *box, const QString &symbol, QLabel *title, QLabel *note = 0)
{
    if (box->count())
        box->addSpacing(qMax(0, 26 - box->spacing()));
    auto card = sectionFace(box->parentWidget(), symbol, title, note);
    box->addWidget(card);
    return card->rows();
}
// One preference: its icon, its name with a line about it, and the control at the far side.
inline QFrame *settingRow(QVBoxLayout *rows, const QString &symbol, QLabel *title, QLabel *note,
                          const QList<QWidget *> &controls, QVBoxLayout **words = 0)
{
    auto card = new QFrame(rows->parentWidget());
    card->setObjectName(QStringLiteral("flatRow"));
    card->setProperty("settingRow", true);
    card->setMinimumHeight(66);
    QSizePolicy policy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    policy.setHeightForWidth(true);
    card->setSizePolicy(policy);
    auto line = new QHBoxLayout(card);
    line->setContentsMargins(12, 10, 14, 10);
    line->setSpacing(10);
    line->addWidget(new IconTile(symbol, Tone::update(), card, 40));
    line->addSpacing(4);
    auto labels = new QVBoxLayout;
    labels->setSpacing(3);
    labels->addStretch();
    title->setObjectName(QStringLiteral("settingTitle"));
    labels->addWidget(title);
    if (note)
    {
        note->setWordWrap(true);
        labels->addWidget(note);
    }
    if (words)
    {
        *words = new QVBoxLayout;
        (*words)->setSpacing(8);
        labels->addLayout(*words);
    }
    labels->addStretch();
    line->addLayout(labels, 1);
    line->addSpacing(8);
    for (QWidget *control : controls)
    {
        if (qobject_cast<QComboBox *>(control) || qobject_cast<QPushButton *>(control))
            control->setFixedHeight(40);
        line->addWidget(control, 0, Qt::AlignVCenter);
    }
    rows->addWidget(card);
    return card;
}
// Cards in columns. Each card is as tall as its own content and goes under the shortest column.
class CardColumns : public QWidget, public SteadyPart
{
    enum { Space = 16 };
    QVector<QWidget *> cards;
    mutable QHash<int, int> heights;
    int settled = -1;

    int place(int width, bool move)
    {
        if (isGliding())
        {
            if (move)
                placeGliding();
            return glidingHeight();
        }
        if (!move && heights.contains(width))
            return heights.value(width);
        const int count = qMin(qMax(1, cards.size()), width >= 1240 ? 3 : width >= 700 ? 2 : 1);
        const int each = (width - (count - 1) * Space) / count;
        QVector<int> bottoms(count, 0);
        QVector<int> last(count, -1);
        QVector<QRect> places(cards.size());
        for (int i = 0; i < cards.size(); ++i)
        {
            int column = 0;
            for (int c = 1; c < count; ++c)
                if (bottoms[c] < bottoms[column])
                    column = c;
            auto inside = cards[i]->layout();
            const int tall = inside && inside->hasHeightForWidth() ? inside->totalHeightForWidth(each)
                                                                   : cards[i]->sizeHint().height();
            const int x = column * (each + Space);
            places[i] = QRect(layoutDirection() == Qt::RightToLeft ? width - x - each : x, bottoms[column], each, tall);
            bottoms[column] += tall + Space;
            last[column] = i;
        }
        int full = 0;
        for (int bottom : bottoms)
            full = qMax(full, bottom);
        if (move)
        {
            // Columns that end almost together end exactly together.
            for (int c = 0; c < count; ++c)
                if (last[c] >= 0 && full - bottoms[c] <= 44)
                    places[last[c]].setHeight(places[last[c]].height() + full - bottoms[c]);
            for (int i = 0; i < cards.size(); ++i)
                cards[i]->setGeometry(places[i]);
        }
        if (heights.size() > 200)
            heights.clear();
        heights.insert(width, qMax(0, full - Space));
        return qMax(0, full - Space);
    }

  public:
    explicit CardColumns(QWidget *parent) : QWidget(parent), SteadyPart(this)
    {
        setObjectName(QStringLiteral("diagnosticCardGrid"));
        QSizePolicy policy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        policy.setHeightForWidth(true);
        setSizePolicy(policy);
    }
    void addCard(QWidget *card)
    {
        // Its place is counted from the corner of the columns.
        card->setParent(this);
        cards << card;
        heights.clear();
        updateGeometry();
    }
    bool isEmpty() const { return cards.isEmpty(); }
    int heightForWidth(int width) const Q_DECL_OVERRIDE { return const_cast<CardColumns *>(this)->place(width, false); }
    QSize sizeHint() const Q_DECL_OVERRIDE { return QSize(700, const_cast<CardColumns *>(this)->place(700, false)); }
    QSize minimumSizeHint() const Q_DECL_OVERRIDE { return QSize(200, 0); }
    // For the visual checks: no card stands on another, is cut or has an empty half.
    bool isTidy() const
    {
        for (int i = 0; i < cards.size(); ++i)
        {
            const int needed = cards[i]->layout()->totalHeightForWidth(cards[i]->width());
            if (cards[i]->parentWidget() != this || cards[i]->height() < needed || cards[i]->height() > needed + 45 || !rect().contains(cards[i]->geometry()))
                return false;
            for (int k = 0; k < i; ++k)
                if (cards[i]->geometry().intersects(cards[k]->geometry()))
                    return false;
        }
        return true;
    }

  protected:
    void takeHeight() Q_DECL_OVERRIDE { updateGeometry(); }
    void placeAgain() Q_DECL_OVERRIDE
    {
        heights.clear();
        settled = place(width(), true);
        updateGeometry();
    }
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE
    {
        QWidget::resizeEvent(event);
        settled = place(width(), true);
    }
    bool event(QEvent *event) Q_DECL_OVERRIDE
    {
        if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::LayoutDirectionChange)
        {
            // Cards report every small change inside; the page hears of it only when it needs another height.
            heights.clear();
            const int tall = place(width(), true);
            if (tall != settled)
                updateGeometry();
            settled = tall;
        }
        return QWidget::event(event);
    }
};
} // namespace shellui
#endif
