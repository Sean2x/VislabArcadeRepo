#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QPixmap"
#include "QMovie"
#include "QLCDNumber"
#include "QString"
#include "QPushButton"
#include "QEvent"
#include "QInputEvent"
#include "QInputDevice"
#include "QTimer"
#include "string.h"
#include <iostream>
#include <unistd.h>
#include <filesystem>
#include "SFML/Window/Joystick.hpp"
#include "QMainWindow"
//SDL Libraries
#include "SDL2/SDL.h"

//Keeps track of amount of games on machine
#define NUMGAMES 4
#define SCREEN_WIDTH 720
#define SCREEN_HEIGHT 480

//Namespaces
using namespace std;
using namespace sf;

//StyleSheets
QString pushButtonOn = "border-radius: 15px; color: rgb(0, 255, 255); padding-top: 60px; padding-bottom: 60px; background-color: qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(20, 20, 20, 255), stop:1 rgba(0, 0, 150, 255));";
QString pushButtonOff = "border-radius: 15px; color: rgb(0, 127, 255); padding-top: 60px; padding-bottom: 60px; background-color: qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(10, 10, 10, 255), stop:1 rgba(0, 0, 75, 255));";
QString pushButtonSelected = "border-radius: 15px; "
                             "padding-top: 60px; "
                             "padding-bottom: 60px; "
                             "border: 2px, solid, rgb(255, 0 0); "
                             "color: rgb(255, 255, 255); "
                             "background-color: "
                             "qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(100, 100, 100, 255), stop:1 rgba(0, 0, 255, 255));";

int num = 0;
int i = 0;
int sel = 1;

//Game Art
QString pics[] = {"/home/zanelenz/VisLabCode/QtProjects/ThisSucks/assets/Testing3.png",
                  "/home/zanelenz/VisLabCode/QtProjects/ThisSucks/assets/Testing3.png",         //700x500px images!
                  "/home/zanelenz/VisLabCode/QtProjects/ThisSucks/assets/Testing3.png",
                  "/home/zanelenz/VisLabCode/QtProjects/ThisSucks/assets/Testing3.png"};

//Game Directories
string gameDirs[] = {"/home/zanelenz/VisLabCode/Platformer", ""};

//Game "Executables"
char* gameExec[] = {"./TombOfTiki"};

