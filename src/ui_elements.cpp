#include "ui_font.h"
#include "ui_elements.h"
#include "theme.h"
#include "appearance.h"
#include "ui_language.h"
#include "vector_icons.h"
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QTimer>
#include <QApplication>
#include <QDesktopWidget>
#include <QLinearGradient>
#include <QFontMetrics>
#include <QEvent>
#include <QtMath>
#include <QPolygon>

QPixmap makeBrandMark(int diameter, bool light)
{
    QPixmap pix(diameter, diameter);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QColor stroke = light ? QColor("#D8F8F7") : Theme::tint(QColor("#20C6BB"));
    p.setPen(QPen(stroke, qMax(2.0, diameter * 0.075), Qt::SolidLine, Qt::RoundCap));
    QRectF outer(4, 4, diameter-8, diameter-8);
    p.drawRoundedRect(outer, diameter*0.18, diameter*0.18);
    p.drawLine(QPointF(diameter*0.29,diameter*0.53),QPointF(diameter*0.71,diameter*0.53));
    p.drawLine(QPointF(diameter*0.5,diameter*0.28),QPointF(diameter*0.5,diameter*0.72));
    p.setBrush(stroke);
    p.setPen(Qt::NoPen);
    p.drawEllipse(QPointF(diameter*0.5,diameter*0.53),diameter*0.055,diameter*0.055);
    return pix;
}

QIcon makeToolbarIcon(int type, const QColor &color)
{
    return VectorIcons::icon(type==0 ? QStringLiteral("refresh") : QStringLiteral("menu"),color,26);
}
QIcon makeNavIcon(int type, const QColor &color)
{
    const char *symbols[]={"wrench","activity","layers","settings"};
    const int i=qBound(0,type,3);
    return VectorIcons::icon(QString::fromLatin1(symbols[i]),color,32);
}

