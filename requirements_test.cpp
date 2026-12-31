//Tests of the requirements in 'docs/requirements.md',
//except those of the desktop version, which are in 'sfmlmaziakapp_test.cpp'.
//
//Each requirement that is done is tested by one minimal test,
//of which the documentation says which requirement it tests.
//After moving tests, run 'scripts/update_requirements_proof.py'
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <boost/test/unit_test.hpp>

#include "maziakgame.h"
#include "maziakhelper.h"
#include "maziakintgrid.h"
#include "maziakmenudialog.h"
#include "maziaksession.h"
#include "maziakterminal.h"

using namespace ribi::maziak;

namespace {

namespace fs = std::filesystem;

///The folder of the repository, found from the current folder
fs::path GetRepositoryFolder()
{
  fs::path folder{fs::current_path()};
  while (!fs::exists(folder / "docs" / "requirements.md"))
  {
    if (folder == folder.parent_path()) throw std::runtime_error("Run in the repository");
    folder = folder.parent_path();
  }
  return folder;
}

std::string Read(const std::string& filename)
{
  std::ifstream file(GetRepositoryFolder() / filename);
  if (!file) throw std::runtime_error("Cannot read " + filename);
  return std::string(std::istreambuf_iterator<char>(file), {});
}

bool Contains(const std::string& text, const std::string& part)
{
  return text.find(part) != std::string::npos;
}

bool FileContains(const std::string& filename, const std::string& part)
{
  return Contains(Read(filename), part);
}

std::vector<std::string> SplitLines(const std::string& text)
{
  std::vector<std::string> lines;
  std::istringstream stream(text);
  for (std::string line; std::getline(stream, line); ) lines.push_back(line);
  return lines;
}

///A row in a table of requirements
struct Requirement
{
  std::string id;
  std::string text;
  std::string status;
  std::string proof;
};

std::vector<Requirement> ReadRequirements()
{
  std::vector<Requirement> requirements;
  const std::regex row(R"(\| (R[^ ]*) \| (.*) \| ([^|]*) \| ([^|]*) \|)");
  for (const std::string& line: SplitLines(Read("docs/requirements.md")))
  {
    std::smatch match;
    if (std::regex_match(line, match, row))
    {
      requirements.push_back({match[1], match[2], match[3], match[4]});
    }
  }
  return requirements;
}

///The section headings, without '## '
std::vector<std::string> ReadHeadings()
{
  std::vector<std::string> headings;
  for (const std::string& line: SplitLines(Read("docs/requirements.md")))
  {
    if (line.substr(0, 3) == "## ") headings.push_back(line.substr(3));
  }
  return headings;
}

///Where a requirement is tested, as 'filename#Lline', such as 'requirements_test.cpp#L123'
std::multimap<std::string, std::string> FindRequirementTests()
{
  std::multimap<std::string, std::string> tests;
  const std::regex documentation(R"(/// Tests (R[0-9.]*[0-9]): .*)");
  for (const std::string filename: { "requirements_test.cpp", "sfmlmaziakapp_test.cpp" })
  {
    int line_number{0};
    for (const std::string& line: SplitLines(Read(filename)))
    {
      ++line_number;
      std::smatch match;
      if (std::regex_match(line, match, documentation))
      {
        tests.insert({match[1], filename + "#L" + std::to_string(line_number)});
      }
    }
  }
  return tests;
}

///Play in the console, using an input. Returns the output
std::string PlayConsole(Terminal& terminal, const std::string& input)
{
  std::istringstream in(input);
  std::ostringstream out;
  std::streambuf * const old_in{std::cin.rdbuf(in.rdbuf())};
  std::streambuf * const old_out{std::cout.rdbuf(out.rdbuf())};
  terminal.Execute();
  std::cin.rdbuf(old_in);
  std::cin.clear();
  std::cout.rdbuf(old_out);
  return out.str();
}

///Run the program with a command-line argument. Returns the output
std::string RunConsole(const std::string& argument)
{
  std::ostringstream out;
  std::streambuf * const old_out{std::cout.rdbuf(out.rdbuf())};
  MenuDialog().Execute({"maziak", argument});
  std::cout.rdbuf(old_out);
  return out.str();
}

std::vector<Coordinat> GetNeighbors(const Coordinat& c)
{
  return { get_above(c), get_below(c), get_left(c), get_right(c) };
}

///All squares next to a square that are not a wall
std::vector<Coordinat> GetOpenNeighbors(const Maze& maze, const Coordinat& c)
{
  std::vector<Coordinat> open;
  for (const Coordinat& n: GetNeighbors(c))
  {
    if (maze.CanGet(n) && maze.Get(n) != MazeSquare::wall) open.push_back(n);
  }
  return open;
}

///All squares that are not a wall
std::vector<Coordinat> GetOpenSquares(const Maze& maze)
{
  std::vector<Coordinat> open;
  for (int y = 0; y != get_n_rows(maze); ++y)
  {
    for (int x = 0; x != get_n_cols(maze); ++x)
    {
      if (maze.Get(Coordinat(x, y)) != MazeSquare::wall) open.push_back(Coordinat(x, y));
    }
  }
  return open;
}

int CountReachableSquares(const Maze& maze, const Coordinat& start)
{
  std::set<Coordinat> reachable{start};
  std::vector<Coordinat> todo{start};
  while (!todo.empty())
  {
    const Coordinat c{todo.back()};
    todo.pop_back();
    for (const Coordinat& n: GetOpenNeighbors(maze, c))
    {
      if (reachable.insert(n).second) todo.push_back(n);
    }
  }
  return reachable.size();
}

///A big maze, that has multiple of everything
Game CreateBigGame() { return Game{Maze(39, 39, 42)}; }

///Let the player fight an enemy. Returns all sprites of the fight
std::vector<Sprite> Fight(Game& game)
{
  std::vector<Sprite> sprites;
  teleport_to(game, MazeSquare::enemy);
  game.RespondToCurrentSquare();
  while (game.GetState() == GameState::playing && game.GetPlayer().IsFighting())
  {
    sprites.push_back(game.GetSpritePlayer());
    game.RespondToCurrentSquare();
  }
  return sprites;
}

} //~namespace

