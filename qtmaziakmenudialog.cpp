

#include "qtmaziakmenudialog.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

#include <memory>

//#include <QDesktopWidget>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QScreen>
#include <QPainter>
#include <QMessageBox>
#include <QMouseEvent>

#include "maziakhelper.h"
#include "maziakmenudialog.h"
#include "qtmaziakinstructionsdialog.h"
#include "maziakgame.h"
#include "qtmaziakdisplay.h"
#include "qtmusic.h"

#include "ui_qtmaziakmenudialog.h"



ribi::maziak::QtMenuDialog::QtMenuDialog(
  const int rng_seed,
  QWidget *parent
) :
    QDialog(parent),
    ui(new Ui::QtMaziakMenuDialog),
    m_allow_popups{true},
    m_difficulty(Difficulty::easy),
    m_rng_seed{rng_seed}
{
  ui->setupUi(this);

  //Put the dialog in the screen's center
  const QRect screen = QGuiApplication::primaryScreen()->geometry();
  this->move( screen.center() - this->rect().center() );

  QtMusic::Get().Play("menu");
}

ribi::maziak::QtMenuDialog::~QtMenuDialog() noexcept
{
  delete ui;
}

void ribi::maziak::QtMenuDialog::mousePressEvent(QMouseEvent * event)
{
  if (ui->widget_easy->geometry().contains(
    event->position().toPoint()))
  {
    m_difficulty = Difficulty::easy;
    repaint();
    return;
  }
  if (ui->widget_medium->geometry().contains(
    event->position().toPoint()))
  {
    m_difficulty = Difficulty::medium;
    repaint();
    return;
  }
  if (ui->widget_hard->geometry().contains(
    event->position().toPoint()))
  {
    m_difficulty = Difficulty::hard;
    repaint();
    return;
  }
  if (ui->widget_start->geometry().contains(
    event->position().toPoint()))
  {
    OnStart(); return;
  }
  if (ui->widget_instructions->geometry().contains(
    event->position().toPoint()))
  {
    OnInstructions();
    return;
  }
  if (ui->widget_about->geometry().contains(
    event->position().toPoint()))
  {
    OnAbout();
    return;
  }
  if (ui->widget_quit->geometry().contains(
    event->position().toPoint()))
  {
    close();
  }
}

void ribi::maziak::QtMenuDialog::keyPressEvent(QKeyEvent * event)
{
  switch (event->key())
  {
    case Qt::Key_Up:
      m_difficulty = m_difficulty == Difficulty::hard ? Difficulty::medium : Difficulty::easy;
      repaint();
      return;
    case Qt::Key_Down:
      m_difficulty = m_difficulty == Difficulty::easy ? Difficulty::medium : Difficulty::hard;
      repaint();
      return;
    case Qt::Key_S: OnStart(); break;
    case Qt::Key_I: OnInstructions(); break;
    case Qt::Key_A: OnAbout(); break;
    case Qt::Key_M: QtMusic::Get().Toggle(); break;
    case Qt::Key_Q:
    case Qt::Key_Escape:
      close(); return;
    default:
      break;
  }
}

