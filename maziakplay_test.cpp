#include "maziakgame.h"
#include "maziakmenudialog.h"
#include "maziakterminal.h"

#include <iostream>
#include <random>
#include <set>
#include <stdexcept>
#include <sstream>

#include <boost/test/unit_test.hpp>

using namespace ribi::maziak;

namespace {

///Lets std::cin read from a string and collects std::cout
struct Console
{
  explicit Console(const std::string& input = "")
    : m_in(input),
      m_out{},
      m_old_in{std::cin.rdbuf(m_in.rdbuf())},
      m_old_out{std::cout.rdbuf(m_out.rdbuf())}
  {
  }
  Console(const Console&) = delete;
  Console& operator=(const Console&) = delete;
  ~Console()
  {
    std::cin.rdbuf(m_old_in);
    std::cin.clear();
    std::cout.rdbuf(m_old_out);
  }
  std::string GetOutput() const { return m_out.str(); }

  private:
  std::istringstream m_in;
  std::ostringstream m_out;
  std::streambuf * const m_old_in;
  std::streambuf * const m_old_out;
};

///Walk in all directions, collecting the sprites of the player
void WalkAround(Game& g)
{
  for (const Key key: { Key::up, Key::right, Key::down, Key::left })
  {
    for (int i = 0; i != 20; ++i)
    {
      g.PressKeys({key});
      g.GetSpritePlayer();
    }
    g.PressKeys({});
    g.GetSpritePlayer();
  }
  g.PressKeys({Key::none});
  g.PressKeys({Key::quit});
}

} //~namespace

BOOST_AUTO_TEST_CASE(maziak_player_walks_around_with_and_without_sword)
{
  Game g{CreateTestGame1()};
  WalkAround(g);
  teleport_to(g, MazeSquare::sword);
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetPlayerHasSword());
  WalkAround(g);
  //With a sword, a player cannot walk on another sword
  BOOST_CHECK(!g.GetMaze().CanMoveTo(FindFirst(g.GetMaze(), MazeSquare::sword), true, false));
  //With the solution shown, a player cannot walk on a prisoner
  BOOST_CHECK(!g.GetMaze().CanMoveTo(FindFirst(g.GetMaze(), MazeSquare::prisoner), false, true));
  BOOST_CHECK(g.GetMaze().CanMoveTo(FindFirst(g.GetMaze(), MazeSquare::prisoner), false, false));
  //Outside of the maze
  BOOST_CHECK(!g.GetMaze().CanMoveTo(Coordinat(-1, 1), false, false));
  BOOST_CHECK(!g.GetMaze().CanMoveTo(Coordinat(1, -1), false, false));
  BOOST_CHECK(!g.GetMaze().CanMoveTo(Coordinat(1, 1000), false, false));
  BOOST_CHECK(!g.GetMaze().CanMoveTo(Coordinat(1000, 1), false, false));
}

BOOST_AUTO_TEST_CASE(maziak_fights_have_an_animation_with_and_without_sword)
{
  for (const bool has_sword: { true, false })
  {
    Game g{CreateTestGame1()};
    if (has_sword)
    {
      teleport_to(g, MazeSquare::sword);
      g.RespondToCurrentSquare();
    }
    teleport_to(g, MazeSquare::enemy);
    for (int i = 0; i != 20; ++i)
    {
      g.RespondToCurrentSquare();
      g.GetSpritePlayer();
      //Keys are ignored while fighting
      g.PressKeys({Key::up});
    }
    BOOST_CHECK(g.GetState() == GameState::playing);
    //The sword is used up in the first fight, so the second fight is lost
    teleport_to(g, MazeSquare::enemy);
    for (int i = 0; i != 20; ++i) g.RespondToCurrentSquare();
    BOOST_CHECK(g.GetState() == GameState::game_over);
    //Nothing happens after the game is over
    g.RespondToCurrentSquare();
  }
}

BOOST_AUTO_TEST_CASE(maziak_reaching_the_exit_wins_the_game)
{
  Game g{CreateTestGame1()};
  teleport_to(g, MazeSquare::exit);
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetState() == GameState::has_won);
  //Nothing happens after the game is won
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetState() == GameState::has_won);
  BOOST_CHECK_EQUAL(get_player_x(g), FindFirst(g.GetMaze(), MazeSquare::exit).first);
  BOOST_CHECK_EQUAL(get_player_y(g), FindFirst(g.GetMaze(), MazeSquare::exit).second);
}