/// Tests R1.1: All requirements are kept in `docs/requirements.md`
BOOST_AUTO_TEST_CASE(requirements_are_in_a_table_per_section)
{
  const std::string text{Read("docs/requirements.md")};
  BOOST_CHECK(!ReadRequirements().empty());
  const std::regex table_header(R"(\n\| ID \|)");
  const auto n_tables = std::distance(
    std::sregex_iterator(text.begin(), text.end(), table_header), std::sregex_iterator()
  );
  BOOST_CHECK_EQUAL(n_tables, static_cast<int>(ReadHeadings().size()));
}

/// Tests R1.1.1: A table of requirements has the columns 'ID', 'Requirement', 'Status' and 'Proof'
BOOST_AUTO_TEST_CASE(requirements_tables_have_the_same_columns)
{
  for (const std::string& line: SplitLines(Read("docs/requirements.md")))
  {
    if (line.substr(0, 5) != "| ID ") continue;
    BOOST_CHECK_EQUAL(line, "| ID | Requirement | Status | Proof |");
  }
}

/// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
BOOST_AUTO_TEST_CASE(requirements_have_a_valid_status)
{
  for (const Requirement& r: ReadRequirements())
  {
    BOOST_CHECK_MESSAGE(r.status == "Done" || r.status == "To do", r.id);
  }
}

/// Tests R1.1.3: The proof is a test, a screenshot or a closed issue
BOOST_AUTO_TEST_CASE(requirements_have_valid_proof)
{
  const std::regex link(R"(\[[0-9]+\]\(([^)]*)\))");
  const std::regex valid(
    R"(https://github\.com/richelbilderbeek/maziak/(blob/main/[a-z_]*_test\.cpp#L[0-9]+|issues/[0-9]+))"
    R"(|(pics|screenshots)/[A-Za-z0-9_]*\.png)"
  );
  for (const Requirement& r: ReadRequirements())
  {
    std::sregex_iterator i(r.proof.begin(), r.proof.end(), link);
    BOOST_CHECK_MESSAGE(i != std::sregex_iterator(), r.id);
    for (; i != std::sregex_iterator(); ++i)
    {
      BOOST_CHECK_MESSAGE(std::regex_match((*i)[1].str(), valid), r.id);
    }
  }
}

/// Tests R1.1.4: The pieces of proof are numbered
BOOST_AUTO_TEST_CASE(requirements_proof_is_numbered)
{
  const std::regex number(R"(\[([^\]]*)\])");
  for (const Requirement& r: ReadRequirements())
  {
    int expected{0};
    for (std::sregex_iterator i(r.proof.begin(), r.proof.end(), number); i != std::sregex_iterator(); ++i)
    {
      ++expected;
      BOOST_CHECK_MESSAGE((*i)[1].str() == std::to_string(expected), r.id);
    }
  }
}

/// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
BOOST_AUTO_TEST_CASE(requirements_to_do_have_an_issue)
{
  for (const Requirement& r: ReadRequirements())
  {
    BOOST_CHECK_MESSAGE(r.status == "Done" || Contains(r.proof, "/issues/"), r.id);
  }
}

/// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
BOOST_AUTO_TEST_CASE(requirements_have_a_number)
{
  const std::regex number(R"(R[0-9]+\.[0-9]+(\.[0-9]+)?)");
  for (const Requirement& r: ReadRequirements())
  {
    BOOST_CHECK_MESSAGE(std::regex_match(r.id, number), r.id);
  }
}

/// Tests R1.2.1: Each requirement that is done is tested by one test, that says so in its documentation
BOOST_AUTO_TEST_CASE(requirements_are_tested_by_one_test)
{
  const auto tests = FindRequirementTests();
  std::set<std::string> ids;
  for (const Requirement& r: ReadRequirements())
  {
    ids.insert(r.id);
    if (r.status != "Done") continue;
    BOOST_REQUIRE_MESSAGE(tests.count(r.id) == 1, r.id);
    //If this fails, run 'scripts/update_requirements_proof.py'
    BOOST_CHECK_MESSAGE(Contains(r.proof, "/" + tests.find(r.id)->second + ")"), r.id);
  }
  for (const auto& test: tests) BOOST_CHECK_MESSAGE(ids.count(test.first) == 1, test.first);
}

/// Tests R1.3: The sections, requirements and their parts are numbered successively
BOOST_AUTO_TEST_CASE(requirements_are_numbered_successively)
{
  int section{0};
  int place{0};
  int part{0};
  for (const std::string& line: SplitLines(Read("docs/requirements.md")))
  {
    if (line.substr(0, 3) == "## ")
    {
      ++section;
      place = 0;
      BOOST_CHECK_EQUAL(line.find("## " + std::to_string(section) + ". "), 0);
    }
    if (line.substr(0, 3) != "| R" || line.substr(0, 5) == "| Req") continue;
    const std::string id{line.substr(2, line.find(' ', 2) - 2)};
    const bool is_part{std::count(id.begin(), id.end(), '.') == 2};
    part = is_part ? part + 1 : 0;
    if (!is_part) ++place;
    const std::string expected{
      "R" + std::to_string(section) + "." + std::to_string(place)
      + (is_part ? "." + std::to_string(part) : "")
    };
    BOOST_CHECK_EQUAL(id, expected);
  }
}

/// Tests R1.4: When a requirement mentions another section, it links to that section
BOOST_AUTO_TEST_CASE(requirements_link_to_other_sections)
{
  //The links are to sections that exist
  std::set<std::string> anchors;
  for (const std::string& heading: ReadHeadings())
  {
    std::string anchor;
    for (const char c: heading)
    {
      if (std::isalnum(c)) anchor += std::tolower(c);
      if (c == ' ') anchor += '-';
    }
    anchors.insert(anchor);
  }
  const std::regex section_link(R"(\[[^\]]*\]\(#([^)]*)\))");
  //The names of sections, with the number of that section
  const std::map<std::string, std::string> names{
    {"the menu", "R9."}, {"the instructions", "R10."}, {"about screen", "R10."},
    {"the console version", "R13."}
  };
  for (const Requirement& r: ReadRequirements())
  {
    for (std::sregex_iterator i(r.text.begin(), r.text.end(), section_link); i != std::sregex_iterator(); ++i)
    {
      BOOST_CHECK_MESSAGE(anchors.count((*i)[1]) == 1, r.id + ": " + (*i)[1].str());
    }
    std::string without_links{std::regex_replace(r.text, section_link, "")};
    std::transform(without_links.begin(), without_links.end(), without_links.begin(), ::tolower);
    for (const auto& name: names)
    {
      if (r.id.find(name.second) == 0) continue;
      BOOST_CHECK_MESSAGE(!Contains(without_links, name.first), r.id + ": " + name.first);
    }
  }
}

