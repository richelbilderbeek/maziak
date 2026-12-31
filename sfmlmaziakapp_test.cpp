#include "sfmlmaziakapp.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#define BOOST_TEST_DYN_LINK // Defines a main function
#define BOOST_TEST_MODULE maziak_sfml_tests
#include <boost/test/unit_test.hpp>

using namespace ribi::maziak;

//No sound card is needed: without one, SFML plays the music silently.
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
  sf::Event::KeyPressed event;
  event.code = key;
  app.HandleEvent(event);
}

void Release(SfmlApp& app, const sf::Keyboard::Key key)
{
  sf::Event::KeyReleased event;
  event.code = key;
  app.HandleEvent(event);
}

void Click(SfmlApp& app, const MenuItem item)
{
  //The window has the size of the menu
  const sf::FloatRect rect{GetMenuItemRect(item)};
  sf::Event::MouseButtonPressed event;
  event.button = sf::Mouse::Button::Left;
  event.position = sf::Vector2i(rect.getCenter());
  app.HandleEvent(event);
}

///Draw the screen and count its colors
int DrawAndCountColors(SfmlApp& app, const std::string& name)
{
  //Capture before the next draw, so draw twice to fill all buffers
  app.Draw();
  app.Draw();
  sf::Texture texture(app.GetWindow().getSize());
  texture.update(app.GetWindow());
  const sf::Image image{texture.copyToImage()};
  if (const char * const folder = std::getenv("MAZIAK_SCREENSHOTS"))
  {
    BOOST_CHECK(image.saveToFile(std::string(folder) + "/" + name + ".png"));
  }
  std::set<std::uint32_t> colors;
  for (unsigned int y = 0; y != image.getSize().y; ++y)
  {
    for (unsigned int x = 0; x != image.getSize().x; ++x)
    {
      colors.insert(image.getPixel(sf::Vector2u(x, y)).toInteger());
    }
  }
  return colors.size();
}

sf::Image GetScreenshot(SfmlApp& app)
{
  app.Draw();
  app.Draw();
  sf::Texture texture(app.GetWindow().getSize());
  texture.update(app.GetWindow());
  return texture.copyToImage();
}

///The colors in a part of a screenshot
std::set<std::uint32_t> GetColors(const sf::Image& image, const sf::FloatRect& rect)
{
  std::set<std::uint32_t> colors;
  for (int y = rect.position.y; y < rect.position.y + rect.size.y; ++y)
  {
    for (int x = rect.position.x; x < rect.position.x + rect.size.x; ++x)
    {
      colors.insert(image.getPixel(sf::Vector2u(x, y)).toInteger());
    }
  }
  return colors;
}

///Is a part of two screenshots the same?
bool IsSame(const sf::Image& a, const sf::Image& b, const sf::FloatRect& rect)
{
  for (int y = rect.position.y; y < rect.position.y + rect.size.y; ++y)
  {
    for (int x = rect.position.x; x < rect.position.x + rect.size.x; ++x)
    {
      if (a.getPixel(sf::Vector2u(x, y)) != b.getPixel(sf::Vector2u(x, y))) return false;
    }
  }
  return true;
}

///The complete menu
sf::FloatRect GetMenuRect() { return sf::FloatRect({0.0f, 0.0f}, GetMenuSize()); }

///Start a game and win it
void WinGame(SfmlApp& app)
{
  Press(app, sf::Keyboard::Key::S);
  teleport_to(app.GetSession().GetGame(), MazeSquare::exit);
  app.Advance(0.2);
}

///Start a game and lose it, by fighting twice
void LoseGame(SfmlApp& app)
{
  Press(app, sf::Keyboard::Key::S);
  for (int i = 0; i != 2; ++i)
  {
    teleport_to(app.GetSession().GetGame(), MazeSquare::enemy);
    for (int j = 0; j != 20; ++j) app.Advance(0.1);
  }
}

} //~namespace

BOOST_AUTO_TEST_CASE(sfml_menu_selects_difficulty_with_keyboard)
{
  SfmlApp app{CreateApp()};
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
  Press(app, sf::Keyboard::Key::Up);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
  BOOST_CHECK(DrawAndCountColors(app, "menu_easy") >= 3);
  Press(app, sf::Keyboard::Key::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::medium);
  BOOST_CHECK(DrawAndCountColors(app, "menu_medium") >= 3);
  Press(app, sf::Keyboard::Key::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::hard);
  BOOST_CHECK(DrawAndCountColors(app, "menu_hard") >= 3);
  Press(app, sf::Keyboard::Key::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::hard);
  Press(app, sf::Keyboard::Key::Up);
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
  Press(app, sf::Keyboard::Key::Escape);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Click(app, MenuItem::quit);
  BOOST_CHECK(!app.GetWindow().isOpen());
}

