#include "sfmlmaziakapp.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <optional>
#include <stdexcept>
#include <vector>

#include "maziakbrowser.h"
#include "maziakhelper.h"
#include "maziakmenudialog.h"
#include "maziakstopwatch.h"

ribi::maziak::SfmlApp::SfmlApp(
  const std::string& resources_folder,
  const int rng_seed
) : m_difficulty{Difficulty::easy},
    m_fight_sound{},
    m_font{},
    m_is_full_screen{false},
    m_is_sound_on{true},
    m_keys{},
    m_music{},
    m_music_track{},
    m_resources_folder{resources_folder},
    m_rng_seed{rng_seed},
    m_screen{Screen::menu},
    m_screen_secs{0.0},
    m_session{},
    m_sound_buffers{},
    m_sound{},
    m_sound_name{},
    m_textures{},
    m_window{}
{
  if (!m_font.openFromFile(m_resources_folder + "/fonts/DejaVuSansMono.ttf"))
  {
    throw std::runtime_error("Cannot load the font");
  }
  for (const std::string name: {
    "fight_growl", "fight_lost", "fight_punch", "fight_sword", "fight_won" }
  )
  {
    if (!m_sound_buffers[name].loadFromFile(m_resources_folder + "/docs/sounds/" + name + ".wav"))
    {
      throw std::runtime_error("Cannot load the sound " + name);
    }
  }
  OpenWindow(false);
  PlayMusic("menu");
}

void ribi::maziak::SfmlApp::Advance(const double secs)
{
  m_screen_secs += secs;
  if (m_screen != Screen::maze) return;
  m_session->Advance(secs, m_keys);
  UpdateFightSound();
  CheckEnd();
}

void ribi::maziak::SfmlApp::CheckEnd()
{
  switch (m_session->GetGame().GetState())
  {
    case GameState::playing: return;
    case GameState::has_won: SetScreen(Screen::game_won); return;
    case GameState::game_over: SetScreen(Screen::game_over); return;
  }
}

void ribi::maziak::SfmlApp::ClickMenu(const sf::Vector2f& position)
{
  for (const MenuItem item: {
    MenuItem::easy, MenuItem::medium, MenuItem::hard, MenuItem::start,
    MenuItem::instructions, MenuItem::about, MenuItem::quit }
  )
  {
    if (GetMenuItemRect(item).contains(position))
    {
      SelectMenuItem(item);
      return;
    }
  }
}

void ribi::maziak::SfmlApp::Draw()
{
  m_window.clear(m_screen == Screen::maze ? sf::Color::Black : sf::Color::White);
  switch (m_screen)
  {
    case Screen::menu: DrawMenu(); break;
    case Screen::instructions: DrawInstructions(); break;
    case Screen::about: DrawAbout(); break;
    case Screen::maze: DrawMaze(); break;
    case Screen::game_over: DrawEnd("GameOver", "Rip"); break;
    case Screen::game_won:
      DrawEnd("Congratulations", GetCheeringFrame() == 0 ? "PlayerWon1" : "PlayerWon2");
      break;
  }
  m_window.display();
}

sf::Text ribi::maziak::SfmlApp::CreateAboutText() const
{
  const sf::Vector2f size{GetMenuSize()};
  sf::Text text(m_font, MenuDialog().GetAbout(), 14);
  text.setFillColor(sf::Color::Black);
  const sf::FloatRect bounds{text.getLocalBounds()};
  text.setPosition({
    std::round((size.x - bounds.size.x) / 2.0f),
    std::round((size.y - bounds.size.y) / 2.0f)
  });
  return text;
}

void ribi::maziak::SfmlApp::DrawAbout()
{
  const sf::Vector2f size{GetMenuSize()};
  SetViewSize(size);
  DrawPicture("MaziakBackground", sf::FloatRect({0.0f, 0.0f}, size));
  //Draw the text in three parts, as the URL of the website looks like a link
  const sf::Text text{CreateAboutText()};
  const std::string about{MenuDialog().GetAbout()};
  const std::string website{MenuDialog().GetWebsite()};
  const std::size_t website_begin{about.find(website)};
  //Skip the newline after the URL
  const std::size_t rest_begin{website_begin + website.size() + 1};
  const sf::FloatRect rect{GetWebsiteRect()};
  sf::Text part{text};
  part.setString(about.substr(0, website_begin));
  m_window.draw(part);
  part.setString(about.substr(rest_begin));
  part.setPosition({text.getPosition().x, rect.position.y + rect.size.y});
  m_window.draw(part);
  part.setString(website);
  part.setPosition(rect.position);
  part.setFillColor(sf::Color::Blue);
  part.setStyle(sf::Text::Underlined);
  m_window.draw(part);
}