/// Tests R2.1: Maziak is a port of the game Maziak/Maziacs/Mazogs
BOOST_AUTO_TEST_CASE(requirements_game_is_a_port)
{
  BOOST_CHECK(FileContains("docs/history.md", "Maziak/Maziacs/Mazogs"));
}

/// Tests R2.2: The goal of the player is to find the exit of the maze
BOOST_AUTO_TEST_CASE(requirements_goal_is_the_exit)
{
  const Game g{CreateTestGame1()};
  BOOST_CHECK_EQUAL(Count(MazeSquare::exit, g.GetMaze()), 1);
  BOOST_CHECK(g.GetPlayerSquare() != MazeSquare::exit);
}

/// Tests R2.3: The player wins the game when reaching the exit
BOOST_AUTO_TEST_CASE(requirements_exit_wins_the_game)
{
  Game g{CreateTestGame1()};
  teleport_to(g, MazeSquare::exit);
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetState() == GameState::has_won);
}

/// Tests R2.4: The game is over when the player fights an enemy without having a sword
BOOST_AUTO_TEST_CASE(requirements_fight_without_sword_loses_the_game)
{
  Game g{CreateBigGame()};
  Fight(g);
  BOOST_REQUIRE(!g.GetPlayerHasSword());
  Fight(g);
  BOOST_CHECK(g.GetState() == GameState::game_over);
  //The end of the fight can still be shown
  BOOST_CHECK(g.GetSpritePlayer() == Sprite::fight_lost2);
}

/// Tests R2.5: Nothing happens anymore in the maze after the game is won or over
BOOST_AUTO_TEST_CASE(requirements_nothing_happens_after_the_game)
{
  Session s(CreateTestGame1(), 11, 11);
  teleport_to(s.GetGame(), MazeSquare::exit);
  s.Respond({});
  const Coordinat c{get_player_coordinat(s.GetGame())};
  for (const Key key: { Key::up, Key::right, Key::down, Key::left }) s.Respond({key});
  BOOST_CHECK(get_player_coordinat(s.GetGame()) == c);
}

/// Tests R3.1: A maze consists of walls, roads, a start, an exit, swords, prisoners, enemies and a treasure chest
BOOST_AUTO_TEST_CASE(requirements_maze_has_all_squares)
{
  const Maze m(39, 39, 42);
  for (const MazeSquare s: { MazeSquare::start, MazeSquare::exit, MazeSquare::treasure })
  {
    BOOST_CHECK_EQUAL(Count(s, m), 1);
  }
  for (const MazeSquare s: {
    MazeSquare::wall, MazeSquare::empty, MazeSquare::sword, MazeSquare::prisoner, MazeSquare::enemy }
  )
  {
    BOOST_CHECK(Count(s, m) > 1);
  }
}

/// Tests R3.2: A maze is generated randomly. The same random seed gives the same maze
BOOST_AUTO_TEST_CASE(requirements_maze_is_random)
{
  BOOST_CHECK(Maze(19, 19, 1) == Maze(19, 19, 1));
  BOOST_CHECK(!(Maze(19, 19, 1) == Maze(19, 19, 2)));
}

/// Tests R3.3: A maze can be rectangular and the exit can be reached from every road
BOOST_AUTO_TEST_CASE(requirements_exit_can_be_reached)
{
  for (int seed = 0; seed != 10; ++seed)
  {
    const Maze m(39, 15, seed);
    BOOST_CHECK_EQUAL(
      CountReachableSquares(m, FindExit(m)),
      static_cast<int>(GetOpenSquares(m).size())
    );
  }
}

/// Tests R3.4: The width and height of a maze are at least 7, and are 3 more than a multiple of 4
BOOST_AUTO_TEST_CASE(requirements_maze_size)
{
  for (int size = 0; size != 30; ++size)
  {
    BOOST_CHECK_EQUAL(IsValidSize(size), size >= 7 && size % 4 == 3);
  }
}

/// Tests R3.5: Outside of the maze, there are only walls
BOOST_AUTO_TEST_CASE(requirements_outside_are_walls)
{
  const Game g{CreateTestGame1()};
  BOOST_CHECK(g.GetSprites(Coordinat(-1, -1)).back() == Sprite::wall);
  BOOST_CHECK(g.GetSprites(Coordinat(100, 100)).back() == Sprite::wall);
}

/// Tests R3.6: The start, exit, swords, prisoners, enemies and treasure chest are placed at dead ends
BOOST_AUTO_TEST_CASE(requirements_everything_is_at_dead_ends)
{
  const Maze m(39, 39, 42);
  for (const Coordinat& c: GetOpenSquares(m))
  {
    if (m.Get(c) == MazeSquare::empty) continue;
    BOOST_CHECK_EQUAL(GetOpenNeighbors(m, c).size(), 1);
  }
}

/// Tests R3.7: The distance between start and exit is more than 40% of the height of the maze
BOOST_AUTO_TEST_CASE(requirements_start_is_not_close_to_exit)
{
  for (int seed = 0; seed != 50; ++seed)
  {
    const Maze m(19, 19, seed);
    const Coordinat a{FindStart(m)};
    const Coordinat b{FindExit(m)};
    BOOST_CHECK(std::hypot(a.first - b.first, a.second - b.second) > 0.4 * 19.0);
  }
}

/// Tests R3.8: The number of swords, prisoners, enemies and treasure chests
BOOST_AUTO_TEST_CASE(requirements_number_of_things_in_the_maze)
{
  const Maze m(39, 39, 42);
  int n_dead_ends{0};
  for (const Coordinat& c: GetOpenSquares(m))
  {
    if (GetOpenNeighbors(m, c).size() == 1) ++n_dead_ends;
  }
  const int n{n_dead_ends - 2}; //Without the start and exit
  BOOST_CHECK_EQUAL(Count(MazeSquare::sword, m), n / 3);
  BOOST_CHECK_EQUAL(Count(MazeSquare::prisoner, m), n / 10);
  BOOST_CHECK_EQUAL(Count(MazeSquare::enemy, m), n / 4);
  BOOST_CHECK_EQUAL(Count(MazeSquare::treasure, m), 1);
}

/// Tests R4.1: The player starts at the start of the maze
BOOST_AUTO_TEST_CASE(requirements_player_starts_at_start)
{
  BOOST_CHECK(CreateTestGame1().GetPlayerSquare() == MazeSquare::start);
}