BOOST_AUTO_TEST_CASE(sfml_menu_keys)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::I);
  BOOST_CHECK(app.GetScreen() == Screen::instructions);
  BOOST_CHECK(DrawAndCountColors(app, "instructions") >= 3);
  Press(app, sf::Keyboard::Key::Space);
  Press(app, sf::Keyboard::Key::A);
  BOOST_CHECK(app.GetScreen() == Screen::about);
  BOOST_CHECK(DrawAndCountColors(app, "about") >= 3);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Press(app, sf::Keyboard::Key::Q);
  BOOST_CHECK(!app.GetWindow().isOpen());
}

BOOST_AUTO_TEST_CASE(sfml_maze_is_full_screen_and_player_walks)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  BOOST_CHECK(app.GetScreen() == Screen::maze);
  BOOST_CHECK_EQUAL(app.GetWindow().getSize().x, sf::VideoMode::getDesktopMode().size.x);
  BOOST_CHECK_EQUAL(app.GetWindow().getSize().y, sf::VideoMode::getDesktopMode().size.y);
  BOOST_CHECK_EQUAL(get_n_cols(app.GetSession().GetGame()), 19);
  BOOST_CHECK(DrawAndCountColors(app, "maze") >= 3);
  const Coordinat start{get_player_coordinat(app.GetSession().GetGame())};
  bool has_walked{false};
  for (const auto key: { sf::Keyboard::Key::Up, sf::Keyboard::Key::Right, sf::Keyboard::Key::Down, sf::Keyboard::Key::Left })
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
  Press(app, sf::Keyboard::Key::S);
  const Maze a{app.GetSession().GetGame().GetMaze()};
  Press(app, sf::Keyboard::Key::Escape);
  Press(app, sf::Keyboard::Key::S);
  const Maze b{app.GetSession().GetGame().GetMaze()};
  BOOST_CHECK(!(a == b));
}

BOOST_AUTO_TEST_CASE(sfml_solution_is_shown_temporarily)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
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
  Press(app, sf::Keyboard::Key::S);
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
  Press(app, sf::Keyboard::Key::S);
  teleport_to(app.GetSession().GetGame(), MazeSquare::exit);
  app.Advance(0.2);
  BOOST_CHECK(app.GetScreen() == Screen::game_won);
  BOOST_CHECK_EQUAL(app.GetCheeringFrame(), 0);
  BOOST_CHECK(DrawAndCountColors(app, "game_won_1") >= 3);
  app.Advance(0.5);
  BOOST_CHECK_EQUAL(app.GetCheeringFrame(), 1);
  BOOST_CHECK(DrawAndCountColors(app, "game_won_2") >= 3);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK(app.GetScreen() == Screen::game_won);
  app.Advance(2.5);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
}

BOOST_AUTO_TEST_CASE(sfml_game_over_screen)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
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

BOOST_AUTO_TEST_CASE(sfml_resources_folder_must_be_found)
{
  const auto folder = std::filesystem::current_path();
  BOOST_CHECK(!FindResourcesFolder((folder / "program").string()).empty());
  //In the root folder, there are no resources
  std::filesystem::current_path("/");
  BOOST_CHECK_THROW(FindResourcesFolder("/program"), std::runtime_error);
  //The resources are found from the folder of the program
  BOOST_CHECK_EQUAL(
    FindResourcesFolder((folder / "program").string()),
    FindResourcesFolder((folder / "docs" / "program").string())
  );
  std::filesystem::current_path(folder);
}

