#include "qtmaziakgamewondialog_test.h"
#include "qtmaziakgamewondialog.h"

void ribi::maziak::QtGameWonDialog_test::display()
{
  QtGameWonDialog d;
  d.show();
}

void ribi::maziak::QtGameWonDialog_test::player_is_animated()
{
  QtGameWonDialog d;
  d.show();
  QCOMPARE(d.GetFrame(), 0);
  QTRY_COMPARE(d.GetFrame(), 1);
  QTRY_COMPARE(d.GetFrame(), 0);
}

void ribi::maziak::QtGameWonDialog_test::can_be_clicked_away_after_some_time()
{
  QtGameWonDialog d;
  d.show();
  QTest::keyClick(&d, Qt::Key_Space);
  QTest::mouseClick(&d, Qt::LeftButton);
  QVERIFY(d.isVisible());
  QTest::qWait(3000);
  QVERIFY(d.isVisible());
  QTest::mouseClick(&d, Qt::LeftButton);
  QVERIFY(!d.isVisible());
}