/// Tests R4.2: The player starts with a sword
BOOST_AUTO_TEST_CASE(requirements_player_starts_with_sword)
{
  BOOST_CHECK(CreateTestGame1().GetPlayerHasSword());
}

/// Tests R4.3: The player can walk up, down, left and right, one square at a time
BOOST_AUTO_TEST_CASE(requirements_player_walks)
{
  Game g{CreateTestGame1()};
  std::set<Key> walked;
  for (const Coordinat& c: GetOpenSquares(g.GetMaze()))
  {
    if (g.Get(c) == MazeSquare::enemy) continue; //There would be a fight
    const std::vector<Coordinat> neighbors{GetNeighbors(c)};
    const std::vector<Key> keys{ Key::up, Key::down, Key::left, Key::right };
    for (int i = 0; i != 4; ++i)
    {
      if (g.Get(neighbors[i]) != MazeSquare::empty) continue;
      g.SetPlayerPosition(c);
      g.PressKeys({keys[i]});
      BOOST_CHECK(get_player_coordinat(g) == neighbors[i]);
      walked.insert(keys[i]);
    }
  }
  BOOST_CHECK_EQUAL(walked.size(), 4);
}

/// Tests R4.4: The player cannot walk through walls, nor out of the maze
BOOST_AUTO_TEST_CASE(requirements_player_cannot_walk_through_walls)
{
  const Game g{CreateTestGame1()};
  BOOST_CHECK(!g.GetMaze().CanMoveTo(Coordinat(0, 0), false, false)); //A wall
  BOOST_CHECK(!g.GetMaze().CanMoveTo(Coordinat(-1, 0), false, false)); //Outside
}

/// Tests R4.5: The player is animated when walking and stands still otherwise
BOOST_AUTO_TEST_CASE(requirements_player_is_animated)
{
  Game g{CreateBigGame()};
  //Find a place to walk to the right
  for (const Coordinat& c: GetOpenSquares(g.GetMaze()))
  {
    if (g.Get(c) == MazeSquare::enemy) continue; //There would be a fight
    if (g.Get(get_right(c)) != MazeSquare::empty) continue;
    if (g.Get(get_right(get_right(c))) != MazeSquare::empty) continue;
    g.SetPlayerPosition(c);
    break;
  }
  g.PressKeys({Key::right});
  const Sprite step_1{g.GetSpritePlayer()};
  g.PressKeys({Key::right});
  const Sprite step_2{g.GetSpritePlayer()};
  BOOST_CHECK(step_1 != step_2);
  g.PressKeys({});
  BOOST_CHECK(g.GetSpritePlayer() == Sprite::player_look_right_sword);
}

/// Tests R4.6: The player looks different with and without a sword
BOOST_AUTO_TEST_CASE(requirements_player_looks_different_with_sword)
{
  Player p(Coordinat(1, 1));
  const Sprite with_sword{GetSpritePlayer(p)};
  p.SetHasSword(false);
  BOOST_CHECK(GetSpritePlayer(p) != with_sword);
}

/// Tests R5.1: The player takes a sword by walking onto it, after which the sword is gone from the maze
BOOST_AUTO_TEST_CASE(requirements_player_takes_sword)
{
  Game g{CreateBigGame()};
  Fight(g); //Uses up the first sword
  BOOST_REQUIRE(!g.GetPlayerHasSword());
  const int n_swords{Count(MazeSquare::sword, g.GetMaze())};
  teleport_to(g, MazeSquare::sword);
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetPlayerHasSword());
  BOOST_CHECK_EQUAL(Count(MazeSquare::sword, g.GetMaze()), n_swords - 1);
}

/// Tests R5.2: The player can carry one sword
BOOST_AUTO_TEST_CASE(requirements_player_carries_one_sword)
{
  const Maze m{CreateTestGame1().GetMaze()};
  const Coordinat c{FindFirst(m, MazeSquare::sword)};
  BOOST_CHECK(m.CanMoveTo(c, false, false));
  BOOST_CHECK(!m.CanMoveTo(c, true, false));
}

/// Tests R5.3: A sword defeats one enemy, after which the sword is gone
BOOST_AUTO_TEST_CASE(requirements_sword_is_used_once)
{
  Game g{CreateBigGame()};
  BOOST_CHECK(g.GetPlayerHasSword());
  Fight(g);
  BOOST_CHECK(!g.GetPlayerHasSword());
}

/// Tests R6.1: Enemies near the player walk towards the player. All other enemies stand still
BOOST_AUTO_TEST_CASE(requirements_near_enemies_walk)
{
  const int view_size{11};
  Game g{Maze(99, 99, 42)};
  //Put the player two squares away from an enemy, in a straight line
  Coordinat enemy;
  Coordinat between;
  for (const Coordinat& c: GetOpenSquares(g.GetMaze()))
  {
    const Coordinat next{get_right(c)};
    if (g.Get(c) != MazeSquare::enemy || g.Get(next) != MazeSquare::empty) continue;
    if (g.Get(get_right(next)) != MazeSquare::empty) continue;
    enemy = c;
    between = next;
  }
  g.SetPlayerPosition(get_right(between));
  const Maze before{g.GetMaze()};
  g.MakeEnemiesMove(view_size, view_size);
  BOOST_CHECK(g.Get(enemy) == MazeSquare::empty);
  BOOST_CHECK(g.Get(between) == MazeSquare::enemy);
  for (const Coordinat& c: GetOpenSquares(before))
  {
    const bool is_far{
      std::abs(c.first - get_player_x(g)) > view_size + 1
      || std::abs(c.second - get_player_y(g)) > view_size + 1
    };
    if (is_far) BOOST_CHECK(g.Get(c) == before.Get(c));
  }
}

/// Tests R6.2: Enemies are animated
BOOST_AUTO_TEST_CASE(requirements_enemies_are_animated)
{
  const Game g{CreateTestGame1()};
  const Coordinat c{FindFirst(g, MazeSquare::enemy)};
  BOOST_CHECK(g.GetSprites(c, 0, 0) != g.GetSprites(c, 1, 0));
}

/// Tests R6.3: A fight starts when the player walks onto an enemy, after which the enemy is gone from the maze
BOOST_AUTO_TEST_CASE(requirements_fight_starts)
{
  Game g{CreateTestGame1()};
  const int n_enemies{Count(MazeSquare::enemy, g.GetMaze())};
  teleport_to(g, MazeSquare::enemy);
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetPlayer().IsFighting());
  BOOST_CHECK_EQUAL(Count(MazeSquare::enemy, g.GetMaze()), n_enemies - 1);
}

