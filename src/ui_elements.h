#ifndef SDIOMODERN_UI_ELEMENTS_H
#define SDIOMODERN_UI_ELEMENTS_H

#include <QLayout>
#include <QStyle>
#include <QPushButton>
#include <QAbstractButton>
#include <QWidget>
#include <QColor>
#include <QIcon>
#include <QPixmap>

QIcon makeNavIcon(int type, const QColor &color);
QIcon makeToolbarIcon(int type, const QColor &color);
QPixmap makeBrandMark(int diameter, bool light);

class QPropertyAnimation;

// Keeps controls on one line and moves the last ones to a second line only when space runs out.
class WrapLayout : public QLayout {
public:
    explicit WrapLayout(bool trailing,int gap=10):m_trailing(trailing),m_gap(gap){setContentsMargins(0,0,0,0);}
    ~WrapLayout(){qDeleteAll(m_items);}
    void addItem(QLayoutItem *item) Q_DECL_OVERRIDE{m_items.append(item);}
    int count()const Q_DECL_OVERRIDE{return m_items.size();}
    QLayoutItem *itemAt(int index)const Q_DECL_OVERRIDE{return m_items.value(index);}
    QLayoutItem *takeAt(int index) Q_DECL_OVERRIDE{return index>=0 && index<m_items.size()?m_items.takeAt(index):0;}
    Qt::Orientations expandingDirections()const Q_DECL_OVERRIDE{return 0;}
    bool hasHeightForWidth()const Q_DECL_OVERRIDE{return true;}
    int heightForWidth(int width)const Q_DECL_OVERRIDE{return arrange(QRect(0,0,width,0),false);}
    void setGeometry(const QRect &area) Q_DECL_OVERRIDE{QLayout::setGeometry(area);arrange(area,true);}
    QSize sizeHint()const Q_DECL_OVERRIDE;
    QSize minimumSize()const Q_DECL_OVERRIDE;
private:
    int arrange(const QRect &area,bool apply)const;
    QList<QLayoutItem*> m_items;bool m_trailing;int m_gap;
};
class GradientButton : public QPushButton
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverLevel READ hoverLevel WRITE setHoverLevel)
    Q_PROPERTY(qreal textBlend READ textBlend WRITE setTextBlend)
public:
    explicit GradientButton(const QString &text, QWidget *parent = 0);
    QSize sizeHint() const Q_DECL_OVERRIDE;
    qreal hoverLevel() const { return m_hover; }
    void setHoverLevel(qreal x);
    qreal textBlend() const { return m_textBlend; }
    void setTextBlend(qreal value);
    void setActionState(const QString &text,const QString &iconName);
    void setMotionEnabled(bool enabled);

protected:
    void paintEvent(QPaintEvent *event) Q_DECL_OVERRIDE;
    void enterEvent(QEvent *event) Q_DECL_OVERRIDE;
    void leaveEvent(QEvent *event) Q_DECL_OVERRIDE;

private:
    qreal m_hover;
    QPropertyAnimation *m_hoverAnim;
    QPropertyAnimation *m_textAnim;
    qreal m_textBlend;
    QString m_oldText,m_oldIcon,m_iconName;
    bool m_motionEnabled;
};

class ToggleSwitch : public QAbstractButton
{
    Q_OBJECT
    Q_PROPERTY(qreal position READ position WRITE setPosition)
public:
    explicit ToggleSwitch(QWidget *parent = 0);
    QSize sizeHint() const Q_DECL_OVERRIDE;
    qreal position() const { return m_position; }
    void setPosition(qreal x);
    void setMotionEnabled(bool enabled);
    void setDark(bool dark);
protected:
    void paintEvent(QPaintEvent *event) Q_DECL_OVERRIDE;
private:
    qreal m_position;
    bool m_animations;
    bool m_dark;
    QPropertyAnimation *m_anim;
};

class Splash : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int progress READ progress WRITE setProgress)
public:
    explicit Splash(QWidget *parent = 0);
    int progress() const { return m_progress; }
    void setProgress(int progress);
    void begin();

signals:
    void finished();

protected:
    void paintEvent(QPaintEvent *event) Q_DECL_OVERRIDE;

private:
    int m_progress;
};

#endif
