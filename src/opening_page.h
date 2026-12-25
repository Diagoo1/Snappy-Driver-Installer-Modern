// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SDIOMODERN_OPENING_PAGE_H
#define SDIOMODERN_OPENING_PAGE_H
#include <QWidget>
class OpeningArt;
class OpeningFinds;
class OpeningStage;
class QLabel;
// The scene the program opens with, while the computer is read for the first time.
class OpeningPage : public QWidget
{
  public:
    explicit OpeningPage(QWidget *parent = 0);
    // Its words and buttons stand on the frame colour, which changes with the look.
    void restyle(bool dark);
    void say(const QString &heading, const QString &text);
    void setText(const QString &text);
    // The kinds of devices found so far, one after the other.
    void showFinds(const QStringList &names);
    OpeningStage *stage() const { return m_stage; }
    OpeningArt *art() const { return m_art; }
    QLabel *nameLabel() const { return m_name; }

  private:
    OpeningStage *m_stage;
    OpeningArt *m_art;
    OpeningFinds *m_finds;
    QLabel *m_name, *m_heading, *m_text;
};
#endif
