#ifndef MAZIAKSESSION_H
#define MAZIAKSESSION_H

#include <set>

#include "maziakgame.h"
#include "maziakkey.h"

namespace ribi {
namespace maziak {

///A Game that is played in real time:
/// * responds to the keys at a speed that can be followed by a human
/// * animates and moves the enemies
/// * animates the prisoners
/// * shows the solution temporarily
///It is independent of the library that is used to show the game
class Session
{
public:
  ///@param view_width the number of blocks the player can view, horizontally
  ///@param view_height the number of blocks the player can view, vertically
  Session(const Game& game, const int view_width, const int view_height);

  ///Let the time pass
  ///@param secs the number of seconds passed
  ///@param keys the keys that are pressed
  void Advance(const double secs, const std::set<Key>& keys);

  ///Process the keys and movements directly
  void Respond(const std::set<Key>& keys);

  int GetEnemyFrame() const noexcept { return m_enemy_frame; }
  int GetPrisonerFrame() const noexcept { return m_prisoner_frame; }

  const Game& GetGame() const noexcept { return m_game; }
  Game& GetGame() noexcept { return m_game; }

  int GetViewHeight() const noexcept { return m_view_height; }
  int GetViewWidth() const noexcept { return m_view_width; }

  ///The number of seconds between two responses to the keys
  static constexpr double sm_respond_secs{0.1};

  ///The number of seconds between two movements of the enemies
  static constexpr double sm_enemy_secs{0.9};

  ///The number of seconds between two animation frames of the prisoners
  static constexpr double sm_prisoner_secs{0.8};

  ///The number of seconds the solution is shown
  static constexpr double sm_solution_secs{5.0};

private:
  Game m_game;
  int m_enemy_frame;
  int m_prisoner_frame;

  ///The number of seconds left until something happens
  double m_enemy_secs_left;
  double m_prisoner_secs_left;
  double m_respond_secs_left;
  double m_solution_secs_left;

  int m_view_height;
  int m_view_width;
};

} //~namespace maziak
} //~namespace ribi

#endif // MAZIAKSESSION_H
