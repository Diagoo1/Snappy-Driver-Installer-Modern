#include "ui_font.h"
#include "theme.h"
#include "vector_icons.h"
#include "driver_row_delegate.h"
#include <QPainter>
#include <QPainterPath>
#include <QStyle>
#include <QApplication>
#include <QFontMetrics>
#include <QIcon>
#include <QTreeWidget>
#include <QtMath>

DriverRowDelegate::DriverRowDelegate(QObject *parent) : QStyledItemDelegate(parent) {}

static QPainterPath starPath(const QPointF &center,qreal outer,qreal inner)
{
    QPainterPath path;
    for(int i=0;i<10;++i){
        const qreal r=i%2 ? inner : outer;
        const qreal angle=-3.14159265358979323846/2.0+i*3.14159265358979323846/5.0;
        const QPointF vertex(center.x()+r*qCos(angle),center.y()+r*qSin(angle));
        if(i==0) path.moveTo(vertex);else path.lineTo(vertex);
    }
    path.closeSubpath();
    return path;
}
static QFont rowFont(const QStyleOptionViewItem &option,int pixels,bool bold)
{
    QFont face=option.font;face.setFamily(UiFont::family());face.setPixelSize(pixels);face.setWeight(bold?QFont::Bold:QFont::Normal);return face;
}
// Two short facts on one line, each keeping its own reading order in RTL.
static void paintFacts(QPainter *p,const QRect &area,bool rtl,const QString &first,const QString &second)
{
    const QFontMetrics metrics=p->fontMetrics();const int side=Qt::AlignAbsolute|(rtl?Qt::AlignRight:Qt::AlignLeft)|Qt::AlignVCenter;
    const QString lead=metrics.elidedText(first,Qt::ElideRight,area.width());p->drawText(area,side,lead);
    if(second.isEmpty())return;
    const int used=lead.isEmpty()?0:metrics.width(lead)+20;if(area.width()-used<48)return;
    if(used){const QColor ink=p->pen().color();p->save();p->setPen(Qt::NoPen);p->setBrush(ink);const qreal x=rtl?area.right()-used+10:area.left()+used-10;p->drawEllipse(QPointF(x,area.center().y()+1),1.5,1.5);p->restore();}
    const QRect rest=rtl?area.adjusted(0,0,-used,0):area.adjusted(used,0,0,0);p->drawText(rest,side,metrics.elidedText(second,Qt::ElideRight,rest.width()));
}
static void paintPill(QPainter *p,const QRect &slot,const QString &text,const QColor &ink,const QColor &fill)
{
    const QFontMetrics metrics=p->fontMetrics();const int width=qMin(slot.width(),metrics.width(text)+24);const QRect pill(slot.center().x()-width/2+1,slot.center().y()-13,width,27);
    p->setPen(Qt::NoPen);p->setBrush(fill);p->drawRoundedRect(pill,13.5,13.5);p->setPen(ink);p->drawText(pill.adjusted(8,0,-8,0),Qt::AlignCenter,metrics.elidedText(text,Qt::ElideRight,pill.width()-16));
}