BOOST_AUTO_TEST_CASE(sfml_sounds_music_and_pictures_must_be_present)
{
  //A folder with only the font, then with the sounds and music too
  const auto folder = std::filesystem::temp_directory_path() / "maziak_only_font";
  std::filesystem::create_directories(folder / "fonts");
  std::filesystem::create_directories(folder / "docs");
  std::filesystem::copy(
    std::filesystem::path(FindResourcesFolder(".")) / "fonts",
    folder / "fonts",
    std::filesystem::copy_options::recursive | std::filesystem::copy_options::overwrite_existing
  );
  //Without sounds
  BOOST_CHECK_THROW(SfmlApp(folder.string()), std::runtime_error);
  std::filesystem::copy(
    std::filesystem::path(FindResourcesFolder(".")) / "docs" / "sounds",
    folder / "docs" / "sounds",
    std::filesystem::copy_options::recursive | std::filesystem::copy_options::overwrite_existing
  );
  //Without music
  BOOST_CHECK_THROW(SfmlApp(folder.string()), std::runtime_error);
  std::filesystem::copy(
    std::filesystem::path(FindResourcesFolder(".")) / "docs" / "music",
    folder / "docs" / "music",
    std::filesystem::copy_options::recursive | std::filesystem::copy_options::overwrite_existing
  );
  SfmlApp app(folder.string());
  BOOST_CHECK_THROW(app.Draw(), std::runtime_error);
  std::filesystem::remove_all(folder);
}

BOOST_AUTO_TEST_CASE(sfml_maze_size_increases_with_difficulty)
{
  BOOST_CHECK_EQUAL(GetMazeSize(Difficulty::easy), 19);
  BOOST_CHECK_EQUAL(GetMazeSize(Difficulty::medium), 499);
  BOOST_CHECK_EQUAL(GetMazeSize(Difficulty::hard), 999);
}

BOOST_AUTO_TEST_CASE(sfml_losing_focus_releases_keys)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  for (const auto key: { sf::Keyboard::Key::Up, sf::Keyboard::Key::Right, sf::Keyboard::Key::Down, sf::Keyboard::Key::Left })
  {
    Press(app, key);
  }
  app.HandleEvent(sf::Event::FocusLost());
  const Coordinat here{get_player_coordinat(app.GetSession().GetGame())};
  app.Advance(0.5);
  BOOST_CHECK(get_player_coordinat(app.GetSession().GetGame()) == here);
}

BOOST_AUTO_TEST_CASE(sfml_other_events_are_ignored)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::X);
  Release(app, sf::Keyboard::Key::X);
  app.HandleEvent(sf::Event::MouseLeft());
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  Press(app, sf::Keyboard::Key::S);
  const Coordinat here{get_player_coordinat(app.GetSession().GetGame())};
  Press(app, sf::Keyboard::Key::X);
  Release(app, sf::Keyboard::Key::X);
  BOOST_CHECK(app.GetScreen() == Screen::maze);
  BOOST_CHECK(get_player_coordinat(app.GetSession().GetGame()) == here);
}

BOOST_AUTO_TEST_CASE(sfml_window_can_be_closed)
{
  SfmlApp app{CreateApp()};
  app.HandleEvent(sf::Event::Closed());
  BOOST_CHECK(!app.GetWindow().isOpen());
}

//Tests of the requirements in 'docs/requirements.md', see 'requirements_test.cpp'

/// Tests R3.9: Each game has a new maze, also when playing the same difficulty again
BOOST_AUTO_TEST_CASE(sfml_requirements_new_maze)
{
  SfmlApp app{CreateApp(-1)};
  Press(app, sf::Keyboard::Key::S);
  const Maze first{app.GetSession().GetGame().GetMaze()};
  Press(app, sf::Keyboard::Key::Escape);
  Press(app, sf::Keyboard::Key::S);
  BOOST_CHECK(!(app.GetSession().GetGame().GetMaze() == first));
}

/// Tests R8.1: There are three difficulties: easy, medium and hard
BOOST_AUTO_TEST_CASE(sfml_requirements_three_difficulties)
{
  SfmlApp app{CreateApp()};
  std::set<Difficulty> difficulties;
  for (int i = 0; i != 5; ++i)
  {
    difficulties.insert(app.GetDifficulty());
    Press(app, sf::Keyboard::Key::Down);
  }
  BOOST_CHECK(
    difficulties == std::set<Difficulty>({Difficulty::easy, Difficulty::medium, Difficulty::hard})
  );
}

/// Tests R8.2: The higher the difficulty, the bigger the maze
BOOST_AUTO_TEST_CASE(sfml_requirements_maze_size)
{
  BOOST_CHECK_EQUAL(GetMazeSize(Difficulty::easy), 19);
  BOOST_CHECK_EQUAL(GetMazeSize(Difficulty::medium), 499);
  BOOST_CHECK_EQUAL(GetMazeSize(Difficulty::hard), 999);
}