void ribi::maziak::QtMenuDialog::paintEvent(QPaintEvent*)
{
  QPainter painter(this);
  {
    QPixmap background(":/maziak/pics/MaziakBackground.png");
    painter.drawPixmap(rect(),background);
  }

  {
    //Top left
    QPixmap pixmap;
    switch (m_difficulty)
    {
      case Difficulty::easy:
        pixmap = QPixmap(":/maziak/pics/PlayerWon1.png");
        break;
      case Difficulty::medium:
        pixmap = QPixmap(":/maziak/pics/PlayerLookDown.png");
        break;
      case Difficulty::hard:
        pixmap = QPixmap(":/maziak/pics/PlayerScared.png");
        break;
    }
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_top_left->geometry(),pixmap);
  }
  {
    //Top right
    QPixmap pixmap;
    switch (m_difficulty)
    {
      case Difficulty::easy:
        pixmap = QPixmap(":/maziak/pics/Fight2.png");
        break;
      case Difficulty::medium:
        pixmap = QPixmap(":/maziak/pics/Fight3.png");
        break;
      case Difficulty::hard:
        pixmap = QPixmap(":/maziak/pics/Fight4.png");
        break;
    }
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_top_right->geometry(),pixmap);
  }
  {
    //Easy
    QPixmap pixmap(m_difficulty == Difficulty::easy
      ? ":/maziak/pics/Easy_selected.png"
      : ":/maziak/pics/Easy_not_selected.png");
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_easy->geometry(),pixmap);
  }
  {
    //Medium
    QPixmap pixmap(m_difficulty == Difficulty::medium
      ? ":/maziak/pics/Medium_selected.png"
      : ":/maziak/pics/Medium_not_selected.png");
    assert(!pixmap.isNull());

    painter.drawPixmap(ui->widget_medium->geometry(),pixmap);
  }
  {
    //Hard
    QPixmap pixmap(m_difficulty == Difficulty::hard
      ? ":/maziak/pics/Hard_selected.png"
      : ":/maziak/pics/Hard_not_selected.png");
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_hard->geometry(),pixmap);
  }
  {
    //Start
    QPixmap pixmap(":/maziak/pics/Start.png");
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_start->geometry(),pixmap);
  }
  {
    //Instructions
    QPixmap pixmap(":/maziak/pics/Instructions.png");
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_instructions->geometry(),pixmap);
  }
  {
    //About
    QPixmap pixmap(":/maziak/pics/About.png");
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_about->geometry(),pixmap);
  }
  {
    //Quit
    QPixmap pixmap(":/maziak/pics/Quit.png");
    assert(!pixmap.isNull());
    painter.drawPixmap(ui->widget_quit->geometry(),pixmap);
  }


}

int ribi::maziak::QtMenuDialog::GetMazeSize() const
{
  switch (m_difficulty)
  {
    case Difficulty::easy: return 19;
    case Difficulty::medium: return 499;
    case Difficulty::hard: break;
  }
  return 999;
}

int ribi::maziak::QtMenuDialog::GetNextMazeSeed() const
{
  return m_rng_seed < 0 ? CreateRandomSeed() : m_rng_seed;
}

void ribi::maziak::QtMenuDialog::OnAbout()
{
  this->hide();
  std::unique_ptr<QMessageBox> d(new QMessageBox);
  d->setWindowTitle("About Maziak");
  //The URL of the website is a link, that is opened in a browser when clicked
  const QString website{QString::fromStdString(MenuDialog().GetWebsite())};
  d->setTextFormat(Qt::RichText);
  d->setText(
    QString::fromStdString(MenuDialog().GetAbout())
      .toHtmlEscaped()
      .replace(website, "<a href=\"" + website + "\" style=\"color: #0000ff\">" + website + "</a>")
      .replace("\n", "<br>")
  );
  d->setStyleSheet(
    "background: url(:/maziak/pics/MaziakBackground.png) repeat center center fixed;"
  );
  if (m_allow_popups)
  {
    d->exec();
  }
  else
  {
    d->show();
  }
  this->show();
}

void ribi::maziak::QtMenuDialog::OnInstructions()
{
  this->hide();
  std::unique_ptr<QtInstructionsDialog> d(new QtInstructionsDialog);
  if (m_allow_popups)
  {
    d->exec();
  }
  else
  {
    d->show();
  }
  this->show();
}

void ribi::maziak::QtMenuDialog::OnStart()
{
  this->hide();
  QtDisplay d(
    GetMazeSize(),
    GetMazeSize(),
    GetNextMazeSeed(),
    11,
    11
  );
  QtMusic::Get().Play(GetMazeTrack(m_difficulty));
  d.showFullScreen();
  if (m_allow_popups)
  {
    d.exec();
  }
  else
  {
    d.show();
  }
  QtMusic::Get().Play("menu");
  this->show();
}
