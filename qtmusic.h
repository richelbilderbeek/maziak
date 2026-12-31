#ifndef QTMUSIC_H
#define QTMUSIC_H

#include <string>

namespace ribi {
namespace maziak {

///The music and sound effects of the browser version.
///Only a browser plays these: on a desktop, the Qt version is silent.
///There is one instance, as there is one music track playing
class QtMusic
{
public:
  static QtMusic& Get() noexcept;

  ///Is there sound?
  bool IsOn() const noexcept { return m_is_on; }

  ///The name of the current track, such as 'menu' or 'maze'
  const std::string& GetTrack() const noexcept { return m_track; }

  ///Repeat a track in 'docs/music', by its name without extension.
  ///If that track is already playing, it goes on
  void Play(const std::string& track);

  ///Play a sound in 'docs/sounds' once, by its name without extension
  void PlaySound(const std::string& name);

  ///The name of the sound effect that is played last, if any
  const std::string& GetSound() const noexcept { return m_sound; }

  ///Turn the music and sound effects on or off
  void Toggle();

private:
  QtMusic() : m_is_on{true}, m_sound{}, m_track{} {}

  bool m_is_on;
  std::string m_sound;
  std::string m_track;
};

} //~namespace maziak
} //~namespace ribi

#endif // QTMUSIC_H