/// Tests R8.3: The game starts with the difficulty set to easy
BOOST_AUTO_TEST_CASE(sfml_requirements_starts_easy)
{
  BOOST_CHECK(CreateApp().GetDifficulty() == Difficulty::easy);
}

/// Tests R9.1: The menu shows the three difficulties, start, instructions, about and quit
BOOST_AUTO_TEST_CASE(sfml_requirements_menu_items)
{
  SfmlApp app{CreateApp()};
  const sf::Image image{GetScreenshot(app)};
  //The background without any items
  const std::set<std::uint32_t> background{GetColors(image, sf::FloatRect({0.0f, 0.0f}, {652.0f, 8.0f}))};
  for (const MenuItem item: {
    MenuItem::easy, MenuItem::medium, MenuItem::hard, MenuItem::start,
    MenuItem::instructions, MenuItem::about, MenuItem::quit }
  )
  {
    BOOST_CHECK(GetColors(image, GetMenuItemRect(item)).size() > background.size());
  }
}

/// Tests R9.2: The selected difficulty has another color than the others
BOOST_AUTO_TEST_CASE(sfml_requirements_selected_difficulty)
{
  SfmlApp app{CreateApp()};
  const sf::Image image{GetScreenshot(app)};
  const auto easy = GetColors(image, GetMenuItemRect(MenuItem::easy));
  const auto medium = GetColors(image, GetMenuItemRect(MenuItem::medium));
  const auto hard = GetColors(image, GetMenuItemRect(MenuItem::hard));
  const std::uint32_t selected_color{sf::Color(0, 128, 0).toInteger()};
  BOOST_CHECK_EQUAL(easy.count(selected_color), 1);
  BOOST_CHECK_EQUAL(medium.count(selected_color), 0);
  BOOST_CHECK_EQUAL(hard.count(selected_color), 0);
}

/// Tests R9.3: The up and down arrow keys select an easier and harder difficulty
BOOST_AUTO_TEST_CASE(sfml_requirements_up_and_down)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::Down);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::medium);
  Press(app, sf::Keyboard::Key::Up);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
}

/// Tests R9.4: `S`, `I`, `A`, `Q` and `Escape` in the menu
BOOST_AUTO_TEST_CASE(sfml_requirements_menu_keys)
{
  const std::vector<std::pair<sf::Keyboard::Key, Screen>> keys{
    {sf::Keyboard::Key::S, Screen::maze},
    {sf::Keyboard::Key::I, Screen::instructions},
    {sf::Keyboard::Key::A, Screen::about}
  };
  for (const auto& p: keys)
  {
    SfmlApp app{CreateApp()};
    Press(app, p.first);
    BOOST_CHECK(app.GetScreen() == p.second);
  }
  for (const auto key: { sf::Keyboard::Key::Q, sf::Keyboard::Key::Escape })
  {
    SfmlApp app{CreateApp()};
    Press(app, key);
    BOOST_CHECK(!app.GetWindow().isOpen());
  }
}

/// Tests R9.5: Each item in the menu can be clicked with the mouse
BOOST_AUTO_TEST_CASE(sfml_requirements_menu_mouse)
{
  SfmlApp app{CreateApp()};
  Click(app, MenuItem::hard);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::hard);
  Click(app, MenuItem::medium);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::medium);
  Click(app, MenuItem::easy);
  BOOST_CHECK(app.GetDifficulty() == Difficulty::easy);
  const std::vector<std::pair<MenuItem, Screen>> items{
    {MenuItem::start, Screen::maze},
    {MenuItem::instructions, Screen::instructions},
    {MenuItem::about, Screen::about}
  };
  for (const auto& p: items)
  {
    Click(app, p.first);
    BOOST_CHECK(app.GetScreen() == p.second);
    Press(app, sf::Keyboard::Key::Escape);
  }
  Click(app, MenuItem::quit);
  BOOST_CHECK(!app.GetWindow().isOpen());
}