void ribi::maziak::SfmlApp::DrawEnd(const std::string& text, const std::string& picture)
{
  const sf::Vector2f size{GetMenuSize()};
  SetViewSize(size);
  DrawPicture("MaziakBackground", sf::FloatRect({0.0f, 0.0f}, size));
  //Scale the pictures in a blocky retro way
  const sf::Vector2u text_size{GetTexture(text).getSize()};
  const float text_scale{6.0f};
  const float text_width{text_size.x * text_scale};
  DrawPicture(
    text,
    sf::FloatRect({(size.x - text_width) / 2.0f, 100.0f}, {text_width, text_size.y * text_scale})
  );
  const float picture_size{360.0f};
  DrawPicture(
    picture,
    sf::FloatRect({(size.x - picture_size) / 2.0f, 230.0f}, {picture_size, picture_size})
  );
}

void ribi::maziak::SfmlApp::DrawInstructions()
{
  const sf::Vector2f size{GetMenuSize()};
  SetViewSize(size);
  DrawPicture("MaziakBackground", sf::FloatRect({0.0f, 0.0f}, size));
  const sf::Vector2u picture_size{GetTexture("InstructionScreen").getSize()};
  const sf::Vector2f target_size{picture_size.x * 2.0f, picture_size.y * 2.0f};
  DrawPicture("InstructionScreen", sf::FloatRect((size - target_size) / 2.0f, target_size));
}

void ribi::maziak::SfmlApp::DrawMaze()
{
  const Game& game{m_session->GetGame()};
  const int view_width{m_session->GetViewWidth()};
  const int view_height{m_session->GetViewHeight()};
  SetViewSize(sf::Vector2f(view_width, view_height));
  for (int row = 0; row != view_height; ++row)
  {
    for (int col = 0; col != view_width; ++col)
    {
      const Coordinat c(
        get_player_x(game) - (view_width / 2) + col,
        get_player_y(game) - (view_height / 2) + row
      );
      const sf::FloatRect target(sf::Vector2f(col, row), {1.0f, 1.0f});
      //Some sprites are partially transparent
      DrawPicture("Empty", target);
      for (const Sprite sprite: game.GetSprites(
        c, m_session->GetEnemyFrame(), m_session->GetPrisonerFrame())
      )
      {
        std::string name{CamelCasify(to_str(sprite))};
        name[0] = std::toupper(name[0]);
        DrawPicture(name, target);
      }
    }
  }
}

void ribi::maziak::SfmlApp::DrawMenu()
{
  SetViewSize(GetMenuSize());
  DrawPicture("MaziakBackground", sf::FloatRect({0.0f, 0.0f}, GetMenuSize()));
  const bool is_easy{m_difficulty == Difficulty::easy};
  const bool is_medium{m_difficulty == Difficulty::medium};
  const bool is_hard{m_difficulty == Difficulty::hard};
  DrawPicture(
    is_easy ? "PlayerWon1" : (is_medium ? "PlayerLookDown" : "PlayerScared"),
    sf::FloatRect({35.0f, 9.0f}, {150.0f, 150.0f})
  );
  DrawPicture(
    is_easy ? "Fight2" : (is_medium ? "Fight3" : "Fight4"),
    sf::FloatRect({467.0f, 9.0f}, {150.0f, 150.0f})
  );
  DrawPicture(is_easy ? "Easy_selected" : "Easy_not_selected", GetMenuItemRect(MenuItem::easy));
  DrawPicture(is_medium ? "Medium_selected" : "Medium_not_selected", GetMenuItemRect(MenuItem::medium));
  DrawPicture(is_hard ? "Hard_selected" : "Hard_not_selected", GetMenuItemRect(MenuItem::hard));
  DrawPicture("Start", GetMenuItemRect(MenuItem::start));
  DrawPicture("Instructions", GetMenuItemRect(MenuItem::instructions));
  DrawPicture("About", GetMenuItemRect(MenuItem::about));
  DrawPicture("Quit", GetMenuItemRect(MenuItem::quit));
}

