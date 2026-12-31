#ifndef QTMAZIAKDISPLAY_H
#define QTMAZIAKDISPLAY_H

#include <cassert>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <QDialog>
#include "maziakmazesquare.h"
#include "maziaksprite.h"
#include "maziakgame.h"
#include "maziakfwd.h"
#include "maziakkey.h"
#include "qtmaziaksprites.h"
#include "maziakplayerdirection.h"
#include "maziakplayermove.h"
#include "maziaksession.h"
#include "maziakstopwatch.h"


class QPixmap;
class QTimer;

namespace ribi {
namespace maziak {

///
class QtDisplay : public QDialog
{
  Q_OBJECT //!OCLINT

public:


  explicit QtDisplay(
    const int n_cols,
    const int n_rows,
    const int rng_seed,
    const int view_width,
    const int view_height,
    QWidget *parent = 0
  );

  const auto& GetGame() const noexcept { return m_session.GetGame(); }
  auto& GetSession() noexcept { return m_session; }

  ///The number of blocks the player can view, vertically
  auto GetViewHeight() const noexcept { return m_session.GetViewHeight(); }

  ///The number of blocks the player can view, horizontally
  auto GetViewWidth() const noexcept { return m_session.GetViewWidth(); }


public slots:

  ///The heartbeat of the game: lets the time pass and shows the game state,
  ///must be called 60 times per second
  void Tick();


private:

  ///The game that is played in real time
  Session m_session;

  ///The sound effect of the current picture of the fight, see GetFightSound
  std::string m_fight_sound;

  ///Is the dialog at the end of the game shown?
  bool m_has_ended;

  ///The keys that are pressed
  std::set<Key> m_keys;

  const Sprites m_sprites;

  ///Measures the time since the previous tick
  Stopwatch m_timer_tick;

  ///Show the dialog at the end of the game, if the game has ended
  void CheckEnd();
  void OnGameOver();
  void OnGameWon();

  ///Play the sounds that match the pictures of a fight
  void UpdateFightSound();

  void resizeEvent(QResizeEvent*);
  void keyPressEvent(QKeyEvent * e);
  void keyReleaseEvent(QKeyEvent * e);
  void paintEvent(QPaintEvent * event);
};


int get_n_cols(const QtDisplay& q) noexcept;
int get_n_rows(const QtDisplay& q) noexcept;

} //~namespace maziak
} //~namespace ribi

#endif // QTMAZIAKDISPLAY_H
