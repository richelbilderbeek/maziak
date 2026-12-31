#include "qtmaziakdisplay_test.h"
#include <QApplication>
#include <QTimer>

#include "qtmaziakdisplay.h"
#include "qtmaziakgameoverdialog.h"
#include "qtmaziakgamewondialog.h"
#include "qtmusic.h"
#include "maziakgame.h"

void ribi::maziak::QtDisplay_test::constructor()
{
  const int n_cols{7};
  const int n_rows{11};
  const int rng_seed{42};
  const int view_width{9};
  const int view_height{13};
  const QtDisplay q(n_cols, n_rows, rng_seed, view_width, view_height);
  //Cannot test this in constructor: never call virtual functions in a class constructor
  QVERIFY(get_n_cols(q) == n_cols);
  QVERIFY(get_n_rows(q) == n_rows);
  QVERIFY(q.GetViewHeight() == view_height);
  QVERIFY(q.GetViewWidth() == view_width);
}

void ribi::maziak::QtDisplay_test::display()
{
  const int n_cols{7};
  const int n_rows{11};
  const int rng_seed{42};
  const int view_width{9};
  const int view_height{13};
  QtDisplay q(n_cols, n_rows, rng_seed, view_width, view_height);
  q.show();
}

void ribi::maziak::QtDisplay_test::solution_is_shown_temporarily()
{
  QtDisplay q(19, 19, 42, 11, 11);
  q.show();
  teleport_to(q.GetSession().GetGame(), MazeSquare::prisoner);
  QTRY_VERIFY(q.GetGame().GetDoShowSolution());
  QTRY_VERIFY_WITH_TIMEOUT(!q.GetGame().GetDoShowSolution(), 10000);
}

void ribi::maziak::QtDisplay_test::escape_closes()
{
  QtDisplay q(19, 19, 42, 11, 11);
  q.show();
  QTest::keyClick(&q, Qt::Key_Escape);
  QVERIFY(!q.isVisible());
}

void ribi::maziak::QtDisplay_test::player_walks_with_arrow_keys()
{
  QtDisplay q(19, 19, 42, 11, 11);
  q.show();
  const Coordinat start{get_player_coordinat(q.GetGame())};
  bool has_walked{false};
  for (const auto key: { Qt::Key_Up, Qt::Key_Right, Qt::Key_Down, Qt::Key_Left })
  {
    QTest::keyClick(&q, key);
    if (get_player_coordinat(q.GetGame()) != start) has_walked = true;
  }
  QVERIFY(has_walked);
}

void ribi::maziak::QtDisplay_test::game_won_dialog_is_shown_and_can_be_closed()
{
  QtDisplay q(19, 19, 42, 11, 11);
  q.show();
  teleport_to(q.GetSession().GetGame(), MazeSquare::exit);
  //The dialog can be closed after 2.5 seconds
  bool is_shown{false};
  QTimer::singleShot(3000, [&is_shown]()
    {
      QWidget * const dialog{QApplication::activeModalWidget()};
      is_shown = dynamic_cast<QtGameWonDialog*>(dialog) != nullptr;
      QCOMPARE(QtMusic::Get().GetTrack(), std::string("game_won"));
      QTest::keyClick(dialog, Qt::Key_Space);
    }
  );
  q.exec();
  QVERIFY(is_shown);
  QVERIFY(q.GetGame().GetState() == GameState::has_won);
}

void ribi::maziak::QtDisplay_test::game_over_dialog_is_shown_and_can_be_closed()
{
  QtDisplay q(19, 19, 42, 11, 11);
  q.show();
  //The first fight uses up the sword, the second fight is lost
  Session& session{q.GetSession()};
  for (int i = 0; i != 2; ++i)
  {
    teleport_to(session.GetGame(), MazeSquare::enemy);
    for (int j = 0; j != 20; ++j) session.Respond({});
  }
  QVERIFY(q.GetGame().GetState() == GameState::game_over);
  bool is_shown{false};
  QTimer::singleShot(3000, [&is_shown]()
    {
      QWidget * const dialog{QApplication::activeModalWidget()};
      is_shown = dynamic_cast<QtGameOverDialog*>(dialog) != nullptr;
      QCOMPARE(QtMusic::Get().GetTrack(), std::string("game_over"));
      QTest::keyClick(dialog, Qt::Key_Space);
    }
  );
  q.exec();
  QVERIFY(is_shown);
  QCOMPARE(QtMusic::Get().GetSound(), std::string("fight_lost"));
}

void ribi::maziak::QtDisplay_test::music_can_be_toggled()
{
  QtDisplay q(19, 19, 42, 11, 11);
  q.show();
  const bool is_on{QtMusic::Get().IsOn()};
  QTest::keyClick(&q, Qt::Key_M);
  QCOMPARE(QtMusic::Get().IsOn(), !is_on);
  QTest::keyClick(&q, Qt::Key_M);
  QCOMPARE(QtMusic::Get().IsOn(), is_on);
}
