#ifndef QTMAZIAKMENUDIALOG2_H
#define QTMAZIAKMENUDIALOG2_H

#include <QDialog>
#include "maziakdifficulty.h"

class QKeyEvent;
class QMouseEvent;
class QPaintEvent;

namespace Ui {
  class QtMaziakMenuDialog;
}

namespace ribi {
namespace maziak {

class QtMenuDialog : public QDialog
{
  Q_OBJECT //!OCLINT

public:
  /// @param rng_seed Random number generator seed. Use a negative value for
  ///   a random seed, use a positive value to set the seed
  explicit QtMenuDialog(
    const int rng_seed = -1,
    QWidget *parent = 0
  );
  QtMenuDialog(const QtMenuDialog&) = delete;
  QtMenuDialog& operator=(const QtMenuDialog&) = delete;
  ~QtMenuDialog() noexcept;

  auto GetDifficulty() const noexcept { return m_difficulty; }
  ///The width and height of the maze
  int GetMazeSize() const;

  auto GetRngSeed() const noexcept { return m_rng_seed; }

  ///The random number generator seed for the next maze:
  ///a random one, unless this dialog was given a seed
  int GetNextMazeSeed() const;

  #ifndef NDEBUG
  void DisablePopups() noexcept { m_allow_popups = false; }
  const auto& GetUi() const noexcept { return *ui; }
  #endif // NDEBUG

private:
  Ui::QtMaziakMenuDialog *ui;

  bool m_allow_popups;
  Difficulty m_difficulty;
  const int m_rng_seed;

  void keyPressEvent(QKeyEvent * event);
  void mousePressEvent(QMouseEvent * event);
  void paintEvent(QPaintEvent*);
  void OnStart();
  void OnInstructions();
  void OnAbout();

};

} //~namespace maziak
} //~namespace ribi

#endif // QTMAZIAKMENUDIALOG2_H
