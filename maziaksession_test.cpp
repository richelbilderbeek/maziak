#include "maziaksession.h"

#include <boost/test/unit_test.hpp>

using namespace ribi::maziak;

namespace {

Session CreateTestSession() { return Session(CreateTestGame1(), 11, 11); }

} //~namespace

BOOST_AUTO_TEST_CASE(maziak_session_shows_the_solution_for_five_seconds)
{
  Session s{CreateTestSession()};
  teleport_to(s.GetGame(), MazeSquare::prisoner);
  s.Respond({});
  BOOST_CHECK(s.GetGame().GetDoShowSolution());
  s.Advance(4.9, {});
  BOOST_CHECK(s.GetGame().GetDoShowSolution());
  s.Advance(0.2, {});
  BOOST_CHECK(!s.GetGame().GetDoShowSolution());
}

BOOST_AUTO_TEST_CASE(maziak_session_can_free_a_second_prisoner)
{
  Session s(Game{Maze(39, 39, 42)}, 11, 11);
  for (int i = 0; i != 2; ++i)
  {
    const Coordinat c{FindFirst(s.GetGame(), MazeSquare::prisoner)};
    BOOST_CHECK(s.GetGame().GetMaze().CanMoveTo(c, false, s.GetGame().GetDoShowSolution()));
    s.GetGame().SetPlayerPosition(c);
    s.Respond({});
    BOOST_CHECK(s.GetGame().GetDoShowSolution());
    s.Advance(5.1, {});
  }
}

BOOST_AUTO_TEST_CASE(maziak_session_animates_enemies_and_prisoners_at_another_pace)
{
  Session s{CreateTestSession()};
  BOOST_CHECK_EQUAL(s.GetEnemyFrame(), 0);
  BOOST_CHECK_EQUAL(s.GetPrisonerFrame(), 0);
  s.Advance(0.85, {});
  BOOST_CHECK_EQUAL(s.GetEnemyFrame(), 0);
  BOOST_CHECK_EQUAL(s.GetPrisonerFrame(), 1);
  s.Advance(0.1, {});
  BOOST_CHECK_EQUAL(s.GetEnemyFrame(), 1);
  BOOST_CHECK_EQUAL(s.GetPrisonerFrame(), 1);
}

BOOST_AUTO_TEST_CASE(maziak_session_player_walks_ten_squares_per_second)
{
  Session s{CreateTestSession()};
  const Coordinat start{get_player_coordinat(s.GetGame())};
  for (const Key key: { Key::up, Key::right, Key::down, Key::left })
  {
    s.Advance(0.05, {key});
    BOOST_CHECK(get_player_coordinat(s.GetGame()) == start);
    s.Advance(0.06, {key});
    if (get_player_coordinat(s.GetGame()) != start) return;
    s.Advance(0.09, {});
  }
  BOOST_ERROR("The player should be able to walk"); // LCOV_EXCL_LINE
}

BOOST_AUTO_TEST_CASE(maziak_session_ends)
{
  Session s{CreateTestSession()};
  BOOST_CHECK_EQUAL(s.GetViewWidth(), 11);
  BOOST_CHECK_EQUAL(s.GetViewHeight(), 11);
  teleport_to(s.GetGame(), MazeSquare::exit);
  s.Advance(1.0, {});
  BOOST_CHECK(s.GetGame().GetState() == GameState::has_won);
}