/// Tests R6.4: A player that has a sword wins the fight and the game continues
BOOST_AUTO_TEST_CASE(requirements_fight_with_sword_is_won)
{
  Game g{CreateTestGame1()};
  Fight(g);
  BOOST_CHECK(!g.GetPlayer().IsFighting());
  BOOST_CHECK(g.GetState() == GameState::playing);
}

/// Tests R6.5: A fight is animated, differently for a player with and without a sword
BOOST_AUTO_TEST_CASE(requirements_fight_is_animated)
{
  Game g{CreateBigGame()};
  const std::vector<Sprite> with_sword{Fight(g)};
  const std::vector<Sprite> without_sword{Fight(g)};
  BOOST_CHECK(std::set<Sprite>(with_sword.begin(), with_sword.end()).size() > 1);
  BOOST_CHECK(std::set<Sprite>(without_sword.begin(), without_sword.end()).size() > 1);
  BOOST_CHECK(with_sword != without_sword);
}

/// Tests R6.6: The player cannot walk during a fight
BOOST_AUTO_TEST_CASE(requirements_player_cannot_walk_during_fight)
{
  Game g{CreateTestGame1()};
  teleport_to(g, MazeSquare::enemy);
  g.RespondToCurrentSquare();
  const Coordinat c{get_player_coordinat(g)};
  for (const Key key: { Key::up, Key::right, Key::down, Key::left }) g.PressKeys({key});
  BOOST_CHECK(get_player_coordinat(g) == c);
}

/// Tests R6.8: The player cannot pass an enemy without a fight
BOOST_AUTO_TEST_CASE(requirements_cannot_pass_an_enemy)
{
  const std::vector<Key> keys{ Key::up, Key::down, Key::left, Key::right };
  const Maze maze(39, 39, 42);
  int n_enemies{0};
  int n_corners{0};
  for (const Coordinat& c: GetOpenSquares(maze))
  {
    const std::vector<Coordinat> neighbors{GetNeighbors(c)};
    if (maze.Get(c) == MazeSquare::enemy)
    {
      //An enemy walks onto the player, that tries to walk on
      for (const Coordinat& neighbor: neighbors)
      {
        if (maze.Get(neighbor) != MazeSquare::empty) continue;
        for (const Key key: keys)
        {
          Session s(Game{maze}, 11, 11);
          s.GetGame().SetPlayerPosition(neighbor);
          s.GetGame().MakeEnemiesMove(11, 11);
          if (s.GetGame().GetPlayerSquare() != MazeSquare::enemy) continue;
          s.Respond({key});
          BOOST_CHECK(s.GetGame().GetPlayer().IsFighting());
          BOOST_CHECK(get_player_coordinat(s.GetGame()) == neighbor);
          ++n_enemies;
        }
      }
    }
    else if (maze.Get(c) == MazeSquare::empty)
    {
      //The player walks around a corner with an enemy, using two keys at once
      const Coordinat above{get_above(c)};
      if (maze.Get(above) != MazeSquare::empty) continue;
      if (maze.Get(get_right(above)) != MazeSquare::empty) continue;
      Maze maze_with_enemy{maze};
      maze_with_enemy.Set(above, MazeSquare::enemy);
      Session s(Game{maze_with_enemy}, 11, 11);
      s.GetGame().SetPlayerPosition(c);
      s.Respond({Key::up, Key::right});
      BOOST_CHECK(s.GetGame().GetPlayer().IsFighting());
      BOOST_CHECK(get_player_coordinat(s.GetGame()) == above);
      ++n_corners;
    }
  }
  BOOST_CHECK(n_enemies > 0);
  BOOST_CHECK(n_corners > 0);
}

/// Tests R7.1: A prisoner shows the way to the exit, after which the prisoner is gone from the maze
BOOST_AUTO_TEST_CASE(requirements_prisoner_shows_the_way)
{
  Game g{CreateTestGame1()};
  const int n_prisoners{Count(MazeSquare::prisoner, g.GetMaze())};
  BOOST_CHECK(!g.GetDoShowSolution());
  teleport_to(g, MazeSquare::prisoner);
  g.RespondToCurrentSquare();
  BOOST_CHECK(g.GetDoShowSolution());
  BOOST_CHECK_EQUAL(Count(MazeSquare::prisoner, g.GetMaze()), n_prisoners - 1);
}

/// Tests R7.2: The way to the exit is shown for 5 seconds, or for 20 turns in the console version
BOOST_AUTO_TEST_CASE(requirements_way_is_shown_temporarily)
{
  Session s(CreateTestGame1(), 11, 11);
  teleport_to(s.GetGame(), MazeSquare::prisoner);
  s.Respond({});
  s.Advance(4.9, {});
  BOOST_CHECK(s.GetGame().GetDoShowSolution());
  s.Advance(0.2, {});
  BOOST_CHECK(!s.GetGame().GetDoShowSolution());

  Terminal t{create_test_terminal1()};
  teleport_to(t, MazeSquare::prisoner);
  t.RespondToCurrentSquare();
  for (int i = 0; i != 20; ++i) t.Tick();
  BOOST_CHECK(t.GetGame().GetDoShowSolution());
  t.Tick();
  BOOST_CHECK(!t.GetGame().GetDoShowSolution());
}

/// Tests R7.3: The way to the exit starts at the square where the player freed the prisoner
BOOST_AUTO_TEST_CASE(requirements_way_starts_at_prisoner)
{
  Game g{CreateTestGame1()};
  const Coordinat c{FindFirst(g, MazeSquare::prisoner)};
  g.SetPlayerPosition(c);
  g.RespondToCurrentSquare();
  BOOST_CHECK_EQUAL(g.GetSolution().Get(c), 1);
}

/// Tests R7.4: The player cannot walk onto another prisoner while the way is shown
BOOST_AUTO_TEST_CASE(requirements_one_prisoner_at_a_time)
{
  const Maze m{CreateTestGame1().GetMaze()};
  const Coordinat c{FindFirst(m, MazeSquare::prisoner)};
  BOOST_CHECK(!m.CanMoveTo(c, false, true));
  BOOST_CHECK(m.CanMoveTo(c, false, false));
}