/// Tests R9.6: The menu shows a player and a fight, that differ per difficulty
BOOST_AUTO_TEST_CASE(sfml_requirements_menu_pictures)
{
  SfmlApp app{CreateApp()};
  const sf::Image easy{GetScreenshot(app)};
  Press(app, sf::Keyboard::Key::Down);
  const sf::Image medium{GetScreenshot(app)};
  Press(app, sf::Keyboard::Key::Down);
  const sf::Image hard{GetScreenshot(app)};
  const sf::FloatRect player({35.0f, 9.0f}, {150.0f, 150.0f});
  const sf::FloatRect fight({467.0f, 9.0f}, {150.0f, 150.0f});
  for (const auto& rect: { player, fight })
  {
    BOOST_CHECK(!IsSame(easy, medium, rect));
    BOOST_CHECK(!IsSame(medium, hard, rect));
  }
}

/// Tests R9.7: The menu, instructions and about screen have a maze as background
BOOST_AUTO_TEST_CASE(sfml_requirements_background)
{
  SfmlApp app{CreateApp()};
  //At the top, there is only background
  const sf::FloatRect top({0.0f, 0.0f}, {652.0f, 8.0f});
  const sf::Image menu{GetScreenshot(app)};
  BOOST_CHECK(GetColors(menu, top).size() > 1);
  Press(app, sf::Keyboard::Key::I);
  BOOST_CHECK(IsSame(menu, GetScreenshot(app), top));
  Press(app, sf::Keyboard::Key::Space);
  Press(app, sf::Keyboard::Key::A);
  BOOST_CHECK(IsSame(menu, GetScreenshot(app), top));
}

/// Tests R9.8: After the instructions, the about screen and a game, the menu is shown again
BOOST_AUTO_TEST_CASE(sfml_requirements_back_to_menu)
{
  SfmlApp app{CreateApp()};
  for (const auto key: { sf::Keyboard::Key::I, sf::Keyboard::Key::A })
  {
    Press(app, key);
    Press(app, sf::Keyboard::Key::Space);
    BOOST_CHECK(app.GetScreen() == Screen::menu);
  }
  WinGame(app);
  app.Advance(3.0);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
}

/// Tests R10.1: The instructions show what is in the maze and what happens when these meet
BOOST_AUTO_TEST_CASE(sfml_requirements_instructions)
{
  //The instructions are a picture, which has more colors than the background
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::I);
  const sf::Image image{GetScreenshot(app)};
  const sf::FloatRect top({0.0f, 0.0f}, {652.0f, 8.0f});
  BOOST_CHECK(GetColors(image, GetMenuRect()).size() > GetColors(image, top).size());
}

/// Tests R11.1: In the desktop version, the maze is shown full screen
BOOST_AUTO_TEST_CASE(sfml_requirements_full_screen)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  BOOST_CHECK_EQUAL(app.GetWindow().getSize().x, sf::VideoMode::getDesktopMode().size.x);
  BOOST_CHECK_EQUAL(app.GetWindow().getSize().y, sf::VideoMode::getDesktopMode().size.y);
}

/// Tests R11.2: The player sees 11 x 11 squares of the maze, with the player in the center
BOOST_AUTO_TEST_CASE(sfml_requirements_view)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  BOOST_CHECK_EQUAL(app.GetSession().GetViewWidth(), 11);
  BOOST_CHECK_EQUAL(app.GetSession().GetViewHeight(), 11);
  //The center changes when the player changes: here it loses its sword
  const float size = app.GetWindow().getSize().y / 11;
  const sf::FloatRect center(
    {(app.GetWindow().getSize().x - size) / 2.0f, (app.GetWindow().getSize().y - size) / 2.0f}, {size, size}
  );
  const sf::Image before{GetScreenshot(app)};
  const Coordinat start{get_player_coordinat(app.GetSession().GetGame())};
  teleport_to(app.GetSession().GetGame(), MazeSquare::enemy);
  for (int i = 0; i != 20; ++i) app.Advance(0.1);
  app.GetSession().GetGame().SetPlayerPosition(start);
  BOOST_CHECK(!IsSame(before, GetScreenshot(app), center));
}

/// Tests R11.3: The player walks with the arrow keys and goes back to the menu with `Escape`
BOOST_AUTO_TEST_CASE(sfml_requirements_maze_keys)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  const Coordinat start{get_player_coordinat(app.GetSession().GetGame())};
  bool has_walked{false};
  for (const auto key: { sf::Keyboard::Key::Up, sf::Keyboard::Key::Right, sf::Keyboard::Key::Down, sf::Keyboard::Key::Left })
  {
    Press(app, key);
    Release(app, key);
    if (get_player_coordinat(app.GetSession().GetGame()) != start) has_walked = true;
  }
  BOOST_CHECK(has_walked);
  Press(app, sf::Keyboard::Key::Escape);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
}