//Game Names
QString gameNames[] = {"Tomb of the Tiki", "Your Game Here", "Your Game Here2", "Your Game Here3"};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //Initializing Stuff
    ui->setupUi(this);
    QMovie *movie = new QMovie("/home/zanelenz/VisLabCode/QtProjects/ThisSucks/assets/giphy.gif");
    movie->setSpeed(150);
    ui->label->setMovie(movie);
    ui->label_2->setMovie(movie);
    ui->label_3->setPixmap(QPixmap(pics[0]));
    ui->label_4->setText(gameNames[i]);
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_2->setStyleSheet(pushButtonOff);
    movie->start();
    ui->pushButton->setFocus();
    ui->pushButton->setStyleSheet(pushButtonSelected);

    //SDL Initialization
    cout << "ATTEMPTING TO INITIALIZE SDL_JOYSTICKS..." << endl;
    if (SDL_Init(SDL_INIT_JOYSTICK) == -1) {
        cout << "SDL_JOYSTICK INITIALIZATION FAILED!!!" << endl;
        exit(0);
    }
    else {
        cout << "SDL_JOYSTICKS INITIALIZATION SUCCESSFUL" << endl;
    }
    if(SDL_NumJoysticks() < 1) {
        cout << "NO JOYSTICKS DETECTED!!! ARE THEY CONNECTED TO THE RASPBERRY PI?" << endl;
        exit(0);
    }
    else {
        int sticks = SDL_NumJoysticks();
        cout << sticks << " JOYSTICKS DETECTED, OPENING " << sticks << " JOYSTICKS" << endl;
        if(sticks == 0) {
            cout << "NO JOYSTICKS DETECTED!!! ARE THEY CONNECTED TO THE RASPBERRY PI?" << endl;
            exit(0);
        }
        else if(sticks == 1) {
            SDL_Joystick *joystick0 = SDL_JoystickOpen(0);
            cout << "JOYSTICK INSTANCE ID: " << SDL_JoystickInstanceID(joystick0) << endl;
            cout << "JOYSTICK NAME: " << SDL_JoystickName(joystick0) << endl;
            cout << "JOYSTICK NUMBER OF BUTTONS: " << SDL_JoystickNumButtons(joystick0) << endl;
            cout << "JOYSTICK NUMBER OF AXES: " << SDL_JoystickNumAxes(joystick0) << endl;
        }
        else {
            SDL_Joystick *joystick0 = SDL_JoystickOpen(0);
            cout << "JOYSTICK INSTANCE ID: " << SDL_JoystickInstanceID(joystick0) << endl;
            cout << "JOYSTICK NAME: " << SDL_JoystickName(joystick0) << endl;
            cout << "JOYSTICK NUMBER OF BUTTONS: " << SDL_JoystickNumButtons(joystick0) << endl;
            cout << "JOYSTICK NUMBER OF AXES: " << SDL_JoystickNumAxes(joystick0) << endl;
            SDL_Joystick *joystick1 = SDL_JoystickOpen(1);
            cout << "JOYSTICK INSTANCE ID: " << SDL_JoystickInstanceID(joystick1) << endl;
            cout << "JOYSTICK NAME: " << SDL_JoystickName(joystick1) << endl;
            cout << "JOYSTICK NUMBER OF BUTTONS: " << SDL_JoystickNumButtons(joystick1) << endl;
            cout << "JOYSTICK NUMBER OF AXES: " << SDL_JoystickNumAxes(joystick1) << endl;
        }
        // SDL_Joystick *joystick = SDL_JoystickOpen(0);
        // cout << "JOYSTICK INSTANCE ID: " << SDL_JoystickInstanceID(joystick) << endl;
        // cout << "JOYSTICK NAME: " << SDL_JoystickName(joystick) << endl;
        // cout << "JOYSTICK NUMBER OF BUTTONS: " << SDL_JoystickNumButtons(joystick) << endl;
        // cout << "JOYSTICK NUMBER OF AXES: " << SDL_JoystickNumAxes(joystick) << endl;
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// void MainWindow::joystickEvent(QInputEvent *event) {
//     cout << "memes" << endl;
// }

void MainWindow::postJoystickEvent(SDL_Event joyInfo) {
    QApplication::postEvent(this, new JoystickEvent(joyInfo));
}

void MainWindow::customEvent(QEvent *event) {
    if (event->type() == JOYSTICK_EVENT) {
        handleJoystickEvent(static_cast<JoystickEvent *>(event));
    }
}

void MainWindow::handleJoystickEvent(const JoystickEvent *event) {
    cout << "aehhhhshshdhdfffffffffff" << endl;
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    cout << "dahahe";
}

void MainWindow::focusEvent(QFocusEvent *event) {
    if(ui->pushButton->hasFocus() == true) {
        ui->pushButton->setStyleSheet(pushButtonSelected);
    }
    else {
        ui->pushButton->setStyleSheet(pushButtonOn);
    }
}

void MainWindow::timerEvent(QTimerEvent *event) {
    SDL_Event ev;
    if(SDL_PollEvent(&ev) != 0) {
        if(ev.type == SDL_JOYBUTTONDOWN) {
            //postJoystickEvent(ev);
            cout << "I am here" << endl;
            if(ui->pushButton->hasFocus() == true) {
                on_pushButton_clicked();
            }
            else if(ui->pushButton_2->hasFocus() == true) {
                on_pushButton_2_clicked();
            }
            else if(ui->pushButton_3->hasFocus() == true) {
                on_pushButton_3_clicked();
            }
        }
        else if(ev.type == SDL_JOYAXISMOTION) {
            if((ev.jaxis.which == 0) || (ev.jaxis.which == 1)) { //I think "which" tells me what joystick I am grabbing information from
                if(ev.jaxis.axis == 0) {
                    if(ev.jaxis.value < -1000) {
                        cout << "Right: ";
                        cout << ev.jaxis.value;
                        cout << endl;
                        //Play Button -> Right Button
                        if((ui->pushButton->hasFocus() == true) && (ui->pushButton_3->isEnabled() == true)) {
                            ui->pushButton->setStyleSheet(pushButtonOn);
                            ui->pushButton_3->setStyleSheet(pushButtonSelected);
                            ui->pushButton_3->setFocus();
                        }
                        //Left Button -> Play Button
                        else if((ui->pushButton_2->hasFocus() == true) && (ui->pushButton_2->isEnabled() == true)) {
                            ui->pushButton_2->setStyleSheet(pushButtonOn);
                            ui->pushButton->setStyleSheet(pushButtonSelected);
                            ui->pushButton->setFocus();
                        }
                        //Right Button -> Left Button
                        else if((ui->pushButton_3->hasFocus() == true) && (ui->pushButton_3->isEnabled() == true) && (ui->pushButton_2->isEnabled())) {
                            ui->pushButton_3->setStyleSheet(pushButtonOn);
                            ui->pushButton_2->setStyleSheet(pushButtonSelected);
                            ui->pushButton_2->setFocus();
                        }
                        //Close Button
                        else if(ui->pushButton_4->hasFocus() == true) {
                            ui->pushButton_4->setFocus();
                        }
                    }
                    if(ev.jaxis.value > 1000) {
                        cout << "Left: ";
                        cout << ev.jaxis.value;
                        cout << endl;
                        //Play Button -> Left Button
                        if((ui->pushButton->hasFocus() == true) && (ui->pushButton_2->isEnabled() == true)) {
                            ui->pushButton->setStyleSheet(pushButtonOn);
                            ui->pushButton_2->setStyleSheet(pushButtonSelected);
                            ui->pushButton_2->setFocus();
                        }
                        //Left Button -> Right Button
                        else if((ui->pushButton_2->hasFocus() == true) && (ui->pushButton_2->isEnabled() == true) && (ui->pushButton_3->isEnabled())) {
                            ui->pushButton_2->setStyleSheet(pushButtonOn);
                            ui->pushButton_3->setStyleSheet(pushButtonSelected);
                            ui->pushButton_3->setFocus();
                        }
                        //Right Button -> Play Button
                        else if((ui->pushButton_3->hasFocus() == true) && (ui->pushButton_3->isEnabled() == true)) {
                            ui->pushButton_3->setStyleSheet(pushButtonOn);
                            ui->pushButton->setStyleSheet(pushButtonSelected);
                            ui->pushButton->setFocus();
                        }
                        //Close Button
                        else if(ui->pushButton_4->hasFocus() == true) {
                            ui->pushButton_4->setFocus();
                        }
                    }
                }
                if(ev.jaxis.axis == 1) {
                    if(ev.jaxis.value > 1000) {
                        cout << "Up: ";
                        cout << ev.jaxis.value;
                        cout << endl;
                    }
                    if(ev.jaxis.value < -1000) {
                        cout << "Down: ";
                        cout << ev.jaxis.value;
                        cout << endl;
                    }
                }
            }
        }
    }
}

void MainWindow::on_pushButton_clicked()
{
    std::filesystem::current_path(gameDirs[i]);
    system(gameExec[i]);
}

void MainWindow::on_pushButton_2_clicked()
{
    num = num - 1;
    i = i - 1;
    if(num == 0) {
        ui->pushButton_2->setEnabled(false);
        ui->pushButton_2->setStyleSheet(pushButtonOff);
        ui->pushButton->setFocus();
        ui->pushButton->setStyleSheet(pushButtonSelected);
        ui->pushButton_3->setEnabled(true);
        ui->pushButton_3->setStyleSheet(pushButtonOn);
    }
    else {
        ui->pushButton_2->setEnabled(true);
        ui->pushButton_2->setStyleSheet(pushButtonSelected);
        ui->pushButton_3->setEnabled(true);
        ui->pushButton_3->setStyleSheet(pushButtonOn);
    }
    printf("%d\n", num);
    ui->label_3->setPixmap(QPixmap(pics[i]));
    ui->label_4->setText(gameNames[i]);
}


void MainWindow::on_pushButton_3_clicked()
{
    num = num + 1;
    i = i + 1;
    if(num == NUMGAMES - 1) {
        ui->pushButton_3->setEnabled(false);
        ui->pushButton_3->setStyleSheet(pushButtonOff);
        ui->pushButton->setFocus();
        ui->pushButton->setStyleSheet(pushButtonSelected);
        ui->pushButton_2->setEnabled(true);
        ui->pushButton_2->setStyleSheet(pushButtonOn);
    }
    else {
        ui->pushButton_3->setEnabled(true);
        ui->pushButton_3->setStyleSheet(pushButtonSelected);
        ui->pushButton_2->setEnabled(true);
        ui->pushButton_2->setStyleSheet(pushButtonOn);
    }
    printf("%d\n", num);
    ui->label_3->setPixmap(QPixmap(pics[i]));
    ui->label_4->setText(gameNames[i]);
}

void MainWindow::on_pushButton_4_clicked()
{
    this->close();
}