/// Tests R7.5: Prisoners are animated, at another pace than the enemies
BOOST_AUTO_TEST_CASE(requirements_prisoners_are_animated)
{
  const Game g{CreateTestGame1()};
  const Coordinat c{FindFirst(g, MazeSquare::prisoner)};
  BOOST_CHECK(g.GetSprites(c, 0, 0) != g.GetSprites(c, 0, 1));
  Session s(g, 11, 11);
  s.Advance(0.85, {});
  BOOST_CHECK(s.GetPrisonerFrame() != s.GetEnemyFrame());
}

/// Tests R10.2: The about screen shows the version, the copyright, where to download the game and the license
BOOST_AUTO_TEST_CASE(requirements_about_text)
{
  const std::string about{MenuDialog().GetAbout()};
  BOOST_CHECK(Contains(about, "version " + MenuDialog().GetVersion()));
  BOOST_CHECK(Contains(about, "Copyright"));
  BOOST_CHECK(Contains(about, "github.com/richelbilderbeek"));
  BOOST_CHECK(Contains(about, "GPL 3.0"));
}

/// Tests R11.5: The game goes at a speed that a human can follow
BOOST_AUTO_TEST_CASE(requirements_speed_can_be_followed)
{
  //The player walks at most ten squares per second
  Session s(CreateBigGame(), 11, 11);
  int n_steps{0};
  Coordinat previous{get_player_coordinat(s.GetGame())};
  for (int i = 0; i != 100; ++i)
  {
    s.Advance(0.01, {Key::up, Key::right, Key::down, Key::left});
    if (get_player_coordinat(s.GetGame()) != previous) ++n_steps;
    previous = get_player_coordinat(s.GetGame());
  }
  BOOST_CHECK(n_steps <= 10);
}

/// Tests R11.6: The player takes the treasure chest by walking onto it, which has no other effect
BOOST_AUTO_TEST_CASE(requirements_treasure_chest)
{
  Game g{CreateTestGame1()};
  BOOST_CHECK(g.GetSprites(FindFirst(g, MazeSquare::treasure)).back() == Sprite::treasure);
  teleport_to(g, MazeSquare::treasure);
  g.RespondToCurrentSquare();
  BOOST_CHECK_EQUAL(Count(MazeSquare::treasure, g.GetMaze()), 0);
  BOOST_CHECK(g.GetState() == GameState::playing);
  BOOST_CHECK(g.GetPlayerHasSword());
  BOOST_CHECK(!g.GetDoShowSolution());
}

/// Tests R13.1: The game can be played in a console, with the maze drawn as text
BOOST_AUTO_TEST_CASE(requirements_console_shows_maze)
{
  Terminal t{create_test_terminal1()};
  BOOST_CHECK(Contains(PlayConsole(t, "q\n"), "XXXXX"));
}

/// Tests R13.2: The keys are `w`, `a`, `s`, `d` and `q`. Any other key waits
BOOST_AUTO_TEST_CASE(requirements_console_keys)
{
  const std::map<std::string, std::set<Key>> keys{
    {"w", {Key::up}}, {"a", {Key::left}}, {"s", {Key::down}}, {"d", {Key::right}}, {"q", {Key::quit}}
  };
  for (const auto& p: keys)
  {
    std::istringstream in(p.first + "\n");
    std::streambuf * const old_in{std::cin.rdbuf(in.rdbuf())};
    Terminal t{create_test_terminal1()};
    BOOST_CHECK(t.RequestKeys() == p.second);
    std::cin.rdbuf(old_in);
  }
  Terminal t{create_test_terminal1()};
  const Coordinat c{get_player_coordinat(t.GetGame())};
  PlayConsole(t, "x\nq\n");
  BOOST_CHECK(get_player_coordinat(t.GetGame()) == c);
}

/// Tests R13.3: Pressing only enter shows the keys
BOOST_AUTO_TEST_CASE(requirements_console_help)
{
  Terminal t{create_test_terminal1()};
  const std::string output{PlayConsole(t, "\nq\n")};
  for (const std::string line: { "w: move up", "a: move left", "s: move down", "d: move right" })
  {
    BOOST_CHECK_MESSAGE(Contains(output, line), line);
  }
}

/// Tests R13.4: At the end of the game, it shows 'You won the game' or 'GAME OVER'
BOOST_AUTO_TEST_CASE(requirements_console_end)
{
  Terminal won{create_test_terminal1()};
  teleport_to(won, MazeSquare::exit);
  BOOST_CHECK(Contains(PlayConsole(won, "x\nq\n"), "You won the game"));

  Terminal lost{Game{CreateBigGame()}};
  Fight(lost.GetGame());
  teleport_to(lost, MazeSquare::enemy);
  std::string waiting;
  for (int i = 0; i != 20; ++i) waiting += "x\n";
  BOOST_CHECK(Contains(PlayConsole(lost, waiting + "q\n"), "GAME OVER"));
}

/// Tests R13.5: The command-line arguments `--about`, `--help`, `--history` and `--version`
BOOST_AUTO_TEST_CASE(requirements_console_arguments)
{
  BOOST_CHECK(Contains(RunConsole("--about"), "Copyright"));
  BOOST_CHECK(Contains(RunConsole("--help"), "--version"));
  BOOST_CHECK(Contains(RunConsole("--history"), "version 1.0"));
  BOOST_CHECK(Contains(RunConsole("--version"), MenuDialog().GetVersion()));
}

/// Tests R14.1: The code is at <https://github.com/richelbilderbeek/maziak>
BOOST_AUTO_TEST_CASE(requirements_code_location)
{
  BOOST_CHECK(FileContains("zensical.toml", "repo_url = \"https://github.com/richelbilderbeek/maziak\""));
}

/// Tests R14.2: Written in a modern version of C++
BOOST_AUTO_TEST_CASE(requirements_language)
{
  BOOST_CHECK(__cplusplus >= 202002L); //C++20
}

/// Tests R14.3: The game logic is separate from the user interface
BOOST_AUTO_TEST_CASE(requirements_logic_is_separate)
{
  const std::regex user_interface_include(R"(#include [<"](Q[A-Z]|qt|SFML|sfml))");
  for (const auto& file: fs::directory_iterator(GetRepositoryFolder()))
  {
    const std::string filename{file.path().filename().string()};
    if (filename.substr(0, 6) != "maziak") continue;
    BOOST_CHECK_MESSAGE(!std::regex_search(Read(filename), user_interface_include), filename);
  }
}

