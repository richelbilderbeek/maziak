#include "maziaksession.h"

ribi::maziak::Session::Session(
  const Game& game,
  const int view_width,
  const int view_height
) : m_game{game},
    m_enemy_frame{0},
    m_prisoner_frame{0},
    m_enemy_secs_left{sm_enemy_secs},
    m_prisoner_secs_left{sm_prisoner_secs},
    m_respond_secs_left{sm_respond_secs},
    m_solution_secs_left{0.0},
    m_view_height{view_height},
    m_view_width{view_width}
{

}

void ribi::maziak::Session::Advance(const double secs, const std::set<Key>& keys)
{
  if (m_game.GetDoShowSolution())
  {
    m_solution_secs_left -= secs;
    if (m_solution_secs_left <= 0.0) m_game.SetDoShowSolution(false);
  }

  m_enemy_secs_left -= secs;
  while (m_enemy_secs_left <= 0.0)
  {
    m_enemy_secs_left += sm_enemy_secs;
    m_enemy_frame = (m_enemy_frame + 1) % 2;
    m_game.MakeEnemiesMove(m_view_width, m_view_height);
  }

  m_prisoner_secs_left -= secs;
  while (m_prisoner_secs_left <= 0.0)
  {
    m_prisoner_secs_left += sm_prisoner_secs;
    m_prisoner_frame = (m_prisoner_frame + 1) % 2;
  }

  m_respond_secs_left -= secs;
  while (m_respond_secs_left <= 0.0)
  {
    m_respond_secs_left += sm_respond_secs;
    Respond(keys);
  }
}

void ribi::maziak::Session::Respond(const std::set<Key>& keys)
{
  if (m_game.GetState() != GameState::playing) return;

  const bool show_solution_before{m_game.GetDoShowSolution()};
  m_game.AnimateFighting();
  m_game.PressKeys(keys);
  m_game.RespondToCurrentSquare();
  if (!show_solution_before && m_game.GetDoShowSolution())
  {
    m_solution_secs_left = sm_solution_secs;
  }
}
