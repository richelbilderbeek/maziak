#include "qtmaziakgameoverdialog_test.h"
#include "qtmaziakgameoverdialog.h"

void ribi::maziak::QtGameOverDialog_test::display()
{
  QtGameOverDialog d;
  d.show();
}

void ribi::maziak::QtGameOverDialog_test::can_be_clicked_away_after_some_time()
{
  QtGameOverDialog d;
  d.show();
  QTest::keyClick(&d, Qt::Key_Space);
  QTest::mouseClick(&d, Qt::LeftButton);
  QVERIFY(d.isVisible());
  QTest::qWait(3000);
  QVERIFY(d.isVisible());
  QTest::mouseClick(&d, Qt::LeftButton);
  QVERIFY(!d.isVisible());
}