/// Tests R11.4: The game is drawn 60 times per second
BOOST_AUTO_TEST_CASE(sfml_requirements_frame_rate)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  app.Draw(); //Loads the pictures
  const sf::Clock clock;
  for (int i = 0; i != 60; ++i) app.Draw();
  const float secs{clock.getElapsedTime().asSeconds()};
  BOOST_CHECK(secs > 0.9f);
  BOOST_CHECK(secs < 1.5f);
}

/// Tests R12.1: The game over screen shows the text 'Game over' and a tombstone
BOOST_AUTO_TEST_CASE(sfml_requirements_game_over)
{
  SfmlApp app{CreateApp()};
  LoseGame(app);
  BOOST_CHECK(app.GetScreen() == Screen::game_over);
  const sf::Image image{GetScreenshot(app)};
  const auto background = GetColors(image, sf::FloatRect({0.0f, 0.0f}, {652.0f, 90.0f}));
  const auto text = GetColors(image, sf::FloatRect({0.0f, 100.0f}, {652.0f, 100.0f}));
  const auto tombstone = GetColors(image, sf::FloatRect({146.0f, 230.0f}, {360.0f, 360.0f}));
  BOOST_CHECK(text.size() > background.size());
  BOOST_CHECK(tombstone.size() > background.size());
}

/// Tests R12.2: The game won screen shows the text 'Congratulations' and a cheering player
BOOST_AUTO_TEST_CASE(sfml_requirements_game_won)
{
  SfmlApp app{CreateApp()};
  WinGame(app);
  BOOST_CHECK(app.GetScreen() == Screen::game_won);
  const sf::Image image{GetScreenshot(app)};
  const auto background = GetColors(image, sf::FloatRect({0.0f, 0.0f}, {652.0f, 90.0f}));
  const auto text = GetColors(image, sf::FloatRect({0.0f, 100.0f}, {652.0f, 100.0f}));
  const auto player = GetColors(image, sf::FloatRect({146.0f, 230.0f}, {360.0f, 360.0f}));
  BOOST_CHECK(text.size() > background.size());
  BOOST_CHECK(player.size() > background.size());
}

/// Tests R12.3: The cheering player is animated
BOOST_AUTO_TEST_CASE(sfml_requirements_cheering_player)
{
  SfmlApp app{CreateApp()};
  WinGame(app);
  const sf::Image before{GetScreenshot(app)};
  app.Advance(0.5);
  BOOST_CHECK(!IsSame(before, GetScreenshot(app), GetMenuRect()));
}

/// Tests R12.4: Both screens can be closed with any key or mouse click, after 2.5 seconds
BOOST_AUTO_TEST_CASE(sfml_requirements_close_end_screens)
{
  SfmlApp app{CreateApp()};
  WinGame(app);
  Press(app, sf::Keyboard::Key::Space);
  app.Advance(2.4);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK(app.GetScreen() == Screen::game_won);
  app.Advance(0.2);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
  LoseGame(app);
  app.Advance(2.6);
  Click(app, MenuItem::quit);
  BOOST_CHECK(app.GetScreen() == Screen::menu);
}

/// Tests R12.5: Both screens scale the pictures in a blocky, retro way
BOOST_AUTO_TEST_CASE(sfml_requirements_blocky_pictures)
{
  //When scaled smoothly, there would be many colors
  SfmlApp app{CreateApp()};
  WinGame(app);
  BOOST_CHECK(GetColors(GetScreenshot(app), GetMenuRect()).size() < 10);
  app.Advance(3.0);
  Press(app, sf::Keyboard::Key::Space);
  LoseGame(app);
  BOOST_CHECK(GetColors(GetScreenshot(app), GetMenuRect()).size() < 10);
}

/// Tests R14.6: The speed of the desktop version can be measured, using the biggest maze
BOOST_AUTO_TEST_CASE(sfml_requirements_profile)
{
  SfmlApp app{CreateApp()};
  app.Profile(0.1);
  BOOST_CHECK_EQUAL(get_n_cols(app.GetSession().GetGame()), GetMazeSize(Difficulty::hard));
  BOOST_CHECK(!app.GetWindow().isOpen());
}

