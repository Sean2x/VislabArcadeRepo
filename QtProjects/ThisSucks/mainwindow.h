#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "QEvent"
#include "SDL2/SDL.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QKeyEvent;
class QInputEvent;

const QEvent::Type JOYSTICK_EVENT = static_cast<QEvent::Type>(QEvent::User + 1);

class JoystickEvent : public QEvent
{
public:
    JoystickEvent(SDL_Event joyInfo):
    QEvent(JOYSTICK_EVENT),
        m_joyInfo(joyInfo)
    {
    }

    SDL_Event getNumButtons() const {
        return m_joyInfo;
    }

private:
    SDL_Event m_joyInfo;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void postJoystickEvent(SDL_Event joyInfo);

protected:
    void keyPressEvent(QKeyEvent*) override;

    void customEvent(QEvent *event);

    void timerEvent(QTimerEvent *event) override;

    void focusEvent(QFocusEvent *event);

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

private:
    Ui::MainWindow *ui;

    void handleJoystickEvent(const JoystickEvent *event);
};

#endif // MAINWINDOW_H
