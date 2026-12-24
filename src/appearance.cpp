#include "ui_font.h"
#include "appearance.h"
#include "ui_language.h"
#include "theme.h"
#include "vector_icons.h"
#include "sidebar.h"
#include "ui_elements.h"
#include <QApplication>
#include <QScrollBar>
#include <QHeaderView>
#include <QStyleOptionSlider>
#include <QCursor>
#include <QAbstractButton>
#include <QCheckBox>
#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QEvent>
#include <QShowEvent>
#include <QHideEvent>
#include <QShowEvent>
#include <QEasingCurve>
#include <QScrollArea>
#include <QComboBox>
#include <QTabBar>
#include <QStyleOptionButton>
#include <QCursor>
#include <QMouseEvent>
#include <QLinearGradient>
#include <QStyleOptionMenuItem>
#include <QLineEdit>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QContextMenuEvent>
#include <QClipboard>
#include <QScopedPointer>

TitleButton::TitleButton(QWidget *parent):QToolButton(parent),m_hover(0),m_animation(this,"hoverAmount",this){
    m_animation.setDuration(155);m_animation.setEasingCurve(QEasingCurve::OutCubic);
}
void TitleButton::animateHover(qreal value){
    m_animation.stop();
    if(qApp->property("reduceMotion").toBool()){setHoverAmount(value);return;}
    m_animation.setStartValue(m_hover);m_animation.setEndValue(value);m_animation.start();
}
void TitleButton::enterEvent(QEvent *event){if(isEnabled())animateHover(1);QToolButton::enterEvent(event);}
void TitleButton::leaveEvent(QEvent *event){animateHover(0);QToolButton::leaveEvent(event);}
void TitleButton::changeEvent(QEvent *event){if(event->type()==QEvent::EnabledChange && !isEnabled()){m_animation.stop();setHoverAmount(0);}QToolButton::changeEvent(event);}
void TitleButton::paintEvent(QPaintEvent*){
    QPainter painter(this);painter.setRenderHint(QPainter::Antialiasing);
    const bool close=objectName().contains(QStringLiteral("Close"),Qt::CaseInsensitive);
    const QRectF target=QRectF(rect()).adjusted(7,10,-7,-10);
    QColor color=close?QColor("#DC5363"):QColor(Qt::white);
    const bool keyboardFocus=hasFocus() && window()->testAttribute(Qt::WA_KeyboardFocusChange);
    color.setAlpha(qRound((close?175:25)*(isDown()?1:qMax(m_hover,keyboardFocus?.45:0.0))));
    painter.setPen(Qt::NoPen);painter.setBrush(color);painter.drawRoundedRect(target,10,10);
    const QSize size=iconSize();const QRect symbol((width()-size.width())/2,(height()-size.height())/2,size.width(),size.height());
    icon().paint(&painter,symbol,Qt::AlignCenter,isEnabled()?QIcon::Normal:QIcon::Disabled);
}

static bool darkSurface(QWidget *widget){
    return Theme::isDark(widget);
}
QPainterPath windowClip(QWidget *widget,qreal radius){
    const QPoint origin=widget->mapTo(widget->window(),QPoint());
    QPainterPath path;path.addRoundedRect(QRectF(widget->window()->rect()).translated(-origin.x(),-origin.y()),
        widget->window()->isMaximized()?0:radius,widget->window()->isMaximized()?0:radius);return path;
}
RoundedActivityBar::RoundedActivityBar(QWidget *parent):QProgressBar(parent),m_tick(this),m_phase(0){setRange(0,0);setTextVisible(false);setFixedHeight(10);m_tick.setInterval(40);connect(&m_tick,&QTimer::timeout,this,[this](){m_phase=(m_phase+1)%55;update();});}
void RoundedActivityBar::showEvent(QShowEvent *event){QProgressBar::showEvent(event);if(!qApp->property("reduceMotion").toBool())m_tick.start();}
void RoundedActivityBar::hideEvent(QHideEvent *event){m_tick.stop();QProgressBar::hideEvent(event);}
void RoundedActivityBar::paintEvent(QPaintEvent*){QPainter p(this);p.setRenderHint(QPainter::Antialiasing);const bool dark=darkSurface(this);const QRectF track=QRectF(rect()).adjusted(.5,.5,-.5,-.5);QPainterPath clip;clip.addRoundedRect(track,track.height()/2,track.height()/2);p.fillPath(clip,Theme::color("elevated",dark));p.setClipPath(clip);const qreal segment=width()*.36,travel=width()+segment;const qreal x=qApp->property("reduceMotion").toBool()?(width()-segment)/2:travel*m_phase/54-segment;p.setPen(Qt::NoPen);QLinearGradient gradient(x,0,x+segment,0);{QColor soft=Theme::color("accent",dark);soft.setAlpha(90);gradient.setColorAt(0,soft);}gradient.setColorAt(1,Theme::color("accent",dark));p.setBrush(gradient);p.drawRoundedRect(QRectF(x,track.top(),segment,track.height()),track.height()/2,track.height()/2);}