/// Tests R14.4: The desktop version uses a modern version of SFML, the browser version a modern version of Qt
BOOST_AUTO_TEST_CASE(requirements_libraries)
{
  BOOST_CHECK(FileContains("MaziakDesktopSfml.pro", "-lsfml-graphics"));
  BOOST_CHECK(FileContains("scripts/install_sfml.sh", "version=3."));
  BOOST_CHECK(FileContains(".github/workflows/build_wasm.yaml", "MaziakDesktopQt.pro"));
  BOOST_CHECK(FileContains(".github/workflows/build_wasm.yaml", "version: '6."));
}

/// Tests R14.5: The code compiles without warnings
BOOST_AUTO_TEST_CASE(requirements_no_warnings)
{
  for (const std::string name: { "Console", "ConsoleTest", "DesktopQt", "DesktopQtTest", "DesktopSfml", "DesktopSfmlTest" })
  {
    BOOST_CHECK_MESSAGE(FileContains("Maziak" + name + ".pro", "-Wall -Wextra"), name);
    BOOST_CHECK_MESSAGE(FileContains("Maziak" + name + ".pro", "-Werror"), name);
  }
}

/// Tests R14.7: The game is free software, with the GPL 3.0 license
BOOST_AUTO_TEST_CASE(requirements_license)
{
  BOOST_CHECK(FileContains("LICENSE", "GNU GENERAL PUBLIC LICENSE"));
  BOOST_CHECK(FileContains("LICENSE", "Version 3"));
}

/// Tests R14.8: Maziak has a 100% code coverage
BOOST_AUTO_TEST_CASE(requirements_code_coverage)
{
  //The script measures all programs and fails when the coverage is lower.
  //No line of the code is excluded from being measured
  const std::string script{Read("scripts/measure_coverage.sh")};
  BOOST_CHECK(Contains(script, "--fail-under-line 100"));
  for (const std::string name: { "MaziakConsole", "MaziakDesktopQt", "MaziakDesktopSfml" })
  {
    BOOST_CHECK_MESSAGE(Contains(script, name + " " + name + "Test"), name);
  }
  for (const auto& file: fs::directory_iterator(GetRepositoryFolder()))
  {
    const std::string filename{file.path().filename().string()};
    if (file.path().extension() != ".cpp" && file.path().extension() != ".h") continue;
    if (Contains(filename, "_test.")) continue;
    BOOST_CHECK_MESSAGE(!FileContains(filename, "_EXCL_"), filename);
  }
  //Codecov, that is used for the badge, must measure this in the same way
  BOOST_CHECK(FileContains("codecov.yml", "partials_as_hits: true"));
}

/// Tests R14.9: The root `README.md` gives the commands to build and run the game
BOOST_AUTO_TEST_CASE(requirements_readme_build_and_run)
{
  const std::string text{Read("README.md")};
  BOOST_CHECK(Contains(text, "git clone https://github.com/richelbilderbeek/maziak\ncd maziak"));
  BOOST_CHECK(Contains(text, "\n./docs/scripts/build_and_run.sh\n"));
}

/// Tests R14.10: There is a script `docs/scripts/build_and_run.sh` that builds and runs the game
BOOST_AUTO_TEST_CASE(requirements_build_and_run_script)
{
  const fs::path script{GetRepositoryFolder() / "docs" / "scripts" / "build_and_run.sh"};
  BOOST_REQUIRE(fs::exists(script));
  BOOST_CHECK((fs::status(script).permissions() & fs::perms::owner_exec) != fs::perms::none);
  //A CI script builds and runs the game with it
  BOOST_CHECK(FileContains(".github/workflows/check_build.yaml", "./docs/scripts/build_and_run.sh --profile"));
}

/// Tests R15.1: The game is cross-platform: it runs on Linux and Windows
BOOST_AUTO_TEST_CASE(requirements_platforms)
{
  BOOST_CHECK(FileContains(".github/workflows/build_linux.yaml", "MaziakDesktopSfml.pro"));
  BOOST_CHECK(FileContains(".github/workflows/build_windows.yaml", "MaziakDesktopSfml.pro"));
}

/// Tests R15.2: The game can be played in a web browser
BOOST_AUTO_TEST_CASE(requirements_browser)
{
  BOOST_CHECK(FileContains("docs/play.md", "<iframe"));
}

/// Tests R15.3: The game can be played on itch.io
BOOST_AUTO_TEST_CASE(requirements_itch)
{
  BOOST_CHECK(FileContains("docs/devlog.md", "https://richelbilderbeek.itch.io/maziak"));
}

/// Tests R15.4: Every change to the game is uploaded to itch.io automatically
BOOST_AUTO_TEST_CASE(requirements_itch_upload)
{
  const std::string workflow{Read(".github/workflows/release_itch.yaml")};
  BOOST_CHECK(Contains(workflow, "workflow_run:"));
  BOOST_CHECK(Contains(workflow, "butler"));
}

/// Tests R15.5: A new release is created when a version tag is pushed
BOOST_AUTO_TEST_CASE(requirements_release)
{
  const std::string workflow{Read(".github/workflows/release.yaml")};
  for (const std::string part: { "tags:", "check_version:", "build_linux:", "build_windows:", "build_wasm:", "gh release create" })
  {
    BOOST_CHECK_MESSAGE(Contains(workflow, part), part);
  }
}

/// Tests R16.1: A CI script checks that the game builds and that its tests pass
BOOST_AUTO_TEST_CASE(requirements_ci_tests)
{
  BOOST_CHECK(FileContains(".github/workflows/check_build.yaml", "./scripts/measure_coverage.sh"));
  const std::string script{Read("scripts/measure_coverage.sh")};
  for (const std::string name: { "MaziakConsoleTest", "MaziakDesktopQtTest", "MaziakDesktopSfmlTest" })
  {
    BOOST_CHECK_MESSAGE(Contains(script, "/" + name + "/" + name + "\""), name);
  }
}

/// Tests R16.2: A CI script checks that the code coverage is 100%
BOOST_AUTO_TEST_CASE(requirements_ci_coverage)
{
  BOOST_CHECK(FileContains(".github/workflows/check_build.yaml", "Measure code coverage, fail if below 100%"));
}

/// Tests R16.3: A CI script checks that the browser version starts
BOOST_AUTO_TEST_CASE(requirements_ci_browser)
{
  BOOST_CHECK(FileContains(".github/workflows/build_wasm.yaml", "Check that the game starts in a browser"));
}

