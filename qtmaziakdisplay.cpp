



#include "qtmaziakdisplay.h"

#include <algorithm>
#include <cassert>
#include <cmath>

#include <iostream>
#include <stdexcept>
#include <vector>

#include <memory>
//#include <QDesktopWidget>
#include <QApplication>
#include <QKeyEvent>
#include <QPainter>
#include <QTimer>
#include "maziakhelper.h"
#include "maziakintmaze.h"
#include "maziakmaze.h"
#include "qtmaziaksprites.h"
#include "qtmaziakgameoverdialog.h"
#include "qtmaziakgamewondialog.h"
#include "maziaksolutionmaze.h"
#include "qtmusic.h"



ribi::maziak::QtDisplay::QtDisplay(
  const int n_cols,
  const int n_rows,
  const int rng_seed,
  const int view_width,
  const int view_height,
  QWidget *parent
) : QDialog(parent),
    m_session(Game(Maze(n_cols, n_rows, rng_seed)), view_width, view_height),
    m_fight_sound{},
    m_has_ended{false},
    m_keys{},
    m_sprites{},
    m_timer_tick{}
{
  {
    QTimer * const timer{new QTimer(this)};
    QObject::connect(timer, SIGNAL(timeout()), this, SLOT(Tick()));
    timer->setInterval(1000 / 60);
    timer->start();
  }
}

int ribi::maziak::get_n_cols(const QtDisplay& q) noexcept
{
  return get_n_cols(q.GetGame());
}

int ribi::maziak::get_n_rows(const QtDisplay& q) noexcept
{
  return get_n_rows(q.GetGame());
}

void ribi::maziak::QtDisplay::resizeEvent(QResizeEvent*)
{
  this->repaint();
}

void ribi::maziak::QtDisplay::keyPressEvent(QKeyEvent* e)
{
  switch (e->key())
  {
    case Qt::Key_Up   : m_keys.insert(Key::up   ); break;
    case Qt::Key_Right: m_keys.insert(Key::right); break;
    case Qt::Key_Down : m_keys.insert(Key::down ); break;
    case Qt::Key_Left : m_keys.insert(Key::left ); break;
    case Qt::Key_Escape: close(); return;
    case Qt::Key_M: QtMusic::Get().Toggle(); return;
  }
  m_session.Respond(m_keys);
  UpdateFightSound();
  CheckEnd();
}

void ribi::maziak::QtDisplay::keyReleaseEvent(QKeyEvent * e)
{
  switch (e->key())
  {
    case Qt::Key_Up   : m_keys.erase(Key::up   ); break;
    case Qt::Key_Right: m_keys.erase(Key::right); break;
    case Qt::Key_Down : m_keys.erase(Key::down ); break;
    case Qt::Key_Left : m_keys.erase(Key::left ); break;
  }
}

void ribi::maziak::QtDisplay::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  const int block_width{rect().width() / GetViewWidth()};
  const int block_height{rect().height() / GetViewHeight()};
  //Draw maze
  {
    for (int row=0; row!=GetViewHeight(); ++row)
    {
      for (int col=0; col!=GetViewWidth(); ++col)
      {
        //col_maze and row_maze are the indices in the true/'non-visual' maze
        const int col_maze{get_player_x(GetGame()) - (GetViewWidth()  / 2) + col};
        const int row_maze{get_player_y(GetGame()) - (GetViewHeight() / 2) + row};
        const auto sprites = GetGame().GetSprites(
          Coordinat(col_maze, row_maze),
          m_session.GetEnemyFrame(),
          m_session.GetPrisonerFrame()
        );
        const QRect target_rect(
          col * block_width,
          row * block_height,
          block_width,
          block_height
        );
        for (const auto& s: sprites)
        {
          //painter.setBackgroundMode(Qt::BGMode::TransparentMode);
          painter.setBackgroundMode(Qt::BGMode::OpaqueMode);
          painter.drawPixmap(
            target_rect,
            m_sprites.Get(s)
          );
        }
      }
    }
  }
}

void ribi::maziak::QtDisplay::UpdateFightSound()
{
  const std::string sound{GetFightSound(GetGame().GetPlayer())};
  if (sound == m_fight_sound) return;
  m_fight_sound = sound;
  if (!sound.empty()) QtMusic::Get().PlaySound(sound);
}

void ribi::maziak::QtDisplay::CheckEnd()
{
  if (m_has_ended || GetGame().GetState() == GameState::playing) return;
  m_has_ended = true;
  if (GetGame().GetState() == GameState::has_won) OnGameWon();
  else OnGameOver();
}

void ribi::maziak::QtDisplay::OnGameOver()
{
  this->hide();
  QtMusic::Get().Play("game_over");
  QtGameOverDialog * const f{new QtGameOverDialog(this)};
  f->exec();
  close();
}

void ribi::maziak::QtDisplay::OnGameWon()
{
  this->hide();
  QtMusic::Get().Play("game_won");
  QtGameWonDialog * const f{new QtGameWonDialog(this)};
  f->exec();
  close();
}

void ribi::maziak::QtDisplay::Tick()
{
  //When the program has been paused, e.g. a hidden browser tab, do not catch up
  const double secs{std::min(0.25, m_timer_tick.GetElapsedSecs())};
  m_timer_tick = Stopwatch();
  m_session.Advance(secs, m_keys);
  UpdateFightSound();
  this->repaint();
  CheckEnd();
}
