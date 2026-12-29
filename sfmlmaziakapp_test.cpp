#include "sfmlmaziakapp.h"

#include <cstdlib>
#include <stdexcept>

#define BOOST_TEST_DYN_LINK // Defines a main function
#define BOOST_TEST_MODULE maziak_sfml_tests
#include <boost/test/unit_test.hpp>

using namespace ribi::maziak;

//These tests need a screen, use for example 'xvfb-run' when there is none.
//If the environment variable MAZIAK_SCREENSHOTS is set to a folder,
//the screenshots are saved there

namespace {

SfmlApp CreateApp(const int rng_seed = 42)
{
  return SfmlApp(FindResourcesFolder("."), rng_seed);
}

void Press(SfmlApp& app, const sf::Keyboard::Key key)
{
  sf::Event event;
  event.type = sf::Event::KeyPressed;
  event.key.code = key;
  app.HandleEvent(event);
}

void Release(SfmlApp& app, const sf::Keyboard::Key key)
{
  sf::Event event;
  event.type = sf::Event::KeyReleased;
  event.key.code = key;
  app.HandleEvent(event);
}

void Click(SfmlApp& app, const MenuItem item)
{
  //The window has the size of the menu
  const sf::FloatRect rect{GetMenuItemRect(item)};
  sf::Event event;
  event.type = sf::Event::MouseButtonPressed;
  event.mouseButton.button = sf::Mouse::Left;
  event.mouseButton.x = rect.left + (rect.width / 2.0f);
  event.mouseButton.y = rect.top + (rect.height / 2.0f);
  app.HandleEvent(event);
}

///Draw the screen and count its colors
int DrawAndCountColors(SfmlApp& app, const std::string& name)
{
  //Capture before the next draw, so draw twice to fill all buffers
  app.Draw();
  app.Draw();
  sf::Texture texture;
  texture.create(app.GetWindow().getSize().x, app.GetWindow().getSize().y);
  texture.update(app.GetWindow());
  const sf::Image image{texture.copyToImage()};
  if (const char * const folder = std::getenv("MAZIAK_SCREENSHOTS"))
  {
    image.saveToFile(std::string(folder) + "/" + name + ".png");
  }
  std::set<sf::Uint32> colors;
  for (unsigned int y = 0; y != image.getSize().y; ++y)
  {
    for (unsigned int x = 0; x != image.getSize().x; ++x)
    {
      colors.insert(image.getPixel(x, y).toInteger());
    }
  }
  return colors.size();
}

} //~namespace

BOOST_AUTO_TEST_CASE(sfml_menu_selects_difficulty_with_keyboard)
{
  SfmlApp app{CreateApp()};
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
  Press(app, sf::Keyboard::Up);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
  BOOST_CHECK(DrawAndCountColors(app, "menu_easy") >= 3);
  Press(app, sf::Keyboard::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::medium);
  BOOST_CHECK(DrawAndCountColors(app, "menu_medium") >= 3);
  Press(app, sf::Keyboard::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::hard);
  BOOST_CHECK(DrawAndCountColors(app, "menu_hard") >= 3);
  Press(app, sf::Keyboard::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::hard);
  Press(app, sf::Keyboard::Up);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::medium);
}

BOOST_AUTO_TEST_CASE(sfml_menu_items_can_be_clicked)
{
  SfmlApp app{CreateApp()};
  Click(app, MenuItem::hard);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::hard);
  Click(app, MenuItem::medium);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::medium);
  Click(app, MenuItem::easy);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
  Click(app, MenuItem::instructions);
  BOOST_CHECK(app.GetScreen() == Screen::instructions);
  Click(app, MenuItem::quit); //Any click closes the instructions
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Click(app, MenuItem::about);
  BOOST_CHECK(app.GetScreen() == Screen::about);
  Click(app, MenuItem::quit); //Any click closes the about screen
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Click(app, MenuItem::start);
  BOOST_CHECK(app.GetScreen() == Screen::maze);
  Press(app, sf::Keyboard::Escape);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Click(app, MenuItem::quit);
  BOOST_CHECK(!app.GetWindow().isOpen());
}

BOOST_AUTO_TEST_CASE(sfml_menu_keys)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::I);
  BOOST_CHECK(app.GetScreen() == Screen::instructions);
  BOOST_CHECK(DrawAndCountColors(app, "instructions") >= 3);
  Press(app, sf::Keyboard::Space);
  Press(app, sf::Keyboard::A);
  BOOST_CHECK(app.GetScreen() == Screen::about);
  BOOST_CHECK(DrawAndCountColors(app, "about") >= 3);
  Press(app, sf::Keyboard::Space);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Press(app, sf::Keyboard::Q);
  BOOST_CHECK(!app.GetWindow().isOpen());
}

