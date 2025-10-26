#include "mainwindow.h"
#include <QApplication>
#include <iostream>
#include <stdio.h>
#include "QMap"
//SDL Libraries
#include "SDL2/SDL.h"
//QJoysticks Libraries
#include "QJoysticks.h"
#include "QJoysticks-master/src/QJoysticks/SDL_Joysticks.h"
#include "QJoysticks-master/tests/Test_QJoysticks.h"

using namespace std;

int main(int argc, char *argv[])
{
    // cout << "ATTEMPTING TO INITIALIZE SDL_JOYSTICKS..." << endl;
    // if (SDL_Init(SDL_INIT_JOYSTICK) == -1) {
    //     cout << "SDL_JOYSTICK INITIALIZATION FAILED!!!" << endl;
    //     exit(0);
    // }
    // else {
    //     cout << "SDL_JOYSTICKS INITIALIZATION SUCCESSFUL" << endl;
    // }
    // if(SDL_NumJoysticks() < 1) {
    //     cout << "NO JOYSTICKS DETECTED!!! ARE THEY CONNECTED TO THE RASPBERRY PI?" << endl;
    //     exit(0);
    // }
    // else {
    //     cout << "JOYSTICK DETECTED, OPENING JOYSTICK" << endl;
    //     SDL_Joystick *joystick = SDL_JoystickOpen(0);
    //     cout << "JOYSTICK INSTANCE ID: " << SDL_JoystickInstanceID(joystick) << endl;
    //     cout << "JOYSTICK NAME: " << SDL_JoystickName(joystick) << endl;
    //     cout << "JOYSTICK NUMBER OF BUTTONS: " << SDL_JoystickNumButtons(joystick) << endl;
    //     cout << "JOYSTICK NUMBER OF AXES: " << SDL_JoystickNumAxes(joystick) << endl;
    // }
    QApplication a(argc, argv);
    MainWindow w;

    //  SDL_Event ev;
    //  bool run = true;
    //  while(run) {
    //      while(SDL_PollEvent(&ev) != 0) {
    //         if(ev.type == SDL_QUIT) {
    //             run = false;
    //         }
    //         else if(ev.type == SDL_JOYBUTTONDOWN) {
    //             cout << "I am here";
    //             run = false;
    //         }
    //         else if(ev.type == SDL_JOYAXISMOTION) {
    //             if(ev.jaxis.which == 0) { //I think "which" tells me what joystick I am grabbing information from
    //                 if(ev.jaxis.axis == 0) {
    //                     cout << "Left/Right: ";
    //                     cout << ev.jaxis.value;
    //                     cout << endl;
    //                     }
    //                 if(ev.jaxis.axis == 1) {
    //                     cout << "Up/Down: ";
    //                     cout << ev.jaxis.value;                            //Got SDL Joysticks working, need to integrate QJoysticks next...
    //                     cout << endl;
    //                 }
    //             }
    //         }
    //     }
    // }
    w.showFullScreen();
    //Timer goes off every iteration of loop and allows polling of SDL_Joystick events
    w.startTimer(0);
    //w.show();
    //return 0;
    return a.exec();
}