void DriverRowDelegate::paint(QPainter *p,const QStyleOptionViewItem &option,
                             const QModelIndex &index) const
{
    const bool child=index.sibling(index.row(),0).data(Qt::UserRole+1).toInt()>=0,rtl=option.direction==Qt::RightToLeft;
    const bool dark=Theme::isDark(option.widget);
    const int align=Qt::AlignAbsolute|(rtl?Qt::AlignRight:Qt::AlignLeft);
    const int col=index.column();
    const QColor ink=Theme::color("text",dark),muted=Theme::color("muted",dark),link=Theme::color("link",dark);
    auto tint=[](QColor color,int alpha){color.setAlpha(alpha);return color;};
    if(index.data(Qt::UserRole+13).toBool()){
        p->save();p->setRenderHint(QPainter::Antialiasing);const QRect area=option.rect.adjusted(0,CardGap,0,0);p->setFont(rowFont(option,15,true));p->setPen(ink);
        VectorIcons::icon(VectorIcons::forDeviceClass(index.data(Qt::UserRole+14).toString()),link,20).paint(p,QRect(rtl?area.right()-30:area.left()+10,area.center().y()-10,20,20));
        p->drawText(area.adjusted(rtl?16:42,0,rtl?-42:-16,0),align|Qt::AlignVCenter,index.data().toString());p->restore();return;
    }
    QStyleOptionViewItem rowOption(option);
    // The tree paints a single rounded full-row surface, including branches and actions.
    rowOption.state &= ~(QStyle::State_MouseOver|QStyle::State_Selected|QStyle::State_HasFocus);
    if(col==3){
        const bool available=index.data(Qt::UserRole+12).toBool();
        if(child || (index.data(Qt::CheckStateRole).isNull() && available)){
            const bool selected=child && index.sibling(index.row(),0).data(Qt::UserRole+2).toBool();
            p->save();p->setRenderHint(QPainter::Antialiasing);p->setFont(rowFont(option,12,available || selected));
            const QRect slot=option.rect.adjusted(rtl?34:5,0,rtl?-5:-34,0);
            if(selected)paintPill(p,slot,index.data().toString(),Qt::white,Theme::color("accent",dark));
            else if(available)paintPill(p,slot,index.data().toString(),link,tint(link,dark?34:22));
            else {p->setPen(muted);p->drawText(slot,Qt::AlignCenter,p->fontMetrics().elidedText(index.data().toString(),Qt::ElideRight,slot.width()));}
            p->restore();
        }else{
            QStyleOptionViewItem opt(rowOption);opt.font=rowFont(option,13,false);opt.rect.adjust(rtl?32:10,0,rtl?-10:-32,0);
            QStyledItemDelegate::paint(p,opt,index);
        }
        p->save();p->setRenderHint(QPainter::Antialiasing);p->setPen(Qt::NoPen);p->setBrush(muted);
        for(int i=-1;i<=1;++i)p->drawEllipse(QPointF(rtl?option.rect.left()+16:option.rect.right()-16,option.rect.center().y()+i*5),1.6,1.6);
        p->restore();return;
    }
    p->save();
    const QRect r=option.rect;
    p->setRenderHint(QPainter::Antialiasing,true);

    if(col==0){
        p->setLayoutDirection(Qt::LeftToRight);
        const QStringList lines=index.data(Qt::DisplayRole).toString().split(QLatin1Char('\n'));
        if(!child){
            const QIcon icon=qvariant_cast<QIcon>(index.data(Qt::DecorationRole));
            const QRect tile(rtl?r.right()-39:r.x()+4,r.center().y()-17,36,36);
            p->setPen(Qt::NoPen);p->setBrush(tint(link,dark?26:18));p->drawRoundedRect(tile,10,10);
            if(!icon.isNull())icon.paint(p,tile.adjusted(7,7,-7,-7));
            const QRect text=r.adjusted(rtl?10:52,0,rtl?-52:-10,0);const bool details=lines.size()>3;
            const int block=details?62:42,top=r.top()+(r.height()-block)/2;
            p->setFont(rowFont(option,14,true));p->setPen(ink);
            p->drawText(QRect(text.x(),top,text.width(),22),align|Qt::AlignVCenter,p->fontMetrics().elidedText(lines.value(0),Qt::ElideRight,text.width()));
            p->setFont(rowFont(option,12,false));p->setPen(muted);
            paintFacts(p,QRect(text.x(),top+22,text.width(),20),rtl,lines.value(2),lines.value(1));
            if(details)p->drawText(QRect(text.x(),top+42,text.width(),20),align|Qt::AlignVCenter,p->fontMetrics().elidedText(lines.value(3),Qt::ElideMiddle,text.width()));
        }else{
            const bool chosen=index.data(Qt::UserRole+2).toBool();
            const int cx=rtl?r.right()-18:r.x()+18, cy=r.center().y();
            const QColor mark=Theme::color("accent",dark);
            p->setPen(QPen(chosen?mark:Theme::color("scrollbar",dark),1.7));p->setBrush(Qt::NoBrush);p->drawEllipse(QPointF(cx,cy),8,8);
            if(chosen){p->setPen(Qt::NoPen);p->setBrush(mark);p->drawEllipse(QPointF(cx,cy),4.2,4.2);}
            const QRect text=r.adjusted(rtl?10:40,0,rtl?-40:-10,0);const int top=r.top()+(r.height()-42)/2;
            p->setFont(rowFont(option,13,true));p->setPen(ink);
            p->drawText(QRect(text.x(),top,text.width(),22),align|Qt::AlignVCenter,p->fontMetrics().elidedText(index.data(Qt::DisplayRole).toString(),Qt::ElideRight,text.width()));
            p->setFont(rowFont(option,12,false));p->setPen(muted);
            p->drawText(QRect(text.x(),top+22,text.width(),20),align|Qt::AlignVCenter,p->fontMetrics().elidedText(index.data(Qt::UserRole+3).toString(),Qt::ElideMiddle,text.width()));
        }
    }else if(col==1){
        const QString status=index.data(Qt::DisplayRole).toString();
        const QString code=index.data(Qt::UserRole+6).toString();
        const bool recommended=code==QStringLiteral("Reinstall") || code==QStringLiteral("Upgrade") || status.contains(QStringLiteral("Recommended"),Qt::CaseInsensitive) ||
                status.contains(QStringLiteral("Update"),Qt::CaseInsensitive);
        const bool warning=code==QStringLiteral("Missing") || code==QStringLiteral("Downgrade") || status.contains(QStringLiteral("warning"),Qt::CaseInsensitive);
        const QColor amber=dark?QColor("#EBB766"):QColor("#93600F");
        p->setFont(rowFont(option,12,recommended || warning));
        paintPill(p,r.adjusted(6,0,-6,0),status,warning?amber:recommended?link:muted,
                  warning?tint(amber,dark?34:26):recommended?tint(link,dark?34:22):Theme::color("elevated",dark));
    }else if(col==2){
        const int rating=qBound(0,index.data(Qt::UserRole+2).toInt(),5);
        p->setFont(rowFont(option,12,false));
        if(rating>0){
            const qreal step=17,start=r.center().x()+.5-2*step,centerY=r.center().y()-8;
            p->setPen(Qt::NoPen);
            for(int i=0;i<5;++i){p->setBrush(i<rating?QColor(dark?"#E3B04F":"#D39A2C"):Theme::color("border",dark));p->drawPath(starPath(QPointF(start+(rtl?4-i:i)*step,centerY),7,3.2));}
            p->setPen(muted);p->drawText(QRect(r.left()+4,r.center().y()+4,r.width()-8,18),Qt::AlignCenter,p->fontMetrics().elidedText(index.data(Qt::DisplayRole).toString(),Qt::ElideRight,r.width()-8));
        }else{
            p->setPen(muted);p->drawText(r.adjusted(7,0,-7,0),Qt::AlignCenter,p->fontMetrics().elidedText(index.data(Qt::DisplayRole).toString(),Qt::ElideRight,r.width()-14));
        }
    }
    p->restore();
}
