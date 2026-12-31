#include "qtmaziakmenudialog_test.h"

#include <cassert>
#include <string>

#include <QApplication>
#include <QLabel>
#include <QTimer>

#include "qtmaziakmenudialog.h"
#include "ui_qtmaziakmenudialog.h"
#include "qtmusic.h"

void ribi::maziak::QtMenuDialog_test::about_is_triggered_by_a()
{
  QtMenuDialog d;
  d.show();
  d.DisablePopups();
  QTest::keyClick(
    &d,
    Qt::Key_A,
    Qt::NoModifier
  );
}

void ribi::maziak::QtMenuDialog_test::display()
{
  QtMenuDialog d;
  QTimer::singleShot(1000, &d, SLOT(close()));
  d.exec();
}

void ribi::maziak::QtMenuDialog_test::down_increases_difficulty()
{
  QtMenuDialog d;
  d.show();
  assert(d.GetDifficulty() == Difficulty::easy);
  QTest::keyClick(&d, Qt::Key_Down, Qt::NoModifier);
  assert(d.GetDifficulty() == Difficulty::medium);
  QTest::keyClick(&d, Qt::Key_Down, Qt::NoModifier);
  QVERIFY(d.GetDifficulty() == Difficulty::hard);
  //Down again and nothing happens
  QTest::keyClick(&d, Qt::Key_Down, Qt::NoModifier);
  QVERIFY(d.GetDifficulty() == Difficulty::hard);
}

void ribi::maziak::QtMenuDialog_test::each_game_has_a_new_maze()
{
  const QtMenuDialog d;
  const int a{d.GetNextMazeSeed()};
  const int b{d.GetNextMazeSeed()};
  const int c{d.GetNextMazeSeed()};
  QVERIFY(a != b || b != c);
  QCOMPARE(QtMenuDialog(42).GetNextMazeSeed(), 42);
}

void ribi::maziak::QtMenuDialog_test::instructions_is_triggered_by_i()
{
  QtMenuDialog d;
  d.show();
  d.DisablePopups();
  QTest::keyClick(
    &d,
    Qt::Key_I,
    Qt::NoModifier
  );
}

void ribi::maziak::QtMenuDialog_test::quit_is_triggered_by_esc()
{
  QtMenuDialog d;
  d.show();
  d.DisablePopups();
  QTest::keyClick(
    &d,
    Qt::Key_Escape,
    Qt::NoModifier
  );
}

void ribi::maziak::QtMenuDialog_test::quit_is_triggered_by_q()
{
  QtMenuDialog d;
  d.show();
  d.DisablePopups();
  QTest::keyClick(
    &d,
    Qt::Key_Q,
    Qt::NoModifier
  );
}

void ribi::maziak::QtMenuDialog_test::set_difficulty_to_easy_with_keyboard()
{
  QtMenuDialog d;
  d.show();
  QTest::keyClick(
    &d,
    Qt::Key_Down,
    Qt::NoModifier
  );
  assert(d.GetDifficulty() != Difficulty::easy);
  QTest::keyClick(
    &d,
    Qt::Key_Up,
    Qt::NoModifier
  );
  QVERIFY(d.GetDifficulty() == Difficulty::easy);
}

void ribi::maziak::QtMenuDialog_test::set_difficulty_to_hard_with_keyboard()
{
  QtMenuDialog d;
  d.show();
  assert(d.GetDifficulty() != Difficulty::hard);
  QTest::keyClick(
    &d,
    Qt::Key_Down,
    Qt::NoModifier
  );
  QTest::keyClick(
    &d,
    Qt::Key_Down,
    Qt::NoModifier
  );
  QVERIFY(d.GetDifficulty() == Difficulty::hard);
}

void ribi::maziak::QtMenuDialog_test::set_difficulty_to_medium_with_keyboard()
{
  QtMenuDialog d;
  d.show();
  assert(d.GetDifficulty() != Difficulty::medium);
  QTest::keyClick(
    &d,
    Qt::Key_Down,
    Qt::NoModifier
  );
  QVERIFY(d.GetDifficulty() == Difficulty::medium);
}