/// Tests R18.1: The game plays music at the main menu that fits the game and context
BOOST_AUTO_TEST_CASE(sfml_requirements_menu_music)
{
  const SfmlApp app{CreateApp()};
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "menu");
  BOOST_CHECK(app.GetMusic().getStatus() == sf::Music::Status::Playing);
  BOOST_CHECK(app.GetMusic().isLooping());
}

/// Tests R18.2: The game plays music in the game that fits the game and context
BOOST_AUTO_TEST_CASE(sfml_requirements_maze_music)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "maze_easy");
  BOOST_CHECK(app.GetMusic().getStatus() == sf::Music::Status::Playing);
  Press(app, sf::Keyboard::Key::Escape);
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "menu");
}

/// Tests R18.3: `M` turns the music and sound effects off and on
BOOST_AUTO_TEST_CASE(sfml_requirements_toggle_music)
{
  SfmlApp app{CreateApp()};
  BOOST_CHECK(app.GetMusic().getVolume() > 0.0f);
  Press(app, sf::Keyboard::Key::M);
  BOOST_CHECK_EQUAL(app.GetMusic().getVolume(), 0.0f);
  Press(app, sf::Keyboard::Key::S); //Stays off in the maze
  BOOST_CHECK_EQUAL(app.GetMusic().getVolume(), 0.0f);
  teleport_to(app.GetSession().GetGame(), MazeSquare::enemy);
  app.Advance(0.2);
  BOOST_REQUIRE(app.GetSound());
  BOOST_CHECK_EQUAL(app.GetSound()->getVolume(), 0.0f);
  Press(app, sf::Keyboard::Key::M);
  BOOST_CHECK(app.GetMusic().getVolume() > 0.0f);
  BOOST_CHECK(app.GetSound()->getVolume() > 0.0f);
}

/// Tests R6.7: The game plays fitting sound effects when the main character fights an enemy, matching the animation
BOOST_AUTO_TEST_CASE(sfml_requirements_fight_sounds)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  BOOST_CHECK(!app.GetSound());
  const std::vector<std::string> expected[2] = {
    { "fight_sword", "fight_growl", "fight_sword", "fight_growl", "fight_won" },
    { "fight_punch", "fight_growl", "fight_punch", "fight_growl", "fight_lost" }
  };
  for (const std::vector<std::string>& expected_sounds: expected)
  {
    //The first fight is with a sword, the second one without
    teleport_to(app.GetSession().GetGame(), MazeSquare::enemy);
    std::vector<std::string> sounds;
    for (int i = 0; i != 20; ++i)
    {
      app.Advance(0.05);
      const Player& player{app.GetSession().GetGame().GetPlayer()};
      if (!player.IsFighting()) continue;
      //The sound matches the picture that is shown
      BOOST_CHECK_EQUAL(app.GetSoundName(), GetFightSound(player));
      if (sounds.empty() || sounds.back() != app.GetSoundName())
      {
        sounds.push_back(app.GetSoundName());
        BOOST_CHECK(app.GetSound()->getStatus() == sf::Sound::Status::Playing);
      }
    }
    BOOST_CHECK(sounds == expected_sounds);
  }
}

/// Tests R7.6: When the main character moves over the yellow road, the background behind the character is yellow
BOOST_AUTO_TEST_CASE(sfml_requirements_yellow_road_behind_player)
{
  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::S);
  Session& session{app.GetSession()};
  //The player is at the center of the screen. Its picture is transparent at the corners
  const auto get_background = [&app]()
  {
    const sf::Image image{GetScreenshot(app)};
    const unsigned int block_size{std::min(image.getSize().x, image.getSize().y) / 11};
    return image.getPixel((image.getSize() - sf::Vector2u(block_size, block_size)) / 2u + sf::Vector2u(3, 3));
  };
  BOOST_CHECK(get_background() == sf::Color::White);
  teleport_to(session.GetGame(), MazeSquare::prisoner);
  session.Respond({});
  BOOST_CHECK(get_background() == sf::Color::Yellow);
  //Walk over the road to the exit
  int n_steps{0};
  for (const Key key: { Key::up, Key::right, Key::down, Key::left })
  {
    const Coordinat before{get_player_coordinat(session.GetGame())};
    session.GetGame().PressKeys({key});
    const Coordinat after{get_player_coordinat(session.GetGame())};
    if (after == before) continue;
    ++n_steps;
    BOOST_CHECK_EQUAL(session.GetGame().GetSolution().Get(after), 1);
    BOOST_CHECK(get_background() == sf::Color::Yellow);
    break;
  }
  BOOST_CHECK_EQUAL(n_steps, 1);
  DrawAndCountColors(app, "yellow_road");
  //After the way to the exit is hidden, the background is normal again
  session.GetGame().SetDoShowSolution(false);
  BOOST_CHECK(get_background() == sf::Color::White);
}