/// Tests R16.4: A CI script checks the style of all Markdown files
BOOST_AUTO_TEST_CASE(requirements_ci_markdown)
{
  BOOST_CHECK(FileContains(".github/workflows/check_markdown.yaml", "markdownlint"));
}

/// Tests R16.5: A CI script checks the spelling of all Markdown files
BOOST_AUTO_TEST_CASE(requirements_ci_spelling)
{
  BOOST_CHECK(FileContains(".github/workflows/check_spelling.yaml", "pyspelling"));
}

/// Tests R16.6: A CI script checks for broken links
BOOST_AUTO_TEST_CASE(requirements_ci_links)
{
  BOOST_CHECK(FileContains(".github/workflows/check_links.yaml", "link-check"));
}

/// Tests R16.7: The game's code coverage is displayed as a badge in the root `README.md` file
BOOST_AUTO_TEST_CASE(requirements_readme_coverage_badge)
{
  BOOST_CHECK(FileContains("README.md", "codecov.io/gh/richelbilderbeek/"));
  BOOST_CHECK(FileContains("README.md", "badge.svg"));
}

/// Tests R17.1: There is a Zensical website about the game, that is updated by a CI script
BOOST_AUTO_TEST_CASE(requirements_website)
{
  BOOST_CHECK(FileContains(".github/workflows/create_zensical_website.yaml", "zensical build"));
}

/// Tests R17.2: The 'Play' page has the game and tells which keys to use
BOOST_AUTO_TEST_CASE(requirements_play_page)
{
  BOOST_CHECK(FileContains("docs/play.md", "<iframe"));
  BOOST_CHECK(FileContains("docs/play.md", "arrow keys"));
}

/// Tests R17.3: The 'Screenshots' page has screenshots of the current and older versions
BOOST_AUTO_TEST_CASE(requirements_screenshots_page)
{
  BOOST_CHECK(FileContains("docs/screenshots.md", "version " + MenuDialog().GetVersion()));
  BOOST_CHECK(FileContains("docs/screenshots.md", "GameMaziak_1_0.png"));
}

/// Tests R17.4: The 'History' page has the history of the game and links to the original game
BOOST_AUTO_TEST_CASE(requirements_history_page)
{
  BOOST_CHECK(FileContains("docs/history.md", "- 1987: "));
  BOOST_CHECK(FileContains("docs/history.md", "](http"));
}

/// Tests R17.5: The 'Devlog' page has the posts of the devlog on itch.io, newest first
BOOST_AUTO_TEST_CASE(requirements_devlog_page)
{
  std::vector<std::string> dates;
  const std::regex post(R"(([0-9]{4}-[0-9]{2}-[0-9]{2})\. .*)");
  for (const std::string& line: SplitLines(Read("docs/devlog.md")))
  {
    std::smatch match;
    if (std::regex_match(line, match, post)) dates.push_back(match[1]);
  }
  BOOST_CHECK(!dates.empty());
  BOOST_CHECK(std::is_sorted(dates.rbegin(), dates.rend()));
}

/// Tests R17.6: The visitors of each page are counted with GoatCounter
BOOST_AUTO_TEST_CASE(requirements_visitors_are_counted)
{
  BOOST_CHECK(FileContains("zensical.toml", "javascripts/goatcounter.js"));
  BOOST_CHECK(FileContains("docs/javascripts/goatcounter.js", "goatcounter.com"));
}

/// Tests R17.7: The website matches the theme of the game and uses in-game sprites
BOOST_AUTO_TEST_CASE(requirements_website_theme)
{
  BOOST_CHECK(FileContains("zensical.toml", "stylesheets/maziak.css"));
  const std::string style{Read("docs/stylesheets/maziak.css")};
  std::set<std::string> pictures;
  const std::regex picture(R"(\.\./(pics/[A-Za-z0-9]*\.png))");
  for (std::sregex_iterator i(style.begin(), style.end(), picture); i != std::sregex_iterator(); ++i)
  {
    pictures.insert((*i)[1]);
  }
  BOOST_CHECK(pictures.size() > 5);
  for (const std::string& p: pictures)
  {
    BOOST_CHECK_MESSAGE(fs::exists(GetRepositoryFolder() / "docs" / p), p);
    BOOST_CHECK_MESSAGE(FileContains("Maziak.qrc", p), p); //It is an in-game picture
  }
}

/// Tests R17.8: The website must have a logo, that is the main character
BOOST_AUTO_TEST_CASE(requirements_website_logo)
{
  BOOST_CHECK(FileContains("zensical.toml", "logo = \"pics/Logo.png\""));
  BOOST_CHECK(fs::exists(GetRepositoryFolder() / "docs" / "pics" / "Logo.png"));
}

/// Tests R17.9: The screenshots, except for the historic ones, are of the current version of the game
BOOST_AUTO_TEST_CASE(requirements_screenshots_are_current)
{
  //If this fails, run 'scripts/create_screenshots.sh' and use the new screenshots
  std::string version{MenuDialog().GetVersion()};
  std::replace(version.begin(), version.end(), '.', '_');
  const std::regex screenshot(R"(screenshots/([A-Za-z0-9_]*)\.png)");
  int n_screenshots{0};
  for (const auto& file: fs::directory_iterator(GetRepositoryFolder() / "docs"))
  {
    const std::string filename{file.path().filename().string()};
    if (file.path().extension() != ".md" || filename == "screenshots.md") continue;
    const std::string text{Read("docs/" + filename)};
    for (std::sregex_iterator i(text.begin(), text.end(), screenshot); i != std::sregex_iterator(); ++i)
    {
      const std::string name{(*i)[1]};
      const bool is_current{
        name.size() > version.size() && name.substr(name.size() - version.size()) == version
      };
      BOOST_CHECK_MESSAGE(is_current, filename + ": " + name);
      BOOST_CHECK_MESSAGE(fs::exists(GetRepositoryFolder() / "docs" / (*i)[0].str()), name);
      ++n_screenshots;
    }
    //These are old screenshots
    BOOST_CHECK(!Contains(text, "pics/Game.png") && !Contains(text, "pics/Menu.png"));
  }
  BOOST_CHECK(n_screenshots > 0);
}

/// Tests R17.10: The website describes how to build and run the game
BOOST_AUTO_TEST_CASE(requirements_website_build_and_run)
{
  BOOST_CHECK(FileContains("zensical.toml", "\"build.md\""));
  BOOST_CHECK(FileContains("docs/build.md", "\n./docs/scripts/build_and_run.sh\n"));
}
