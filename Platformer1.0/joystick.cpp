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
#include <SFML/Window/Mouse.hpp>
//////////////////////////////////////////////////////////////////////
/*
NO LONGER NECESSARY

INTEGRATE BUTTON LOGIC INTO GUI
*/
//////////////////////////////////////////////////////////////////////
using namespace sf;
using namespace std;

bool flag = true;
bool buttonDown = false;

int main() {
    while (flag == true) {
        Joystick::update();
        if (Joystick::isConnected(0)) {      
            //cout << "Joystick detected" << endl;
            //cout << Mouse::getPosition().x << " " << Mouse::getPosition().y << "\n";
        }
        else {
            cout << "Joysticks ain't connected" << endl;
            break;
        }
        if (Joystick::isButtonPressed(0, 1) && buttonDown == false) {
            buttonDown = true;
            if (!Mouse::Button::Left) {
                cout << "button pressed\n";
            }
        }
        else if (!Joystick::isButtonPressed(0, 1) && buttonDown == true) {
            buttonDown = false;
        }
        //Joystick and button controls for moving left and right
        if (Joystick::getAxisPosition(0, Joystick::Axis::X) > 99) {
            Mouse::setPosition(Vector2i(Mouse::getPosition().x + 2, Mouse::getPosition().y));
            //cout << "Right\n";
        }
        else if (Joystick::getAxisPosition(0, Joystick::Axis::X) < -99) {
            Mouse::setPosition(Vector2i(Mouse::getPosition().x - 2, Mouse::getPosition().y));
            //cout << "Left\n";
        }
        else if (Joystick::getAxisPosition(0, Joystick::Axis::Y) > 99) {
            Mouse::setPosition(Vector2i(Mouse::getPosition().x, Mouse::getPosition().y + 2));
            //cout << "Down\n";
        }
        else if (Joystick::getAxisPosition(0, Joystick::Axis::Y) < -99) {
            Mouse::setPosition(Vector2i(Mouse::getPosition().x, Mouse::getPosition().y - 2));
            //cout << "Up\n";
        }
        else {
            continue;
        }
    }
}