void ribi::maziak::QtMenuDialog_test::set_difficulty_to_easy_with_mouse()
{
  QtMenuDialog d;
  d.show();
  QTest::mouseClick(
    &d,
    Qt::LeftButton,
    Qt::NoModifier,
    d.GetUi().widget_hard->geometry().center()
  );
  assert(d.GetDifficulty() != Difficulty::easy);
  QTest::mouseClick(
    &d,
    Qt::LeftButton,
    Qt::NoModifier,
    d.GetUi().widget_easy->geometry().center()
  );
  QVERIFY(d.GetDifficulty() == Difficulty::easy);
}

void ribi::maziak::QtMenuDialog_test::set_difficulty_to_hard_with_mouse()
{
  QtMenuDialog d;
  d.show();
  assert(d.GetDifficulty() != Difficulty::hard);
  QTest::mouseClick(
    &d,
    Qt::LeftButton,
    Qt::NoModifier,
    d.GetUi().widget_hard->geometry().center()
  );
  QVERIFY(d.GetDifficulty() == Difficulty::hard);
}

void ribi::maziak::QtMenuDialog_test::set_difficulty_to_medium_with_mouse()
{
  QtMenuDialog d;
  d.show();
  assert(d.GetDifficulty() != Difficulty::medium);
  QTest::mouseClick(
    &d,
    Qt::LeftButton,
    Qt::NoModifier,
    d.GetUi().widget_medium->geometry().center()
  );
  QVERIFY(d.GetDifficulty() == Difficulty::medium);
}

void ribi::maziak::QtMenuDialog_test::start_is_triggered_by_s()
{
  QtMenuDialog d;
  d.show();
  d.DisablePopups();
  QTest::keyClick(
    &d,
    Qt::Key_S,
    Qt::NoModifier
  );
}


void ribi::maziak::QtMenuDialog_test::up_decreases_difficulty()
{
  QtMenuDialog d;
  d.show();
  QTest::keyClick(&d, Qt::Key_Down, Qt::NoModifier);
  QTest::keyClick(&d, Qt::Key_Down, Qt::NoModifier);
  QTest::keyClick(&d, Qt::Key_Down, Qt::NoModifier);
  assert(d.GetDifficulty() == Difficulty::hard);
  QTest::keyClick(&d, Qt::Key_Up, Qt::NoModifier);
  assert(d.GetDifficulty() == Difficulty::medium);
  QTest::keyClick(&d, Qt::Key_Up, Qt::NoModifier);
  assert(d.GetDifficulty() == Difficulty::easy);
  //Up again and nothing happens
  QTest::keyClick(&d, Qt::Key_Up, Qt::NoModifier);
  assert(d.GetDifficulty() == Difficulty::easy);
}

namespace {

///Press a key in the menu and close the dialog that then opens.
///Returns the type of that dialog
std::string OpenAndCloseDialog(ribi::maziak::QtMenuDialog& d, const Qt::Key key)
{
  std::string class_name;
  QTimer::singleShot(500, [&class_name, &d]()
    {
      for (QWidget * const widget: QApplication::topLevelWidgets())
      {
        if (widget == &d || !widget->isVisible()) continue;
        class_name = widget->metaObject()->className();
        widget->close();
        return;
      }
    }
  );
  QTest::keyClick(&d, key);
  return class_name;
}

} //~namespace

void ribi::maziak::QtMenuDialog_test::about_is_shown_until_closed()
{
  QtMenuDialog d;
  d.show();
  //The URL of the website can be clicked
  bool has_link{false};
  QTimer::singleShot(200, [&has_link]()
    {
      for (QWidget * const widget: QApplication::topLevelWidgets())
      {
        if (!widget->isVisible()) continue;
        for (const QLabel * const label: widget->findChildren<QLabel*>())
        {
          if (label->text().contains("href=\"https://richelbilderbeek.github.io/maziak/\""))
          {
            has_link = label->openExternalLinks()
              && (label->textInteractionFlags() & Qt::LinksAccessibleByMouse);
          }
        }
      }
    }
  );
  QCOMPARE(OpenAndCloseDialog(d, Qt::Key_A), std::string("QMessageBox"));
  QVERIFY(has_link);
  QVERIFY(d.isVisible());
}