/// Tests R12.6: The 'Game Won' screen plays a happy song in the theme of the game
BOOST_AUTO_TEST_CASE(sfml_requirements_game_won_music)
{
  SfmlApp app{CreateApp()};
  WinGame(app);
  BOOST_REQUIRE(app.GetScreen() == Screen::game_won);
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "game_won");
  BOOST_CHECK(app.GetMusic().getStatus() == sf::Music::Status::Playing);
  app.Advance(3.0);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "menu");
}

/// Tests R12.7: The 'Game Over' screen plays a sad song in the theme of the game
BOOST_AUTO_TEST_CASE(sfml_requirements_game_over_music)
{
  SfmlApp app{CreateApp()};
  LoseGame(app);
  BOOST_REQUIRE(app.GetScreen() == Screen::game_over);
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "game_over");
  BOOST_CHECK(app.GetMusic().getStatus() == sf::Music::Status::Playing);
  app.Advance(3.0);
  Press(app, sf::Keyboard::Key::Space);
  BOOST_CHECK_EQUAL(app.GetMusicTrack(), "menu");
}

/// Tests R10.3: The about screen shows the URL of the website. Clicking on it takes the user to it
BOOST_AUTO_TEST_CASE(sfml_requirements_about_links_to_website)
{
  //Replace the program that opens a browser by one that writes the URL to a file
  namespace fs = std::filesystem;
  const fs::path folder{fs::temp_directory_path() / "maziak_fake_browser"};
  fs::remove_all(folder);
  fs::create_directories(folder);
  const fs::path program{folder / "xdg-open"};
  const fs::path result{folder / "url.txt"};
  std::ofstream(program) << "#!/bin/sh\nprintf '%s' \"$1\" > '" << result.string() << "'\n";
  fs::permissions(program, fs::perms::owner_all);
  const std::string path_before{std::getenv("PATH")};
  setenv("PATH", (folder.string() + ":" + path_before).c_str(), 1);

  SfmlApp app{CreateApp()};
  Press(app, sf::Keyboard::Key::A);
  const sf::FloatRect rect{app.GetWebsiteRect()};
  //The URL looks like a link
  BOOST_CHECK(GetColors(GetScreenshot(app), rect).count(sf::Color::Blue.toInteger()));
  sf::Event::MouseButtonPressed event;
  event.button = sf::Mouse::Button::Left;
  event.position = sf::Vector2i(rect.getCenter());
  app.HandleEvent(event);
  BOOST_CHECK(app.GetScreen() == Screen::about);
  for (int i = 0; i != 50 && (!fs::exists(result) || fs::is_empty(result)); ++i)
  {
    sf::sleep(sf::milliseconds(100));
  }
  setenv("PATH", path_before.c_str(), 1);
  std::string url;
  std::ifstream(result) >> url;
  BOOST_CHECK_EQUAL(url, "https://richelbilderbeek.github.io/maziak/");
  fs::remove_all(folder);
}

/// Tests R18.4: The game plays a different in-game music per difficulty
BOOST_AUTO_TEST_CASE(sfml_requirements_music_per_difficulty)
{
  std::set<std::string> tracks;
  std::set<sf::Time> durations;
  for (const MenuItem item: { MenuItem::easy, MenuItem::medium, MenuItem::hard })
  {
    SfmlApp app{CreateApp()};
    Click(app, item);
    Press(app, sf::Keyboard::Key::S);
    tracks.insert(app.GetMusicTrack());
    durations.insert(app.GetMusic().getDuration());
    BOOST_CHECK(app.GetMusic().getStatus() == sf::Music::Status::Playing);
  }
  BOOST_CHECK_EQUAL(tracks.size(), 3);
  BOOST_CHECK_EQUAL(durations.size(), 3);
}