void ribi::maziak::SfmlApp::DrawPicture(const std::string& name, const sf::FloatRect& target)
{
  const sf::Texture& texture{GetTexture(name)};
  sf::Sprite sprite(texture);
  sprite.setPosition(target.position);
  sprite.setScale({
    target.size.x / texture.getSize().x,
    target.size.y / texture.getSize().y
  });
  m_window.draw(sprite);
}

void ribi::maziak::SfmlApp::Exec()
{
  Stopwatch stopwatch;
  while (m_window.isOpen())
  {
    while (const std::optional<sf::Event> event = m_window.pollEvent()) HandleEvent(*event);
    if (!m_window.isOpen()) return;
    //When the program has been paused, do not catch up
    const double secs{std::min(0.25, stopwatch.GetElapsedSecs())};
    stopwatch = Stopwatch();
    Advance(secs);
    Draw();
  }
}

std::string ribi::maziak::FindResourcesFolder(const std::string& program)
{
  namespace fs = std::filesystem;
  for (const fs::path& start: { fs::current_path(), fs::absolute(program).parent_path() })
  {
    for (fs::path folder{start}; ; folder = folder.parent_path())
    {
      if (fs::is_directory(folder / "docs" / "pics") && fs::is_directory(folder / "fonts"))
      {
        return folder.string();
      }
      if (folder == folder.parent_path()) break;
    }
  }
  throw std::runtime_error("Cannot find the folders 'docs/pics' and 'fonts'");
}

int ribi::maziak::SfmlApp::GetCheeringFrame() const noexcept
{
  return static_cast<int>(m_screen_secs / 0.4) % 2;
}

int ribi::maziak::GetMazeSize(const Difficulty difficulty) noexcept
{
  switch (difficulty)
  {
    case Difficulty::easy: return 19;
    case Difficulty::medium: return 499;
    case Difficulty::hard: break;
  }
  return 999;
}

sf::FloatRect ribi::maziak::GetMenuItemRect(const MenuItem item)
{
  //There is some space between the difficulties and the other items
  const int index{static_cast<int>(item)};
  const int row{index < static_cast<int>(MenuItem::start) ? index : index + 1};
  return sf::FloatRect({9.0f, 168.0f + (row * 62.0f)}, {634.0f, 56.0f});
}

sf::FloatRect ribi::maziak::SfmlApp::GetWebsiteRect() const
{
  const sf::Text text{CreateAboutText()};
  const std::string website{MenuDialog().GetWebsite()};
  //The text before the URL
  const std::string about{MenuDialog().GetAbout()};
  const std::string before{about.substr(0, about.find(website))};
  const float row = std::count(before.begin(), before.end(), '\n');
  const float col = before.size() - (before.rfind('\n') + 1);
  //All characters of the font have the same width
  const float width{m_font.getGlyph('x', text.getCharacterSize(), false).advance};
  const float height{m_font.getLineSpacing(text.getCharacterSize())};
  return sf::FloatRect(
    text.getPosition() + sf::Vector2f(col * width, row * height),
    {website.size() * width, height}
  );
}

sf::Vector2f ribi::maziak::GetMenuSize() noexcept
{
  return sf::Vector2f(652.0f, 667.0f);
}

const sf::Texture& ribi::maziak::SfmlApp::GetTexture(const std::string& name)
{
  const auto iter = m_textures.find(name);
  if (iter != m_textures.end()) return iter->second;
  sf::Texture& texture{m_textures[name]};
  if (!texture.loadFromFile(m_resources_folder + "/docs/pics/" + name + ".png"))
  {
    throw std::runtime_error("Cannot load the picture " + name);
  }
  return texture;
}

