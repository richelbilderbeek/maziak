#ifndef SFMLMAZIAKAPP_H
#define SFMLMAZIAKAPP_H

#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include "maziakdifficulty.h"
#include "maziaksession.h"

namespace ribi {
namespace maziak {

///The screens of the desktop version of the game
enum class Screen { menu, instructions, about, maze, game_over, game_won };

///The items in the menu that can be clicked
enum class MenuItem { easy, medium, hard, start, instructions, about, quit };

///The desktop version of the game, using SFML
class SfmlApp
{
public:
  /// @param resources_folder folder that has the folders 'docs/pics' and 'fonts',
  ///   see FindResourcesFolder
  /// @param rng_seed Random number generator seed. Use a negative value to have
  ///   a new maze each game, use another value to always have the same maze
  explicit SfmlApp(const std::string& resources_folder, const int rng_seed = -1);

  ///Run the game, until the user closes it
  void Exec();

  ///Show the biggest maze for some seconds, to measure the speed of the game
  void Profile(const double secs);

  ///Respond to a key, mouse click or the window being resized or closed
  void HandleEvent(const sf::Event& event);

  ///Let the time pass
  void Advance(const double secs);

  ///Show the current screen
  void Draw();

  Difficulty GetDifficulty() const noexcept { return m_difficulty; }

  ///The animation frame of the cheering player, 0 or 1
  int GetCheeringFrame() const noexcept;

  ///The music that is played
  const sf::Music& GetMusic() const noexcept { return m_music; }

  ///The name of the music track, such as 'menu' or 'maze'
  const std::string& GetMusicTrack() const noexcept { return m_music_track; }

  ///Where the URL of the website is in the about screen, in a menu of size GetMenuSize
  sf::FloatRect GetWebsiteRect() const;

  Screen GetScreen() const noexcept { return m_screen; }

  ///The sound effect that is played last, if any
  const std::optional<sf::Sound>& GetSound() const noexcept { return m_sound; }

  ///The name of the sound effect that is played last, such as 'fight_won'
  const std::string& GetSoundName() const noexcept { return m_sound_name; }

  ///Only valid when in the maze
  Session& GetSession() { return *m_session; }

  sf::RenderWindow& GetWindow() noexcept { return m_window; }

private:
  Difficulty m_difficulty;

  ///The sound effect of the current picture of the fight, see GetFightSound
  std::string m_fight_sound;

  sf::Font m_font;
  bool m_is_full_screen;
  bool m_is_sound_on;
  std::set<Key> m_keys;
  sf::Music m_music;
  std::string m_music_track;
  const std::string m_resources_folder;
  const int m_rng_seed;
  Screen m_screen;

  ///The number of seconds the current screen is shown
  double m_screen_secs;

  std::unique_ptr<Session> m_session;

  ///Uses the sound buffers, hence must be destroyed before these
  std::map<std::string, sf::SoundBuffer> m_sound_buffers;
  std::optional<sf::Sound> m_sound;
  std::string m_sound_name;

  std::map<std::string, sf::Texture> m_textures;
  sf::RenderWindow m_window;

  ///If the game has ended, go to the screen that shows this
  void CheckEnd();

  void ClickMenu(const sf::Vector2f& position);

  ///The complete text of the about screen, at the center of the screen
  sf::Text CreateAboutText() const;

  void DrawAbout();
  void DrawEnd(const std::string& text, const std::string& picture);
  void DrawInstructions();
  void DrawMaze();
  void DrawMenu();

  ///Draw a picture in a rectangle
  void DrawPicture(const std::string& name, const sf::FloatRect& target);

  ///Get a picture in 'docs/pics', by its name without extension
  const sf::Texture& GetTexture(const std::string& name);

  void HandleKeyPressed(const sf::Keyboard::Key key);
  void HandleMenuKey(const sf::Keyboard::Key key);
  void OpenWindow(const bool is_full_screen);
  ///Repeat a track in 'docs/music', by its name without extension.
  ///If that track is already playing, it goes on
  void PlayMusic(const std::string& track);

  void SelectMenuItem(const MenuItem item);
  void SetScreen(const Screen screen);

  ///Use coordinats from (0,0) to 'size', keeping the aspect ratio
  void SetViewSize(const sf::Vector2f& size);

  ///Play a sound in 'docs/sounds' once, by its name without extension
  void PlaySound(const std::string& name);

  ///Turn the music and sound effects on or off
  void ToggleSound();

  ///Play the sounds that match the pictures of a fight
  void UpdateFightSound();

  void StartMaze(const int maze_size, const int view_size, const int rng_seed);
};

///Find the folder that has the folders 'docs/pics' and 'fonts':
///the current folder, the folder of the program, or a folder above these
/// @param program the first command-line argument
std::string FindResourcesFolder(const std::string& program);

///Where the menu items are in the menu, in a menu of size GetMenuSize
sf::FloatRect GetMenuItemRect(const MenuItem item);

sf::Vector2f GetMenuSize() noexcept;

///The width and height of the maze
int GetMazeSize(const Difficulty difficulty) noexcept;

} //~namespace maziak
} //~namespace ribi

#endif // SFMLMAZIAKAPP_H