GradientButton::GradientButton(const QString &text, QWidget *parent)
  : QPushButton(text, parent), m_hover(0.0), m_hoverAnim(new QPropertyAnimation(this,"hoverLevel",this)),
    m_textAnim(new QPropertyAnimation(this,"textBlend",this)),m_textBlend(1.0),
    m_iconName(QStringLiteral("scan")),m_motionEnabled(true)
{
    setObjectName(QStringLiteral("gradientButton"));
    setCursor(Qt::PointingHandCursor);
    setFixedHeight(46);
    setFocusPolicy(Qt::StrongFocus);
    m_hoverAnim->setDuration(165);
    m_hoverAnim->setEasingCurve(QEasingCurve::OutCubic);
    m_textAnim->setDuration(210);
    m_textAnim->setEasingCurve(QEasingCurve::OutCubic);
}
void GradientButton::setTextBlend(qreal value) { m_textBlend=value; update(); }
void GradientButton::setMotionEnabled(bool enabled)
{
    m_motionEnabled=enabled;
    if(!enabled){
        m_hoverAnim->stop();
        m_textAnim->stop();
        setTextBlend(1.0);
        setHoverLevel(underMouse()?1.0:0.0);
    }
}
void GradientButton::setActionState(const QString &title,const QString &iconName)
{
    const QString localizedTitle=UiLanguage::text(title);
    if(text()==localizedTitle && m_iconName==iconName) return;
    m_textAnim->stop();
    m_oldText=text();m_oldIcon=m_iconName;
    m_iconName=iconName;
    QPushButton::setText(localizedTitle);
    if(m_motionEnabled && !m_oldText.isEmpty()){
        setTextBlend(0.0);
        m_textAnim->setStartValue(0.0);m_textAnim->setEndValue(1.0);
        m_textAnim->start();
    }else setTextBlend(1.0);
    updateGeometry();
}
void GradientButton::setHoverLevel(qreal x) { m_hover = x; update(); }
void GradientButton::enterEvent(QEvent *event)
{
    m_hoverAnim->stop();
    if(m_motionEnabled){
        m_hoverAnim->setStartValue(m_hover);
        m_hoverAnim->setEndValue(1.0);
        m_hoverAnim->start();
    }else setHoverLevel(1.0);
    QPushButton::enterEvent(event);
}
void GradientButton::leaveEvent(QEvent *event)
{
    m_hoverAnim->stop();
    if(m_motionEnabled){
        m_hoverAnim->setStartValue(m_hover);
        m_hoverAnim->setEndValue(0.0);
        m_hoverAnim->start();
    }else setHoverLevel(0.0);
    QPushButton::leaveEvent(event);
}
static QFont heroActionFont(const QWidget *button){QFont f=button->font();f.setFamily(UiFont::family());f.setPixelSize(15);f.setWeight(QFont::Bold);return f;}
QSize WrapLayout::sizeHint()const{QSize size;for(QLayoutItem *item:m_items){if(item->isEmpty())continue;const QSize hint=item->sizeHint();size.setWidth(size.width()+(size.width()?m_gap:0)+hint.width());size.setHeight(qMax(size.height(),hint.height()));}return size;}
QSize WrapLayout::minimumSize()const{QSize size;for(QLayoutItem *item:m_items)if(!item->isEmpty())size=size.expandedTo(item->sizeHint().expandedTo(item->minimumSize()).boundedTo(item->maximumSize()));return size;}
int WrapLayout::arrange(const QRect &area,bool apply)const
{
    const Qt::LayoutDirection direction=parentWidget()?parentWidget()->layoutDirection():Qt::LeftToRight;
    QList<QList<QLayoutItem*> > lines;QList<int> widths,heights;
    for(QLayoutItem *item:m_items){
        if(item->isEmpty())continue;const QSize hint=item->sizeHint();
        if(lines.isEmpty() || widths.last()+m_gap+hint.width()>area.width()){lines.append(QList<QLayoutItem*>()<<item);widths<<hint.width();heights<<hint.height();}
        else{lines.last()<<item;widths.last()+=m_gap+hint.width();heights.last()=qMax(heights.last(),hint.height());}
    }
    int total=0;for(int height:heights)total+=height+(total?8:0);
    if(!apply)return total;
    int y=area.y()+qMax(0,(area.height()-total)/2);
    for(int line=0;line<lines.size();++line){
        int x=area.x()+(m_trailing?qMax(0,area.width()-widths.at(line)):0);
        for(QLayoutItem *item:lines.at(line)){const QSize hint=item->sizeHint();item->setGeometry(QStyle::visualRect(direction,area,QRect(QPoint(x,y+(heights.at(line)-hint.height())/2),hint)));x+=hint.width()+m_gap;}
        y+=heights.at(line)+8;
    }
    return total;
}
QSize GradientButton::sizeHint()const{return QSize(qBound(210,QFontMetrics(heroActionFont(this)).width(text())+78,360),46);}
void GradientButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing,true);
    const bool dark=Theme::isDark(this);
    const QColor rest=Theme::color("accent",dark),over=Theme::color("accentHover",dark);const qreal amount=isDown() || (hasFocus() && window()->testAttribute(Qt::WA_KeyboardFocusChange))?1:m_hover;
    const QColor fill=isEnabled()?QColor(qRound(rest.red()+(over.red()-rest.red())*amount),qRound(rest.green()+(over.green()-rest.green())*amount),qRound(rest.blue()+(over.blue()-rest.blue())*amount)):Theme::color("elevated",dark);
    p.setPen(Qt::NoPen);p.setBrush(fill);p.drawRoundedRect(QRectF(rect()),12,12);
    p.setFont(heroActionFont(this));
    const QColor ink=isEnabled()?QColor(Qt::white):Theme::color("muted",dark);p.setPen(ink);
    const bool rtl=layoutDirection()==Qt::RightToLeft;
    auto content=[&](const QString &label,const QString &symbol){
        const QString shown=p.fontMetrics().elidedText(label,Qt::ElideRight,qMax(40,width()-62));const int textWidth=p.fontMetrics().width(shown),total=textWidth+32,left=(width()-total)/2;
        VectorIcons::paint(&p,symbol,QRectF(rtl?left+total-22:left,(height()-22)/2.0,22,22),ink);
        p.drawText(QRect(rtl?left:left+32,0,textWidth,height()),Qt::AlignAbsolute|Qt::AlignLeft|Qt::AlignVCenter,shown);
    };
    if(m_textBlend<1.0 && !m_oldText.isEmpty()){p.setOpacity(1.0-m_textBlend);content(m_oldText,m_oldIcon);}
    p.setOpacity(m_textBlend);content(text(),m_iconName);p.setOpacity(1.0);
}

ToggleSwitch::ToggleSwitch(QWidget *parent)
  : QAbstractButton(parent), m_position(0.0), m_animations(true),
    m_dark(false),m_anim(new QPropertyAnimation(this,"position",this))
{
    setCheckable(true);
    setFixedSize(50,27);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    m_anim->setDuration(175);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    connect(this,&QAbstractButton::toggled,this,[this](bool value) {
        m_anim->stop();
        if (m_animations) {
            m_anim->setStartValue(m_position);
            m_anim->setEndValue(value ? 1.0 : 0.0);
            m_anim->start();
        } else setPosition(value ? 1.0 : 0.0);
    });
}
QSize ToggleSwitch::sizeHint() const { return QSize(50,27); }
void ToggleSwitch::setPosition(qreal p) { m_position = p; update(); }
void ToggleSwitch::setMotionEnabled(bool enabled)
{
    m_animations=enabled;
    if(!enabled){
        m_anim->stop();
        setPosition(isChecked()?1.0:0.0);
    }
}
void ToggleSwitch::setDark(bool dark) {m_dark=dark;update();}
void ToggleSwitch::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing,true);
    const QRectF track(2.0,3.5,46.0,20.0);
    const QColor trackOff=Theme::tint(m_dark?QColor("#4B6070"):QColor("#C2CFD7"));
    const QColor trackOn=Theme::color("accent",m_dark);
    const qreal t=qBound(0.0,m_position,1.0);
    const auto mix=[t](int a,int b){return qRound(a+(b-a)*t);};
    const QColor fill(mix(trackOff.red(),trackOn.red()),mix(trackOff.green(),trackOn.green()),mix(trackOff.blue(),trackOn.blue()));
    p.setPen(Qt::NoPen);
    p.setBrush(hasFocus() && window()->testAttribute(Qt::WA_KeyboardFocusChange)?fill.lighter(m_dark?125:112):fill);
    p.drawRoundedRect(track,10,10);
    const qreal cx=12.5+25.0*t;
    p.setPen(QPen(QColor(0,0,0,17),.8));
    p.setBrush(QColor("#FFFFFF"));
    p.drawEllipse(QRectF(cx-7.5,6,15,15));

}

