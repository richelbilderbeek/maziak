#include "qtmusic.h"

#include <stdexcept>

#include <QByteArray>
#include <QFile>
#include <QString>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

//A browser may refuse to play music until the player has pressed a key
//or has clicked, hence try again when that happens.
//The music is paused when the browser tab is hidden
EM_JS(void, PlayInBrowser, (const char * data, int size, int is_on), {
  const blob = new Blob([HEAPU8.slice(data, data + size)], { type: 'audio/wav' });
  if (window.maziakMusic) {
    window.maziakMusic.pause();
    URL.revokeObjectURL(window.maziakMusic.src);
  } else {
    const resume = function() {
      if (!document.hidden && window.maziakMusic.paused) {
        window.maziakMusic.play().catch(function() {});
      }
    };
    window.addEventListener('pointerdown', resume, true);
    window.addEventListener('keydown', resume, true);
    document.addEventListener('visibilitychange', function() {
      if (document.hidden) window.maziakMusic.pause();
      else resume();
    });
  }
  window.maziakMusic = new Audio(URL.createObjectURL(blob));
  window.maziakMusic.loop = true;
  window.maziakMusic.volume = 0.4;
  window.maziakMusic.muted = !is_on;
  window.maziakMusic.play().catch(function() {});
});

//As on the desktop, a new sound effect replaces the previous one
EM_JS(void, PlaySoundInBrowser, (const char * data, int size, int is_on), {
  if (window.maziakSound) window.maziakSound.pause();
  const blob = new Blob([HEAPU8.slice(data, data + size)], { type: 'audio/wav' });
  const url = URL.createObjectURL(blob);
  const sound = new Audio(url);
  sound.addEventListener('ended', function() { URL.revokeObjectURL(url); });
  sound.addEventListener('pause', function() { URL.revokeObjectURL(url); });
  sound.volume = 0.8;
  sound.muted = !is_on;
  sound.play().catch(function() {});
  window.maziakSound = sound;
});

EM_JS(void, SetSoundInBrowser, (int is_on), {
  if (window.maziakMusic) window.maziakMusic.muted = !is_on;
  if (window.maziakSound) window.maziakSound.muted = !is_on;
});
#endif // __EMSCRIPTEN__

namespace {

///Read a resource, such as 'music/menu.wav'
QByteArray ReadResource(const std::string& name)
{
  QFile file(QString::fromStdString(":/maziak/" + name));
  if (!file.open(QIODevice::ReadOnly)) throw std::runtime_error("Cannot open " + name);
  return file.readAll();
}

} //~namespace

ribi::maziak::QtMusic& ribi::maziak::QtMusic::Get() noexcept
{
  static QtMusic music;
  return music;
}

void ribi::maziak::QtMusic::Play(const std::string& track)
{
  if (track == m_track) return;
  m_track = track;
  const QByteArray data{ReadResource("music/" + track + ".wav")};
  #ifdef __EMSCRIPTEN__
  PlayInBrowser(data.constData(), static_cast<int>(data.size()), m_is_on);
  #endif // __EMSCRIPTEN__
}

void ribi::maziak::QtMusic::PlaySound(const std::string& name)
{
  m_sound = name;
  const QByteArray data{ReadResource("sounds/" + name + ".wav")};
  #ifdef __EMSCRIPTEN__
  PlaySoundInBrowser(data.constData(), static_cast<int>(data.size()), m_is_on);
  #endif // __EMSCRIPTEN__
}

void ribi::maziak::QtMusic::Toggle()
{
  m_is_on = !m_is_on;
  #ifdef __EMSCRIPTEN__
  SetSoundInBrowser(m_is_on);
  #endif // __EMSCRIPTEN__
}