static QColor blendColor(const QColor &from,const QColor &to,qreal amount);
static bool keyboardFocused(const QWidget *widget){return widget->hasFocus() && widget->window()->testAttribute(Qt::WA_KeyboardFocusChange);}
ActionButton::ActionButton(const QString &text,QWidget *parent):QPushButton(text,parent),m_hover(0),m_animation(this,"hoverAmount",this){
    setCursor(Qt::PointingHandCursor);setMinimumHeight(40);m_animation.setDuration(155);m_animation.setEasingCurve(QEasingCurve::OutCubic);
}
static QFont actionFont(const QWidget *button);
int actionCaptionWidth(const QAbstractButton *button){button->ensurePolished();return QFontMetrics(actionFont(button)).width(button->text())+34+(button->icon().isNull()?0:button->iconSize().width()+8);}
QSize ActionButton::sizeHint()const{return QSize(property("iconOnly").toBool()?42:actionCaptionWidth(this),40);}
void ActionButton::animate(qreal value){m_animation.stop();if(qApp->property("reduceMotion").toBool()){setHoverAmount(value);return;}
    m_animation.setStartValue(m_hover);m_animation.setEndValue(value);m_animation.start();}
void ActionButton::enterEvent(QEvent *event){if(isEnabled())animate(1);QPushButton::enterEvent(event);}
void ActionButton::leaveEvent(QEvent *event){animate(0);QPushButton::leaveEvent(event);}
// One button language everywhere: a filled accent for the main action and a quiet
// surface for the rest, with the same radius, height and text size.
static bool isPrimaryAction(const QWidget *button){return button->objectName()==QStringLiteral("primaryButton") || button->property("primaryAction").toBool();}
static QFont actionFont(const QWidget *button){QFont face=button->font();face.setFamily(UiFont::family());face.setStyleHint(QFont::SansSerif);face.setPixelSize(13);face.setWeight(isPrimaryAction(button)?QFont::Bold:QFont::Normal);return face;}
static QColor blendColor(const QColor &from,const QColor &to,qreal amount){return QColor(qRound(from.red()+(to.red()-from.red())*amount),qRound(from.green()+(to.green()-from.green())*amount),qRound(from.blue()+(to.blue()-from.blue())*amount));}
static void paintActionSurface(QAbstractButton *button,qreal hoverAmount){
    QPainter p(button);p.setRenderHint(QPainter::Antialiasing);const bool dark=darkSurface(button),primary=isPrimaryAction(button),enabled=button->isEnabled();
    const qreal amount=enabled?(button->isDown() || keyboardFocused(button)?1:hoverAmount):0;
    const QColor rest=Theme::color("elevated",dark);
    const QColor fill=!enabled?rest:primary?blendColor(Theme::color("accent",dark),Theme::color("accentHover",dark),amount):blendColor(rest,Theme::color("link",dark),amount*(dark?.16:.12));
    p.setPen(primary && enabled?QPen(Qt::NoPen):QPen(Theme::color("border",dark),1));p.setBrush(fill);
    p.drawRoundedRect(QRectF(button->rect()).adjusted(.5,.5,-.5,-.5),10,10);
    QColor ink=!enabled?Theme::color("muted",dark):primary?QColor(Qt::white):Theme::color("text",dark);if(!enabled)ink.setAlpha(dark?150:170);
    p.setPen(ink);p.setFont(actionFont(button));
    QRect area=button->rect().adjusted(12,0,-12,0);
    if(!button->icon().isNull()){
        const QString label=button->property("iconOnly").toBool()?QString():p.fontMetrics().elidedText(button->text(),Qt::ElideRight,qMax(0,area.width()-button->iconSize().width()-8));
        const int gap=label.isEmpty()?0:8,total=p.fontMetrics().width(label)+button->iconSize().width()+gap;const bool rtl=button->layoutDirection()==Qt::RightToLeft;const int x=rtl?(button->width()+total)/2-button->iconSize().width():(button->width()-total)/2;
        if(!enabled)p.setOpacity(.5);
        button->icon().paint(&p,QRect(x,(button->height()-button->iconSize().height())/2,button->iconSize().width(),button->iconSize().height()));p.setOpacity(1);if(rtl)area.setRight(x-gap);else area.setLeft(x+button->iconSize().width()+gap);
        p.drawText(area,Qt::AlignAbsolute|(rtl?Qt::AlignRight:Qt::AlignLeft)|Qt::AlignVCenter,label);
    }else p.drawText(area,Qt::AlignCenter,p.fontMetrics().elidedText(button->text(),Qt::ElideRight,area.width()));
}
QColor popupColor(bool dark){return dark?blendColor(Theme::color("surface",true),QColor(Qt::white),.045):Theme::color("surface",false);}
QColor popupItemColor(bool dark,bool selected){return blendColor(popupColor(dark),Theme::color("link",dark),dark?(selected?.2:.1):(selected?.13:.07));}
void paintDropField(QWidget *field,bool active){
    QPainter p(field);p.setRenderHint(QPainter::Antialiasing);const bool dark=darkSurface(field),enabled=field->isEnabled();
    p.setPen(QPen(Theme::color("border",dark),1));p.setBrush(blendColor(Theme::color("elevated",dark),Theme::color("link",dark),enabled && (active || keyboardFocused(field))?(dark?.16:.12):0));
    p.drawRoundedRect(QRectF(field->rect()).adjusted(.5,.5,-.5,-.5),10,10);
    const bool rtl=field->layoutDirection()==Qt::RightToLeft;if(!enabled)p.setOpacity(.5);
    VectorIcons::paint(&p,QStringLiteral("chevron-down"),QRectF(rtl?12:field->width()-26,(field->height()-14)/2.0,14,14),Theme::color("muted",dark));
}
void ActionButton::paintEvent(QPaintEvent*){paintActionSurface(this,m_hover);}
CommandToolButton::CommandToolButton(QWidget *parent):QToolButton(parent),m_hover(0),m_animation(this,"hoverAmount",this){setProperty("workspaceCommand",true);setCursor(Qt::PointingHandCursor);setToolButtonStyle(Qt::ToolButtonTextBesideIcon);setIconSize(QSize(18,18));setFixedHeight(40);m_animation.setDuration(155);m_animation.setEasingCurve(QEasingCurve::OutCubic);}
QSize CommandToolButton::sizeHint()const{return QSize(property("iconOnly").toBool()?42:actionCaptionWidth(this)-4,40);}
void CommandToolButton::animate(qreal value){m_animation.stop();if(qApp->property("reduceMotion").toBool()){setHoverAmount(value);return;}m_animation.setStartValue(m_hover);m_animation.setEndValue(value);m_animation.start();}
void CommandToolButton::enterEvent(QEvent *event){if(isEnabled())animate(1);QToolButton::enterEvent(event);}
void CommandToolButton::leaveEvent(QEvent *event){animate(0);QToolButton::leaveEvent(event);}
void CommandToolButton::changeEvent(QEvent *event){if(event->type()==QEvent::EnabledChange && !isEnabled()){m_animation.stop();setHoverAmount(0);}QToolButton::changeEvent(event);}
void CommandToolButton::paintEvent(QPaintEvent*){paintActionSurface(this,m_hover);}
DialogHeader::DialogHeader(const QString &title,const QString &symbol,QDialog *dialog,bool arabic):QWidget(dialog),m_dragging(false){
    setFixedHeight(64);setObjectName(QStringLiteral("dialogHeader"));
    QHBoxLayout *line=new QHBoxLayout(this);line->setContentsMargins(22,0,9,0);line->setSpacing(12);
    QLabel *icon=new QLabel(this);VectorIcons::show(icon,symbol,QColor("#BDF7F1"),25);line->addWidget(icon);
    QLabel *name=new QLabel(title,this);name->setAlignment(Qt::AlignAbsolute|(arabic?Qt::AlignRight:Qt::AlignLeft)|Qt::AlignVCenter);name->setStyleSheet(QStringLiteral("background:transparent;color:#FFFFFF;font-size:17px;font-weight:700;"));line->addWidget(name,1);
    TitleButton *close=new TitleButton(this);close->setObjectName(QStringLiteral("windowClose"));close->setIcon(VectorIcons::icon(QStringLiteral("close"),QColor("#FFFFFF"),19));close->setIconSize(QSize(19,19));close->setFixedSize(48,54);close->setCursor(Qt::PointingHandCursor);close->setToolTip(arabic?QString::fromUtf8("إغلاق"):QStringLiteral("Close"));line->addWidget(close);
    connect(close,&QToolButton::clicked,dialog,&QDialog::reject);
}
void DialogHeader::paintEvent(QPaintEvent*){/* Painted once by RoundedDialog to preserve outer alpha. */}
void DialogHeader::mousePressEvent(QMouseEvent *e){if(e->button()==Qt::LeftButton){m_dragging=true;m_offset=e->globalPos()-window()->pos();e->accept();}else QWidget::mousePressEvent(e);}
void DialogHeader::mouseMoveEvent(QMouseEvent *e){if(m_dragging && (e->buttons()&Qt::LeftButton)){window()->move(e->globalPos()-m_offset);e->accept();}else QWidget::mouseMoveEvent(e);}
void DialogHeader::mouseReleaseEvent(QMouseEvent *e){m_dragging=false;QWidget::mouseReleaseEvent(e);}
void paintWaves(QPainter *painter,const QRectF &area,bool mirrored,const QColor &ink){
    // Quiet decorative curves at the far edge of a hero; drawn once, never animated.
    painter->save();painter->setRenderHint(QPainter::Antialiasing);painter->setBrush(Qt::NoBrush);
    if(mirrored){painter->translate(area.left()+area.right(),0);painter->scale(-1,1);}
    const qreal width=qMin(area.width()*.62,qreal(560)),left=area.right()-width;
    for(int i=0;i<8;++i){
        const qreal lift=area.height()*(.18+i*.115);QLinearGradient fade(left,0,area.right(),0);QColor clear=ink,full=ink;clear.setAlpha(0);full.setAlpha(62-i*6);fade.setColorAt(0,clear);fade.setColorAt(.55,full);fade.setColorAt(1,full);
        QPainterPath wave;wave.moveTo(left,area.bottom()+4);wave.cubicTo(left+width*.34,area.bottom()-4,left+width*.42,area.top()+lift-area.height()*.3,left+width*.66,area.top()+lift);wave.cubicTo(left+width*.82,area.top()+lift+area.height()*.2,left+width*.9,area.top()+lift+area.height()*.42,area.right()+4,area.top()+lift+area.height()*.3);
        painter->setPen(QPen(QBrush(fade),1.1));painter->drawPath(wave);
    }
    painter->restore();
}
void AccentCard::paintEvent(QPaintEvent*){QPainter p(this);p.setRenderHint(QPainter::Antialiasing);const bool rtl=layoutDirection()==Qt::RightToLeft;QLinearGradient g(rtl?width():0,0,rtl?0:width(),height());g.setColorAt(0,Theme::color("heroStart"));g.setColorAt(.6,Theme::color("heroMiddle"));g.setColorAt(1,Theme::color("heroEnd"));QPainterPath clip;clip.addRoundedRect(QRectF(rect()),16,16);p.fillPath(clip,g);p.setClipPath(clip);paintWaves(&p,rect(),rtl,Theme::color("accentSoft"));}
void SurfaceCard::paintEvent(QPaintEvent*){QPainter p(this);p.setRenderHint(QPainter::Antialiasing);const bool dark=darkSurface(this);p.setPen(QPen(Theme::color(dark?"surface":"border",dark),1));p.setBrush(Theme::color("surface",dark));p.drawRoundedRect(QRectF(rect()).adjusted(.5,.5,-.5,-.5),14,14);}
void paintTableHeader(QHeaderView *header,int leadingInset){
    // Flat caption band shared by every table: the rows carry the visual weight.
    QPainter p(header->viewport());p.setRenderHint(QPainter::Antialiasing);const bool dark=darkSurface(header),rtl=header->layoutDirection()==Qt::RightToLeft;
    p.fillRect(header->viewport()->rect(),Theme::color("surface",dark));p.setPen(Qt::NoPen);p.setBrush(Theme::color("elevated",dark));p.drawRoundedRect(QRectF(header->viewport()->rect()).adjusted(0,1,0,-3),10,10);
    QFont face=header->font();face.setFamily(UiFont::family());face.setPixelSize(12);face.setWeight(QFont::Bold);p.setFont(face);p.setPen(Theme::color("muted",dark));
    for(int section=0;section<header->count();++section){
        if(header->isSectionHidden(section))continue;const int inset=section==0?leadingInset:6;const QRect area(header->sectionViewportPosition(section)+inset,0,header->sectionSize(section)-2*inset,header->height()-2);
        p.drawText(area,(section==0?int(Qt::AlignAbsolute|(rtl?Qt::AlignRight:Qt::AlignLeft)):int(Qt::AlignHCenter))|Qt::AlignVCenter,p.fontMetrics().elidedText(header->model()->headerData(section,Qt::Horizontal).toString(),Qt::ElideRight,qMax(0,area.width())));
    }
}
ProjectMenu::ProjectMenu(QWidget *parent):QMenu(parent),m_highlightY(-1),m_slide(this,"highlightY",this){
    setMinimumWidth(240);
    setStyleSheet(QStringLiteral("QMenu{background:transparent;border:0;padding:14px;font-size:13px;font-weight:400;} QMenu::item{background:transparent;padding:11px 22px;} QMenu::separator{height:1px;background:%1;margin:5px 10px;}").arg(Theme::color("border",darkSurface(this)).name()));
    setWindowFlags(Qt::Popup|Qt::FramelessWindowHint|Qt::NoDropShadowWindowHint);setAttribute(Qt::WA_TranslucentBackground);m_slide.setDuration(120);m_slide.setEasingCurve(QEasingCurve::OutCubic);
    connect(this,&QMenu::hovered,this,[this](QAction *action){if(!action || !action->isEnabled() || action->isSeparator())return;const qreal y=actionGeometry(action).top();m_slide.stop();if(m_highlightY<0 || qApp->property("reduceMotion").toBool()){setHighlightY(y);return;}m_slide.setStartValue(m_highlightY);m_slide.setEndValue(y);m_slide.start();});
}
void ProjectMenu::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);const bool dark=darkSurface(this);const QRectF face=QRectF(rect()).adjusted(6.5,6.5,-6.5,-8.5);paintPopupShadow(&p,face,popupRadius,dark);p.setPen(Qt::NoPen);p.setBrush(popupColor(dark));p.drawRoundedRect(face,popupRadius,popupRadius);
    QAction *active=activeAction();if(active && active->isEnabled() && !active->isSeparator()){QRectF target=actionGeometry(active).adjusted(4,1,-4,-1);if(m_highlightY>=0)target.moveTop(m_highlightY+1);p.setPen(Qt::NoPen);p.setBrush(popupItemColor(dark,true));p.drawRoundedRect(target,popupItemRadius,popupItemRadius);}
    for(QAction *action:actions()){
        if(!action->isVisible())continue;const QRect area=actionGeometry(action);
        if(action->isSeparator()){p.setPen(Theme::color("border",dark));p.drawLine(area.left()+10,area.center().y(),area.right()-10,area.center().y());continue;}
        QFont face=font();face.setFamily(UiFont::family());face.setStyleHint(QFont::SansSerif);face.setStyleStrategy(QFont::PreferAntialias);p.setFont(face);
        p.setPen(action->isEnabled()?(Theme::color("text",dark)):(Theme::color("muted",dark)));
        const bool rtl=layoutDirection()==Qt::RightToLeft;QRect label=area.adjusted(22,0,-22,0);
        const QString text=action->text().section(QLatin1Char('\t'),0,0).remove(QLatin1Char('&'));
        const QString shortcut=action->text().contains(QLatin1Char('\t'))?action->text().section(QLatin1Char('\t'),1):action->shortcut().toString(QKeySequence::NativeText);
        if(!shortcut.isEmpty()){const int reserve=p.fontMetrics().width(shortcut)+24;QRect key=label;if(rtl){label.adjust(reserve,0,0,0);key.setRight(label.left()-12);}else{label.adjust(0,0,-reserve,0);key.setLeft(label.right()+12);}p.save();p.setPen(Theme::color("muted",dark));p.drawText(key,Qt::AlignAbsolute|(rtl?Qt::AlignLeft:Qt::AlignRight)|Qt::AlignVCenter,shortcut);p.restore();}
        p.drawText(label,Qt::AlignAbsolute|(rtl?Qt::AlignRight:Qt::AlignLeft)|Qt::AlignVCenter,text);
        if(action->isCheckable() && action->isChecked())VectorIcons::paint(&p,QStringLiteral("check"),QRectF(rtl?area.right()-19:area.left()+3,area.center().y()-7,14,14),QColor("#00A99E"));
    }
}
// A few translucent rounded layers in a reserved gutter; no live blur or graphics effect.
void paintPopupShadow(QPainter *painter,const QRectF &face,qreal radius,bool dark){painter->save();painter->setRenderHint(QPainter::Antialiasing);painter->setPen(Qt::NoPen);for(int spread=6;spread>=1;--spread){painter->setBrush(QColor(0,0,0,dark?9:5));painter->drawRoundedRect(face.translated(0,1).adjusted(-spread,-spread,spread,spread),radius+spread,radius+spread);}painter->restore();}
RoundedPanel::RoundedPanel(QWidget *p):QWidget(p){setAttribute(Qt::WA_TranslucentBackground);setContentsMargins(6,6,6,8);}
void RoundedPanel::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
    const QRectF face=QRectF(contentsRect()).adjusted(.5,.5,-.5,-.5);paintPopupShadow(&p,face,popupRadius,darkSurface(this));
    p.setPen(Qt::NoPen);p.setBrush(popupColor(darkSurface(this)));p.drawRoundedRect(face,popupRadius,popupRadius);
}
RoundedDialog::RoundedDialog(QWidget *p):QDialog(p,Qt::Dialog|Qt::FramelessWindowHint){
    setAttribute(Qt::WA_TranslucentBackground);setContentsMargins(6,6,6,8);setModal(true);
}
void RoundedDialog::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
    const QRectF face=QRectF(contentsRect());paintPopupShadow(&p,face,22,darkSurface(this));
    QPainterPath frame;frame.addRoundedRect(face,22,22);p.setPen(Qt::NoPen);
    QWidget *header=findChild<QWidget*>(QStringLiteral("dialogHeader"));
    if(header){const QRect bar=header->geometry();p.save();p.setClipRect(QRect(0,bar.bottom()+1,width(),height()-bar.height()));p.setBrush(Theme::color("background",darkSurface(this)));p.drawPath(frame);p.restore();QLinearGradient g(0,0,width(),0);g.setColorAt(0,Theme::color("headerStart"));g.setColorAt(1,Theme::color("headerEnd"));p.save();p.setClipRect(bar);p.setBrush(g);p.drawPath(frame);p.restore();}
    else {p.setBrush(Theme::color("background",darkSurface(this)));p.drawPath(frame);}
}
void RoundedDialog::showEvent(QShowEvent *e){
    QDialog::showEvent(e);
    if(qApp->property("reduceMotion").toBool())return;
    QPropertyAnimation *fade=new QPropertyAnimation(this,"windowOpacity",this);
    fade->setDuration(180);fade->setStartValue(.0);fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::OutCubic);fade->start(QAbstractAnimation::DeleteWhenStopped);
}
HoverSurface::HoverSurface(QWidget *p):QWidget(p),m_amount(0),m_animation(this,"amount",this){
    setAttribute(Qt::WA_TransparentForMouseEvents);setAttribute(Qt::WA_NoSystemBackground);
    setObjectName(QStringLiteral("motionHighlight"));
    m_animation.setDuration(180);m_animation.setEasingCurve(QEasingCurve::OutCubic);
    setGeometry(p->rect());show();
}
void HoverSurface::transition(bool entered){
    m_animation.stop();
    if(qApp->property("reduceMotion").toBool()){setAmount(entered?1:0);return;}
    m_animation.setStartValue(m_amount);m_animation.setEndValue(entered?1.0:0.0);m_animation.start();
}
void HoverSurface::paintEvent(QPaintEvent*){
    if(m_amount<.001)return;
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
    const bool close=parentWidget()->objectName().contains(QStringLiteral("Close"),Qt::CaseInsensitive);
    const QColor tint=close?QColor("#E24F65"):Theme::tint(QColor("#00B7AB"));
    QColor fill=tint;fill.setAlpha(qRound((close?75:18)*m_amount));
    p.setBrush(fill);p.setPen(Qt::NoPen);
    QRectF area=QRectF(rect()).adjusted(1,1,-1,-1);
    if(QCheckBox *check=qobject_cast<QCheckBox*>(parentWidget())){
        QStyleOptionButton option;option.initFrom(check);option.text=check->text();
        area=check->style()->subElementRect(QStyle::SE_CheckBoxIndicator,&option,check).adjusted(-2,-2,2,2);
    }
    p.drawRoundedRect(area,5,5);
}
static bool textContextMenu(QWidget *widget,QContextMenuEvent *event){
    if(!widget || widget->contextMenuPolicy()!=Qt::DefaultContextMenu)return false;
    if(widget->parentWidget() && (qobject_cast<QTextEdit*>(widget->parentWidget()) || qobject_cast<QPlainTextEdit*>(widget->parentWidget())))widget=widget->parentWidget();
    QScopedPointer<QMenu> standard;QLabel *label=qobject_cast<QLabel*>(widget);
    if(QLineEdit *edit=qobject_cast<QLineEdit*>(widget))standard.reset(edit->createStandardContextMenu());
    else if(QTextEdit *edit=qobject_cast<QTextEdit*>(widget))standard.reset(edit->createStandardContextMenu());
    else if(QPlainTextEdit *edit=qobject_cast<QPlainTextEdit*>(widget))standard.reset(edit->createStandardContextMenu());
    else if(!label || !(label->textInteractionFlags()&(Qt::TextSelectableByMouse|Qt::TextSelectableByKeyboard)))return false;
    ProjectMenu menu(widget);menu.setObjectName(QStringLiteral("textContextMenu"));menu.setLayoutDirection(UiLanguage::isRtl()?Qt::RightToLeft:Qt::LeftToRight);
    if(standard){for(QAction *action:standard->actions()){
        const QString original=action->text(),name=original.section(QLatin1Char('\t'),0,0).remove(QLatin1Char('&'));
        const QStringList keys=QStringList()<<QStringLiteral("Undo")<<QStringLiteral("Redo")<<QStringLiteral("Cut")<<QStringLiteral("Copy")<<QStringLiteral("Paste")<<QStringLiteral("Delete")<<QStringLiteral("Select all");
        for(const QString &key:keys)if(name.compare(key,Qt::CaseInsensitive)==0){action->setText(UiLanguage::text(key)+(original.contains(QLatin1Char('\t'))?QLatin1Char('\t')+original.section(QLatin1Char('\t'),1):QString()));break;}
        menu.addAction(action);
    }}
    else {
        QAction *copy=menu.addAction(UiLanguage::text(QStringLiteral("Copy"),QString::fromUtf8("نسخ")));copy->setShortcut(QKeySequence::Copy);copy->setEnabled(label->hasSelectedText());QObject::connect(copy,&QAction::triggered,label,[label](){qApp->clipboard()->setText(label->selectedText());});
        menu.addSeparator();QAction *all=menu.addAction(UiLanguage::text(QStringLiteral("Select all"),QString::fromUtf8("تحديد الكل")));all->setShortcut(QKeySequence::SelectAll);all->setEnabled(!label->text().isEmpty());QObject::connect(all,&QAction::triggered,label,[label](){label->setSelection(0,label->text().size());});
    }
    menu.exec(event->globalPos());event->accept();return true;
}
class InterfaceMotion : public QObject {
public:
    explicit InterfaceMotion(QObject *p):QObject(p){}
    bool eventFilter(QObject *object,QEvent *event) Q_DECL_OVERRIDE {
        if(QScrollBar *scroll=qobject_cast<QScrollBar*>(object)){
            if(event->type()==QEvent::Polish){scroll->setAttribute(Qt::WA_OpaquePaintEvent,false);scroll->setAutoFillBackground(false);}
            if(event->type()==QEvent::Paint){if(scroll->maximum()>scroll->minimum()){QStyleOptionSlider option;option.initFrom(scroll);option.orientation=scroll->orientation();option.minimum=scroll->minimum();option.maximum=scroll->maximum();option.sliderPosition=scroll->sliderPosition();option.sliderValue=scroll->value();option.pageStep=scroll->pageStep();option.singleStep=scroll->singleStep();option.upsideDown=scroll->invertedAppearance()^(scroll->orientation()==Qt::Horizontal && scroll->layoutDirection()==Qt::RightToLeft);option.direction=Qt::LeftToRight;if(scroll->orientation()==Qt::Horizontal)option.state|=QStyle::State_Horizontal;const QRect thumb=scroll->style()->subControlRect(QStyle::CC_ScrollBar,&option,QStyle::SC_ScrollBarSlider,scroll);QPainter painter(scroll);painter.setRenderHint(QPainter::Antialiasing);painter.setPen(Qt::NoPen);painter.setBrush(thumb.contains(scroll->mapFromGlobal(QCursor::pos()))?Theme::color("link",darkSurface(scroll)):Theme::color("scrollbar",darkSurface(scroll)));const QRectF shape=QRectF(thumb).adjusted(1,1,-1,-1);painter.drawRoundedRect(shape,qMin(shape.width(),shape.height())/2,qMin(shape.width(),shape.height())/2);}return true;}
        }
        if(event->type()==QEvent::ContextMenu){QWidget *widget=qobject_cast<QWidget*>(object);if(widget && textContextMenu(widget,static_cast<QContextMenuEvent*>(event)))return true;}
        if(QAbstractButton *action=qobject_cast<QAbstractButton*>(object))if(event->type()==QEvent::Polish || event->type()==QEvent::EnabledChange)action->setCursor(action->isEnabled()?Qt::PointingHandCursor:Qt::ArrowCursor);
        if(event->type()==QEvent::Polish || event->type()==QEvent::EnabledChange){QWidget *interactive=qobject_cast<QComboBox*>(object);if(!interactive)interactive=qobject_cast<QTabBar*>(object);if(interactive)interactive->setCursor(interactive->isEnabled()?Qt::PointingHandCursor:Qt::ArrowCursor);}
        QWidget *button=qobject_cast<QAbstractButton*>(object);
        if(!button || qobject_cast<CommandToolButton*>(button) || qobject_cast<ActionButton*>(button) || qobject_cast<TitleButton*>(button) || qobject_cast<SidebarItem*>(button) ||
           qobject_cast<GradientButton*>(button) || qobject_cast<ToggleSwitch*>(button) || button->property("ownHover").toBool())return false;
        if(event->type()==QEvent::Polish){button->setMouseTracking(true);}
        if(event->type()==QEvent::Enter || event->type()==QEvent::Leave || event->type()==QEvent::Resize || event->type()==QEvent::MouseMove){
            HoverSurface *surface=button->findChild<HoverSurface*>(QStringLiteral("motionHighlight"),Qt::FindDirectChildrenOnly);
            if(event->type()==QEvent::Resize){if(surface)surface->setGeometry(button->rect());return false;}
            if(!button->isEnabled())return false;
            if(!surface)surface=new HoverSurface(button);
            bool entered=event->type()!=QEvent::Leave;
            if(QCheckBox *check=qobject_cast<QCheckBox*>(button)){
                QStyleOptionButton option;option.initFrom(check);option.text=check->text();
                entered=entered && check->style()->subElementRect(QStyle::SE_CheckBoxIndicator,&option,check).contains(check->mapFromGlobal(QCursor::pos()));
            }
            surface->raise();surface->transition(entered);
        }
        return false;
    }
};
void installInterfaceMotion(){qApp->installEventFilter(new InterfaceMotion(qApp));}
bool projectMessage(QWidget *parent,const QString &title,const QString &message,bool question,bool arabic){
    arabic=arabic || UiLanguage::isRtl();
    RoundedDialog dialog(parent);dialog.setObjectName(QStringLiteral("projectDialog"));dialog.setWindowTitle(title);
    dialog.setLayoutDirection(arabic?Qt::RightToLeft:Qt::LeftToRight);
    dialog.setStyleSheet(Theme::styleSheet(darkSurface(parent)));
    dialog.setMinimumWidth(480);dialog.setMaximumWidth(560);
    QVBoxLayout *frame=new QVBoxLayout(&dialog);frame->setContentsMargins(0,0,0,0);frame->setSpacing(0);
    frame->addWidget(new DialogHeader(title,question?QStringLiteral("shield"):QStringLiteral("info"),&dialog,arabic));
    QWidget *content=new QWidget(&dialog);QVBoxLayout *layout=new QVBoxLayout(content);layout->setContentsMargins(26,23,26,23);layout->setSpacing(18);
    QLabel *brand=new QLabel(arabic?QString::fromUtf8("مدير تعريفات الأجهزة · واجهة طارق صادق"):QStringLiteral("Snappy Driver Installer · UI by Tarek Sadek"),content);brand->setObjectName(QStringLiteral("detailHeading"));brand->setProperty("skipTranslation",true);brand->setAlignment(Qt::AlignAbsolute|(arabic?Qt::AlignRight:Qt::AlignLeft));layout->addWidget(brand);
    QLabel *body=new QLabel(message,content);body->setObjectName(QStringLiteral("bodyText"));body->setWordWrap(true);body->setTextFormat(Qt::PlainText);body->setAlignment(Qt::AlignAbsolute|(arabic?Qt::AlignRight:Qt::AlignLeft)|Qt::AlignTop);body->setMinimumWidth(420);
    if(message.size()>500 || message.count(QLatin1Char('\n'))>6){
        QScrollArea *scroll=new QScrollArea(content);scroll->setWidgetResizable(true);scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidget(body);scroll->setMinimumHeight(180);scroll->setMaximumHeight(320);layout->addWidget(scroll);
    }else layout->addWidget(body);
    QHBoxLayout *actions=new QHBoxLayout;actions->setSpacing(10);actions->addStretch();
    if(question){QPushButton *cancel=new ActionButton(arabic?QString::fromUtf8("إلغاء"):QStringLiteral("Cancel"),content);cancel->setObjectName(QStringLiteral("outlineButton"));cancel->setDefault(true);cancel->setFocus();actions->addWidget(cancel);QObject::connect(cancel,&QPushButton::clicked,&dialog,&QDialog::reject);}
    QPushButton *accept=new ActionButton(arabic?(question?QString::fromUtf8("متابعة"):QString::fromUtf8("حسنًا")):(question?QStringLiteral("Continue"):QStringLiteral("OK")),content);
    accept->setObjectName(QStringLiteral("primaryButton"));accept->setDefault(!question);actions->addWidget(accept);QObject::connect(accept,&QPushButton::clicked,&dialog,&QDialog::accept);
    layout->addLayout(actions);frame->addWidget(content);return dialog.exec()==QDialog::Accepted;
}