void ribi::maziak::SfmlApp::HandleEvent(const sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    m_window.close();
  }
  else if (event.is<sf::Event::FocusLost>())
  {
    //The release of a key will not be noticed
    m_keys.clear();
  }
  else if (const auto * const pressed = event.getIf<sf::Event::KeyPressed>())
  {
    HandleKeyPressed(pressed->code);
  }
  else if (const auto * const released = event.getIf<sf::Event::KeyReleased>())
  {
    switch (released->code)
    {
      case sf::Keyboard::Key::Up: m_keys.erase(Key::up); break;
      case sf::Keyboard::Key::Right: m_keys.erase(Key::right); break;
      case sf::Keyboard::Key::Down: m_keys.erase(Key::down); break;
      case sf::Keyboard::Key::Left: m_keys.erase(Key::left); break;
      default: break;
    }
  }
  else if (const auto * const click = event.getIf<sf::Event::MouseButtonPressed>())
  {
    SetViewSize(GetMenuSize());
    const sf::Vector2f position{m_window.mapPixelToCoords(click->position)};
    if (m_screen == Screen::menu)
    {
      ClickMenu(position);
    }
    else if (m_screen == Screen::about && GetWebsiteRect().contains(position))
    {
      OpenInBrowser(MenuDialog().GetWebsite());
    }
    else if (m_screen != Screen::maze)
    {
      //Any key or click closes the other screens
      HandleKeyPressed(sf::Keyboard::Key::Space);
    }
  }
}

void ribi::maziak::SfmlApp::HandleKeyPressed(const sf::Keyboard::Key key)
{
  if (key == sf::Keyboard::Key::M && (m_screen == Screen::menu || m_screen == Screen::maze))
  {
    ToggleSound();
    return;
  }
  switch (m_screen)
  {
    case Screen::menu:
      HandleMenuKey(key);
      return;
    case Screen::instructions:
    case Screen::about:
      SetScreen(Screen::menu);
      return;
    case Screen::game_over:
    case Screen::game_won:
      //Prevent closing the screen by accident
      if (m_screen_secs >= 2.5) SetScreen(Screen::menu);
      return;
    case Screen::maze:
      break;
  }
  switch (key)
  {
    case sf::Keyboard::Key::Up: m_keys.insert(Key::up); break;
    case sf::Keyboard::Key::Right: m_keys.insert(Key::right); break;
    case sf::Keyboard::Key::Down: m_keys.insert(Key::down); break;
    case sf::Keyboard::Key::Left: m_keys.insert(Key::left); break;
    case sf::Keyboard::Key::Escape: SetScreen(Screen::menu); return;
    default: return;
  }
  m_session->Respond(m_keys);
  UpdateFightSound();
  CheckEnd();
}

void ribi::maziak::SfmlApp::HandleMenuKey(const sf::Keyboard::Key key)
{
  switch (key)
  {
    case sf::Keyboard::Key::Up:
      SelectMenuItem(m_difficulty == Difficulty::hard ? MenuItem::medium : MenuItem::easy);
      break;
    case sf::Keyboard::Key::Down:
      SelectMenuItem(m_difficulty == Difficulty::easy ? MenuItem::medium : MenuItem::hard);
      break;
    case sf::Keyboard::Key::S: SelectMenuItem(MenuItem::start); break;
    case sf::Keyboard::Key::I: SelectMenuItem(MenuItem::instructions); break;
    case sf::Keyboard::Key::A: SelectMenuItem(MenuItem::about); break;
    case sf::Keyboard::Key::Q:
    case sf::Keyboard::Key::Escape: SelectMenuItem(MenuItem::quit); break;
    default: break;
  }
}

void ribi::maziak::SfmlApp::OpenWindow(const bool is_full_screen)
{
  m_is_full_screen = is_full_screen;
  if (is_full_screen)
  {
    m_window.create(sf::VideoMode::getDesktopMode(), "Maziak", sf::State::Fullscreen);
  }
  else
  {
    m_window.create(sf::VideoMode(sf::Vector2u(GetMenuSize())), "Maziak");
  }
  m_window.setFramerateLimit(60);
  //The game itself determines how fast the player walks when a key is held
  m_window.setKeyRepeatEnabled(false);
  sf::Image icon;
  if (icon.loadFromFile(m_resources_folder + "/docs/pics/R.png"))
  {
    m_window.setIcon(icon.getSize(), icon.getPixelsPtr());
  }
}

