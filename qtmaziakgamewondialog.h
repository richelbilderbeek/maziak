#ifndef QTMAZIAKGAMEWONDIALOG_H
#define QTMAZIAKGAMEWONDIALOG_H

#include <QDialog>

class QTimer;

namespace Ui {
  class QtMaziakGameWonDialog;
}

namespace ribi {
namespace maziak {

class QtGameWonDialog : public QDialog
{
  Q_OBJECT //!OCLINT

public:
  explicit QtGameWonDialog(QWidget *parent = 0);
  QtGameWonDialog(const QtGameWonDialog&) = delete;
  QtGameWonDialog& operator=(const QtGameWonDialog&) = delete;
  ~QtGameWonDialog() noexcept;

  int GetFrame() const noexcept { return m_frame; }

protected:
  void mousePressEvent(QMouseEvent*);
  void keyPressEvent(QKeyEvent*);
  void showEvent(QShowEvent *);

private:
  Ui::QtMaziakGameWonDialog *ui;
  QTimer * const m_timer; //Owned by this dialog
  QTimer * const m_animation_timer; //Owned by this dialog
  bool m_allow_close;

  ///The animation frame of the cheering player, 0 or 1
  int m_frame;

  ///Show the cheering player of the current animation frame
  void ShowPlayer();

  private slots:
  void onAnimationTimer();
  void onTimer();
};

} //~namespace maziak
} //~namespace ribi

#endif // QTMAZIAKGAMEWONDIALOG_H
