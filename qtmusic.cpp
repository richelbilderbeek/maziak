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

EM_JS(void, SetSoundInBrowser, (int is_on), {
  if (window.maziakMusic) window.maziakMusic.muted = !is_on;
});
#endif // __EMSCRIPTEN__

ribi::maziak::QtMusic& ribi::maziak::QtMusic::Get() noexcept
{
  static QtMusic music;
  return music;
}

void ribi::maziak::QtMusic::Play(const std::string& track)
{
  if (track == m_track) return;
  m_track = track;
  QFile file(QString::fromStdString(":/maziak/music/" + track + ".wav"));
  if (!file.open(QIODevice::ReadOnly)) throw std::runtime_error("Cannot open the music " + track);
  const QByteArray data{file.readAll()};
  #ifdef __EMSCRIPTEN__
  PlayInBrowser(data.constData(), static_cast<int>(data.size()), m_is_on);
  #endif // __EMSCRIPTEN__
}

void ribi::maziak::QtMusic::Toggle()
{
  m_is_on = !m_is_on;
  #ifdef __EMSCRIPTEN__
  SetSoundInBrowser(m_is_on);
  #endif // __EMSCRIPTEN__
}