Splash::Splash(QWidget *parent) : QWidget(parent), m_progress(0)
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::SplashScreen);
    setAttribute(Qt::WA_TranslucentBackground,true);
    setFixedSize(850,520);
}
void Splash::setProgress(int x) { m_progress = x; update(); }
void Splash::begin()
{
    const QRect screen = QApplication::desktop()->availableGeometry(this);
    move(screen.center()-rect().center());
    show();
    QPropertyAnimation *a = new QPropertyAnimation(this,"progress",this);
    a->setStartValue(0); a->setEndValue(100); a->setDuration(1180);
    a->setEasingCurve(QEasingCurve::InOutCubic);
    connect(a,&QPropertyAnimation::finished,this,&Splash::finished);
    a->start(QAbstractAnimation::DeleteWhenStopped);
}
void Splash::paintEvent(QPaintEvent *)
{
    QPainter p(this); p.setRenderHint(QPainter::Antialiasing,true);
    QLinearGradient g(rect().topLeft(),rect().topRight());
    g.setColorAt(0,Theme::color("heroStart")); g.setColorAt(.6,Theme::color("heroMiddle")); g.setColorAt(1,Theme::color("heroEnd"));
    p.setPen(Qt::NoPen);p.setBrush(g);p.drawRoundedRect(QRectF(rect()),24,24);
    {QPainterPath clip;clip.addRoundedRect(QRectF(rect()),24,24);p.save();p.setClipPath(clip);paintWaves(&p,QRectF(0,height()*.45,width(),height()*.55),false,Theme::tint(QColor("#7FE6DA")));paintWaves(&p,QRectF(0,height()*.45,width(),height()*.55),true,Theme::tint(QColor("#7FE6DA")));p.restore();}
    QPixmap logo(QStringLiteral(":/sdio/assets/tarek-sadek-logo.png"));
    const qreal dpr=devicePixelRatioF();
    logo=logo.scaled(qRound(152*dpr),qRound(152*dpr),Qt::KeepAspectRatio,Qt::SmoothTransformation);
    logo.setDevicePixelRatio(dpr);
    p.drawPixmap((width()-152)/2,84,logo);
    QFont title = font(); title.setPixelSize(42); title.setWeight(QFont::Bold);
    p.setFont(title); p.setPen(QColor("#E8FAFA"));
    p.drawText(QRect(0,255,width(),65),Qt::AlignCenter,UiLanguage::language()==QStringLiteral("arabic")?QString::fromUtf8("مدير تعريفات الأجهزة"):QStringLiteral("Snappy Driver Installer"));
    QFont cap = font(); cap.setPixelSize(16); p.setFont(cap);
    p.setPen(QColor("#E5F8F8"));
    p.drawText(QRect(0,385,width(),25),Qt::AlignCenter,UiLanguage::text(QStringLiteral("Preparing your workspace...")));
    const QRect bar(194,436,462,9);
    p.setPen(Qt::NoPen); p.setBrush(QColor(255,255,255,38)); p.drawRoundedRect(bar,4,4);
    QLinearGradient progress(bar.topLeft(),bar.topRight());progress.setColorAt(0,Theme::tint(QColor("#5DE8EE")));progress.setColorAt(1,QColor("#4BE3A8"));p.setBrush(progress);
    p.drawRoundedRect(QRect(bar.x(),bar.y(),qMax(10,bar.width()*m_progress/100),bar.height()),4,4);
    QFont credit=font();credit.setPixelSize(13);credit.setWeight(QFont::Medium);p.setFont(credit);p.setPen(QColor("#DCF8F3"));p.drawText(QRect(0,467,width(),24),Qt::AlignCenter,UiLanguage::language()==QStringLiteral("arabic")?QString::fromUtf8("تصميم وتطوير الواجهة: طارق صادق · جميع الحقوق محفوظة © 2026"):QStringLiteral("Interface design & development: Tarek Sadek · © 2026"));
}