BOOST_AUTO_TEST_CASE(maziak_terminal_shows_end_of_game)
{
  {
    Terminal t{create_test_terminal1()};
    teleport_to(t, MazeSquare::exit);
    t.RespondToCurrentSquare();
    BOOST_CHECK(to_str(t).find("You won") != std::string::npos);
  }
  {
    Terminal t{create_test_terminal1()};
    for (int enemy = 0; enemy != 2; ++enemy)
    {
      teleport_to(t, MazeSquare::enemy);
      for (int i = 0; i != 20; ++i) t.RespondToCurrentSquare();
    }
    BOOST_CHECK(to_str(t).find("GAME OVER") != std::string::npos);
  }
}

BOOST_AUTO_TEST_CASE(maziak_terminal_is_played_until_quit)
{
  //An empty line shows the help, unknown characters wait
  Console console("dsaw\n\nx\nq\n");
  Terminal t{create_test_terminal1()};
  t.Execute();
  BOOST_CHECK(console.GetOutput().find("Please enter") != std::string::npos);
  BOOST_CHECK(console.GetOutput().find("a: move left") != std::string::npos);
  BOOST_CHECK(console.GetOutput().find("d: move right") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(maziak_terminal_is_played_until_end_of_input)
{
  Console console("d\n");
  Terminal t{create_test_terminal1()};
  t.Execute();
}

BOOST_AUTO_TEST_CASE(maziak_terminal_is_played_until_the_game_is_won)
{
  //Each step, the player is put at the exit
  Console console("x\n");
  Terminal t{create_test_terminal1()};
  teleport_to(t, MazeSquare::exit);
  t.Execute();
  BOOST_CHECK(console.GetOutput().find("You won") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(maziak_menu_dialog_handles_arguments)
{
  MenuDialog d;
  const char * const argv[] = { "maziak", "--version" };
  const std::vector<std::string> args{MenuDialog::ConvertArguments(2, argv)};
  for (const char * const arg: { "--about", "-i", "--version", "--nonsense" })
  {
    Console console;
    BOOST_CHECK_EQUAL(d.Execute({"maziak", arg}), 0);
    BOOST_CHECK(!console.GetOutput().empty());
  }
  {
    Console console;
    BOOST_CHECK_EQUAL(d.Execute(args), 0);
    BOOST_CHECK_EQUAL(console.GetOutput(), d.GetVersion() + "\n");
  }
  {
    //Without arguments, the game is played
    Console console("q\n");
    BOOST_CHECK_EQUAL(d.Execute({"maziak"}), 0);
  }
}

BOOST_AUTO_TEST_CASE(maziak_player_walks_randomly_through_the_maze)
{
  Game g{CreateTestGame1()};
  std::mt19937 rng(42);
  const std::vector<Key> keys = { Key::up, Key::right, Key::down, Key::left };
  for (int i = 0; i != 10000; ++i)
  {
    g.PressKeys({keys[rng() % 4]});
    g.GetSpritePlayer();
  }
}

BOOST_AUTO_TEST_CASE(maziak_floor_shows_the_solution)
{
  Game g{CreateTestGame1()};
  BOOST_CHECK(g.GetSpriteFloor(Coordinat(-1, -1)) == Sprite::wall);
  g.SetDoShowSolution(true);
  int n_path{0};
  for (int y = 0; y != get_n_rows(g.GetMaze()); ++y)
  {
    for (int x = 0; x != get_n_cols(g.GetMaze()); ++x)
    {
      if (g.GetSpriteFloor(Coordinat(x, y)) == Sprite::path) ++n_path;
    }
  }
  BOOST_CHECK(n_path > 0);
}

BOOST_AUTO_TEST_CASE(maziak_solutions_go_in_all_directions)
{
  //From every square that can reach the exit, the path to the exit is shown
  Game g{CreateTestGame1()};
  const Maze& m{g.GetMaze()};
  std::set<Coordinat> reachable{FindExit(m)};
  std::vector<Coordinat> todo{FindExit(m)};
  while (!todo.empty())
  {
    const Coordinat c{todo.back()};
    todo.pop_back();
    for (const Coordinat& n: { get_above(c), get_below(c), get_left(c), get_right(c) })
    {
      if (!m.CanGet(n) || m.Get(n) == MazeSquare::wall || reachable.count(n)) continue;
      reachable.insert(n);
      todo.push_back(n);
    }
  }
  for (const Coordinat& c: reachable)
  {
    g.SetPlayerPosition(c);
    g.SetDoShowSolution(true);
  }
  BOOST_CHECK(reachable.size() > 10);
}

BOOST_AUTO_TEST_CASE(maziak_many_mazes_can_be_created)
{
  for (int seed = 0; seed != 100; ++seed)
  {
    const Maze m(11, 11, seed);
    BOOST_CHECK(m.Get(FindStart(m)) == MazeSquare::start);
  }
}

BOOST_AUTO_TEST_CASE(maziak_find_first_throws_if_absent)
{
  Game g{CreateTestGame1()};
  Maze m{g.GetMaze()};
  BOOST_CHECK_THROW(
    while (true) m.Set(FindFirst(m, MazeSquare::sword), MazeSquare::empty),
    std::invalid_argument
  );
}

BOOST_AUTO_TEST_CASE(maziak_terminal_shows_the_solution_temporarily_when_played)
{
  //Waiting at the square of the prisoner
  for (const int n_turns: { 1, 19, 21 })
  {
    std::string input;
    for (int i = 0; i != n_turns; ++i) input += "x\n";
    Console console(input);
    Terminal t{create_test_terminal1()};
    teleport_to(t, MazeSquare::prisoner);
    t.Execute();
    BOOST_CHECK_EQUAL(t.GetGame().GetDoShowSolution(), n_turns <= 20);
  }
}

BOOST_AUTO_TEST_CASE(maziak_console_game_has_a_new_maze_each_time)
{
  //The first maze shown differs between games.
  //As only a part of the maze is visible, play multiple games
  std::set<std::string> outputs;
  for (int i = 0; i != 10; ++i)
  {
    Console console("q\n");
    MenuDialog().Execute({"maziak"});
    outputs.insert(console.GetOutput());
  }
  BOOST_CHECK(outputs.size() > 1);
}

BOOST_AUTO_TEST_CASE(maziak_player_takes_the_treasure)
{
  Game g{CreateTestGame1()};
  BOOST_CHECK_EQUAL(Count(MazeSquare::treasure, g.GetMaze()), 1);
  const Coordinat c{FindFirst(g, MazeSquare::treasure)};
  BOOST_CHECK(g.GetSprites(c).back() == Sprite::treasure);
  teleport_to(g, MazeSquare::treasure);
  g.RespondToCurrentSquare();
  BOOST_CHECK_EQUAL(Count(MazeSquare::treasure, g.GetMaze()), 0);
  BOOST_CHECK(g.GetState() == GameState::playing);
}

BOOST_AUTO_TEST_CASE(maziak_wide_and_high_mazes_can_be_played)
{
  for (const auto& size: { Coordinat(39, 7), Coordinat(7, 39), Coordinat(19, 15) })
  {
    for (int seed = 0; seed != 20; ++seed)
    {
      const Maze m(size.first, size.second, seed);
      //Each square is either a wall or can reach the exit
      std::set<Coordinat> reachable{FindExit(m)};
      std::vector<Coordinat> todo{FindExit(m)};
      while (!todo.empty())
      {
        const Coordinat c{todo.back()};
        todo.pop_back();
        for (const Coordinat& n: { get_above(c), get_below(c), get_left(c), get_right(c) })
        {
          if (!m.CanGet(n) || m.Get(n) == MazeSquare::wall || reachable.count(n)) continue;
          reachable.insert(n);
          todo.push_back(n);
        }
      }
      const int n_squares{size.first * size.second};
      BOOST_CHECK_EQUAL(static_cast<int>(reachable.size()), n_squares - Count(MazeSquare::wall, m));
      Game g{m};
      for (int i = 0; i != 20; ++i) g.MakeEnemiesMove(100, 100);
    }
  }
}