BOOST_AUTO_TEST_CASE(sfml_maze_is_full_screen_and_player_walks)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::S);
  BOOST_CHECK(app.GetScreen() == Screen::maze);
  BOOST_CHECK_EQUAL(app.GetWindow().getSize().x, sf::VideoMode::getDesktopMode().width);
  BOOST_CHECK_EQUAL(app.GetWindow().getSize().y, sf::VideoMode::getDesktopMode().height);
  BOOST_CHECK_EQUAL(get_n_cols(app.GetSession().GetGame()), 19);
  BOOST_CHECK(DrawAndCountColors(app, "maze") >= 3);
  const Coordinat start{get_player_coordinat(app.GetSession().GetGame())};
  bool has_walked{false};
  for (const auto key: { sf::Keyboard::Up, sf::Keyboard::Right, sf::Keyboard::Down, sf::Keyboard::Left })
  {
    Press(app, key);
    Release(app, key);
    if (get_player_coordinat(app.GetSession().GetGame()) != start) has_walked = true;
  }
  BOOST_CHECK(has_walked);
  //Without a key pressed, the player stands still
  const Coordinat here{get_player_coordinat(app.GetSession().GetGame())};
  app.Advance(0.5);
  BOOST_CHECK(get_player_coordinat(app.GetSession().GetGame()) == here);
}

BOOST_AUTO_TEST_CASE(sfml_each_game_has_a_new_maze)
{
  SfmlApp app{CreateApp(-1)};
  Press(app, sf::Keyboard::S);
  const Maze a{app.GetSession().GetGame().GetMaze()};
  Press(app, sf::Keyboard::Escape);
  Press(app, sf::Keyboard::S);
  const Maze b{app.GetSession().GetGame().GetMaze()};
  BOOST_CHECK(!(a == b));
}

BOOST_AUTO_TEST_CASE(sfml_solution_is_shown_temporarily)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::S);
  teleport_to(app.GetSession().GetGame(), MazeSquare::prisoner);
  app.Advance(0.2);
  BOOST_CHECK(app.GetSession().GetGame().GetDoShowSolution());
  BOOST_CHECK(DrawAndCountColors(app, "solution") >= 3);
  app.Advance(5.1);
  BOOST_CHECK(!app.GetSession().GetGame().GetDoShowSolution());
}

BOOST_AUTO_TEST_CASE(sfml_treasure_is_shown)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::S);
  Game& game{app.GetSession().GetGame()};
  const Coordinat c{FindFirst(game, MazeSquare::treasure)};
  for (const Coordinat& n: { get_above(c), get_below(c), get_left(c), get_right(c) })
  {
    if (game.GetMaze().Get(n) != MazeSquare::wall) game.SetPlayerPosition(n);
  }
  BOOST_CHECK(DrawAndCountColors(app, "treasure") >= 3);
}

BOOST_AUTO_TEST_CASE(sfml_game_won_screen_is_animated_and_can_be_closed)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::S);
  teleport_to(app.GetSession().GetGame(), MazeSquare::exit);
  app.Advance(0.2);
  BOOST_CHECK(app.GetScreen() == Screen::game_won);
  BOOST_CHECK_EQUAL(app.GetCheeringFrame(), 0);
  BOOST_CHECK(DrawAndCountColors(app, "game_won_1") >= 3);
  app.Advance(0.5);
  BOOST_CHECK_EQUAL(app.GetCheeringFrame(), 1);
  BOOST_CHECK(DrawAndCountColors(app, "game_won_2") >= 3);
  Press(app, sf::Keyboard::Space);
  BOOST_CHECK(app.GetScreen() == Screen::game_won);
  app.Advance(2.5);
  Press(app, sf::Keyboard::Space);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
}

BOOST_AUTO_TEST_CASE(sfml_game_over_screen)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::S);
  for (int i = 0; i != 2; ++i)
  {
    teleport_to(app.GetSession().GetGame(), MazeSquare::enemy);
    app.Advance(0.1);
    if (i == 0) DrawAndCountColors(app, "fight");
    for (int j = 0; j != 20; ++j) app.Advance(0.1);
  }
  BOOST_CHECK(app.GetScreen() == Screen::game_over);
  BOOST_CHECK(DrawAndCountColors(app, "game_over") >= 3);
}

BOOST_AUTO_TEST_CASE(sfml_resources_must_be_present)
{
  BOOST_CHECK_THROW(SfmlApp("/nonsense"), std::runtime_error);
}
