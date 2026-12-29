#ifndef QTMAZIAKSPRITES_TEST_H
#define QTMAZIAKSPRITES_TEST_H

#include <QtTest/QtTest>

namespace ribi {
namespace maziak {

class QtSprites_test : public QObject
{
    Q_OBJECT //!OCLINT

private slots:
  void all_sprites_are_present();
  void images_are_correct();
  void background_is_present();
};

} //~namespace maziak
} //~namespace ribi

#endif // QTMAZIAKSPRITES_TEST_H
