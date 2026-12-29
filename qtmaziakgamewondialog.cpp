

#include "qtmaziakgamewondialog.h"

#include <cassert>
#include <iostream>


#include <QPainter>
#include <QPaintEvent>
#include <QTimer>

#include "ui_qtmaziakgamewondialog.h"



ribi::maziak::QtGameWonDialog::QtGameWonDialog(QWidget *parent) :
  QDialog(parent),
  ui(new Ui::QtMaziakGameWonDialog),
  m_timer{new QTimer(this)},
  m_animation_timer{new QTimer(this)},
  m_allow_close(false),
  m_frame{0}
{
  ui->setupUi(this);

  m_timer->setInterval(2500);
  QObject::connect(
    m_timer,
    &QTimer::timeout,
    this,
    &ribi::maziak::QtGameWonDialog::onTimer
  );
  m_timer->start();

  m_animation_timer->setInterval(400);
  QObject::connect(
    m_animation_timer,
    &QTimer::timeout,
    this,
    &ribi::maziak::QtGameWonDialog::onAnimationTimer
  );
  m_animation_timer->start();
}

ribi::maziak::QtGameWonDialog::~QtGameWonDialog() noexcept
{
  delete ui;
}

void ribi::maziak::QtGameWonDialog::onAnimationTimer()
{
  m_frame = (m_frame + 1) % 2;
  ShowPlayer();
}

void ribi::maziak::QtGameWonDialog::onTimer()
{
  m_allow_close = true;
  m_timer->stop();
}

void ribi::maziak::QtGameWonDialog::mousePressEvent(QMouseEvent*)
{
  if (m_allow_close) close();
}

void ribi::maziak::QtGameWonDialog::keyPressEvent(QKeyEvent*)
{
  if (m_allow_close) close();
}

void ribi::maziak::QtGameWonDialog::showEvent(QShowEvent *)
{
  //Rescale the pixmaps in a blocky retro way
  ui->label_text->setPixmap(
    ui->label_text->pixmap().scaled(
      ui->label_text->size(), Qt::KeepAspectRatio, Qt::FastTransformation
    )
  );
  ShowPlayer();
}

void ribi::maziak::QtGameWonDialog::ShowPlayer()
{
  //Rescale the pixmap in a blocky retro way
  const QPixmap pixmap(
    m_frame == 0 ? ":/maziak/pics/PlayerWon1.png" : ":/maziak/pics/PlayerWon2.png"
  );
  ui->label_picture->setPixmap(
    pixmap.scaled(ui->label_picture->size(), Qt::KeepAspectRatio, Qt::FastTransformation)
  );
}
