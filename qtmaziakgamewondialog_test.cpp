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