void ribi::maziak::SfmlApp::PlayMusic(const std::string& track)
{
  if (track == m_music_track) return;
  m_music_track = track;
  if (!m_music.openFromFile(m_resources_folder + "/docs/music/" + track + ".wav"))
  {
    throw std::runtime_error("Cannot load the music " + track);
  }
  m_music.setLooping(true);
  m_music.setVolume(m_is_sound_on ? 40.0f : 0.0f);
  m_music.play();
}

void ribi::maziak::SfmlApp::PlaySound(const std::string& name)
{
  m_sound_name = name;
  m_sound.emplace(m_sound_buffers.at(name));
  m_sound->setVolume(m_is_sound_on ? 80.0f : 0.0f);
  m_sound->play();
}

void ribi::maziak::SfmlApp::ToggleSound()
{
  m_is_sound_on = !m_is_sound_on;
  m_music.setVolume(m_is_sound_on ? 40.0f : 0.0f);
  if (m_sound) m_sound->setVolume(m_is_sound_on ? 80.0f : 0.0f);
}

void ribi::maziak::SfmlApp::UpdateFightSound()
{
  const std::string sound{GetFightSound(m_session->GetGame().GetPlayer())};
  if (sound == m_fight_sound) return;
  m_fight_sound = sound;
  if (!sound.empty()) PlaySound(sound);
}

void ribi::maziak::SfmlApp::Profile(const double secs)
{
  StartMaze(GetMazeSize(Difficulty::hard), 31, 42);
  const Stopwatch stopwatch;
  while (stopwatch.GetElapsedSecs() < secs)
  {
    Advance(1.0 / 60.0);
    Draw();
  }
  m_window.close();
}

void ribi::maziak::SfmlApp::SelectMenuItem(const MenuItem item)
{
  switch (item)
  {
    case MenuItem::easy: m_difficulty = Difficulty::easy; break;
    case MenuItem::medium: m_difficulty = Difficulty::medium; break;
    case MenuItem::hard: m_difficulty = Difficulty::hard; break;
    case MenuItem::start:
      StartMaze(
        GetMazeSize(m_difficulty),
        11,
        m_rng_seed < 0 ? CreateRandomSeed() : m_rng_seed
      );
      break;
    case MenuItem::instructions: SetScreen(Screen::instructions); break;
    case MenuItem::about: SetScreen(Screen::about); break;
    case MenuItem::quit: m_window.close(); break;
  }
}

void ribi::maziak::SfmlApp::SetScreen(const Screen screen)
{
  m_keys.clear();
  m_screen = screen;
  m_screen_secs = 0.0;
  //Only the maze is shown full screen
  const bool is_full_screen{screen == Screen::maze};
  if (is_full_screen != m_is_full_screen) OpenWindow(is_full_screen);
  switch (screen)
  {
    case Screen::maze: PlayMusic(GetMazeTrack(m_difficulty)); break;
    case Screen::game_over: PlayMusic("game_over"); break;
    case Screen::game_won: PlayMusic("game_won"); break;
    default: PlayMusic("menu"); break;
  }
}

void ribi::maziak::SfmlApp::SetViewSize(const sf::Vector2f& size)
{
  const float window_width = m_window.getSize().x;
  const float window_height = m_window.getSize().y;
  const float scale{std::min(window_width / size.x, window_height / size.y)};
  const float width{size.x * scale / window_width};
  const float height{size.y * scale / window_height};
  sf::View view(sf::FloatRect({0.0f, 0.0f}, size));
  view.setViewport(
    sf::FloatRect({(1.0f - width) / 2.0f, (1.0f - height) / 2.0f}, {width, height})
  );
  m_window.setView(view);
}

void ribi::maziak::SfmlApp::StartMaze(
  const int maze_size,
  const int view_size,
  const int rng_seed
)
{
  const Game game(Maze(maze_size, maze_size, rng_seed));
  m_session = std::make_unique<Session>(game, view_size, view_size);
  m_fight_sound = "";
  SetScreen(Screen::maze);
}
