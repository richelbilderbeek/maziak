#ifndef QTMAZIAKMENUDIALOG_TEST_H
#define QTMAZIAKMENUDIALOG_TEST_H

#include <QtTest/QtTest>

namespace ribi {
namespace maziak {

class QtMenuDialog_test : public QObject
{
    Q_OBJECT //!OCLINT

private slots:
  void about_is_triggered_by_a();
  void display();
  void about_is_shown_until_closed();
  void instructions_are_shown_until_closed();
  void maze_is_shown_until_closed();
  void menu_items_can_be_clicked();
  void menu_and_maze_have_music();
  void unknown_music_is_an_error();
  void other_keys_are_ignored();
  void each_difficulty_is_drawn_differently();
  void maze_size_increases_with_difficulty();
  void each_game_has_a_new_maze();
  void down_increases_difficulty();
  void instructions_is_triggered_by_i();
  void quit_is_triggered_by_esc();
  void quit_is_triggered_by_q();
  void set_difficulty_to_easy_with_keyboard();
  void set_difficulty_to_hard_with_keyboard();
  void set_difficulty_to_medium_with_keyboard();
  void set_difficulty_to_easy_with_mouse();
  void set_difficulty_to_hard_with_mouse();
  void set_difficulty_to_medium_with_mouse();
  void start_is_triggered_by_s();
  void up_decreases_difficulty();
};

} //~namespace maziak
} //~namespace ribi

#endif // QTMAZIAKMENUDIALOG_TEST_H
