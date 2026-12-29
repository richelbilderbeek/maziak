#ifndef QTMAZIAKDISPLAY_TEST_H
#define QTMAZIAKDISPLAY_TEST_H

#include <QtTest/QtTest>

namespace ribi {
namespace maziak {

class QtDisplay_test : public QObject
{
    Q_OBJECT //!OCLINT

private slots:
  void constructor();
  void display();
  void solution_is_shown_temporarily();
  void escape_closes();
  void music_can_be_toggled();
  void player_walks_with_arrow_keys();
  void game_won_dialog_is_shown_and_can_be_closed();
  void game_over_dialog_is_shown_and_can_be_closed();
};

} //~namespace maziak
} //~namespace ribi

#endif // QTMAZIAKDISPLAY_TEST_H
