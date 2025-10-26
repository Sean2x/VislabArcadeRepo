/*
* Author: Zane Lenz
* Date: 02/21/2025
*
* Description
*
* This piece of code was written to provide an example template for how to interact with the buttons and joysticks of the
* Student Innovation Center Arcade Machine. This example uses the C++ library SFML to read input from the buttons/joysticks.
* Other libraries such SDL should work too, but SFML seems the easiest to use.
*/

/*
* Important Notes
*
* Documentation can be found here: www.sfml-dev.org/documentation/3.0.0
*
* Once downloaded, the libraries will need to be put in the right directory and linked so that the compiler can see them. Tutorials for
* this can be found on online.
*
* Depending on what IDE you use, compilation of these files can be tricky. The following line can be ran in a terminal to compile your 
* code with SFML libraries: g++ <fileName.cpp> -o <nameOfFile> -lsfml-system -lsfml-window -lsfml-audio -lsfml-graphics
*/

//Headers
//////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/String.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Joystick.hpp>
#include <SFML/Audio.hpp>
//////////////////////////////////////////////////////////////////////

//Namespaces
//////////////////////////////////////////////////////////////////////
using namespace sf;
using namespace std;
//////////////////////////////////////////////////////////////////////
int main() {

    //Grabbing initial state of the buttons/joysticks
    Joystick::update();

    //Checking that buttons/joysticks are connected
    if(Joystick::isConnected(0)) {
        cout << "Joystick Detected" << endl;
    }
    else {
        cout << "No Joysticks detected, are they connected?" << endl;
    }

    while(1) {

        //Grabbing state of the buttons/joysticks every iteration of this loop
        Joystick::update();

        if (Joystick::isButtonPressed(0, 0)) {
            cout << "Button pressed!" << endl;
        }

        //Joystick controls for moving left and right
        if (Joystick::getAxisPosition(0, Joystick::Axis::X) < -99) {
            cout << "Joystck moved left!" << endl;
        }

        if (Joystick::getAxisPosition(0, Joystick::Axis::X) > 99) {
            cout << "Joystck moved right!" << endl;
        }
    }
}