void ribi::maziak::QtMenuDialog_test::instructions_are_shown_until_closed()
{
  QtMenuDialog d;
  d.show();
  QCOMPARE(OpenAndCloseDialog(d, Qt::Key_I), std::string("ribi::maziak::QtInstructionsDialog"));
  QVERIFY(d.isVisible());
}

void ribi::maziak::QtMenuDialog_test::maze_is_shown_until_closed()
{
  QtMenuDialog d;
  d.show();
  QCOMPARE(OpenAndCloseDialog(d, Qt::Key_S), std::string("ribi::maziak::QtDisplay"));
  QVERIFY(d.isVisible());
}

void ribi::maziak::QtMenuDialog_test::menu_items_can_be_clicked()
{
  QtMenuDialog d;
  d.DisablePopups();
  d.show();
  for (const QWidget * const widget: {
    d.GetUi().widget_start, d.GetUi().widget_instructions, d.GetUi().widget_about }
  )
  {
    QTest::mouseClick(&d, Qt::LeftButton, Qt::NoModifier, widget->geometry().center());
    QVERIFY(d.isVisible());
  }
  QTest::mouseClick(&d, Qt::LeftButton, Qt::NoModifier, d.GetUi().widget_quit->geometry().center());
  QVERIFY(!d.isVisible());
}

void ribi::maziak::QtMenuDialog_test::other_keys_are_ignored()
{
  QtMenuDialog d;
  d.show();
  QTest::keyClick(&d, Qt::Key_X);
  QVERIFY(d.isVisible());
  QVERIFY(d.GetDifficulty() == Difficulty::easy);
}

void ribi::maziak::QtMenuDialog_test::each_difficulty_is_drawn_differently()
{
  QtMenuDialog d;
  d.show();
  const QImage easy{d.grab().toImage()};
  QTest::keyClick(&d, Qt::Key_Down);
  const QImage medium{d.grab().toImage()};
  QTest::keyClick(&d, Qt::Key_Down);
  const QImage hard{d.grab().toImage()};
  QVERIFY(easy != medium);
  QVERIFY(medium != hard);
  QVERIFY(easy != hard);
}

void ribi::maziak::QtMenuDialog_test::maze_size_increases_with_difficulty()
{
  QtMenuDialog d;
  d.show();
  QCOMPARE(d.GetMazeSize(), 19);
  QTest::keyClick(&d, Qt::Key_Down);
  QCOMPARE(d.GetMazeSize(), 499);
  QTest::keyClick(&d, Qt::Key_Down);
  QCOMPARE(d.GetMazeSize(), 999);
}

void ribi::maziak::QtMenuDialog_test::menu_and_maze_have_music()
{
  QtMenuDialog d;
  d.show();
  QCOMPARE(QtMusic::Get().GetTrack(), std::string("menu"));
  std::string track_in_maze;
  QTimer::singleShot(300, [&track_in_maze]() { track_in_maze = QtMusic::Get().GetTrack(); });
  OpenAndCloseDialog(d, Qt::Key_S);
  QCOMPARE(track_in_maze, std::string("maze_easy"));
  QCOMPARE(QtMusic::Get().GetTrack(), std::string("menu"));
  const bool is_on{QtMusic::Get().IsOn()};
  QTest::keyClick(&d, Qt::Key_M);
  QCOMPARE(QtMusic::Get().IsOn(), !is_on);
  QTest::keyClick(&d, Qt::Key_M);
}

void ribi::maziak::QtMenuDialog_test::unknown_music_is_an_error()
{
  QVERIFY_THROWS_EXCEPTION(std::runtime_error, QtMusic::Get().Play("nonsense"));
  QVERIFY_THROWS_EXCEPTION(std::runtime_error, QtMusic::Get().PlaySound("nonsense"));
  QtMusic::Get().Play("menu");
}
