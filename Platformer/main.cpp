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

//Global variables
//////////////////////////////////////////////////////////////////////
int WIDTH = 1000;
int HEIGHT = 800;
int FPS = 60;
int PLAYER_VEL = 5;
int k = 0; //Bullshit problems call for bullshit solutions
int blockSize = 96;

//RenderWindow window(VideoMode(WIDTH, HEIGHT), "Tomb of the Tiki");
RenderWindow window(VideoMode(), "Tomb of the Tiki", Style::Fullscreen);
View view(FloatRect(0, 0, WIDTH, HEIGHT));
String backgroundImg = "assets/Background/Blue.png";
String playerImg1 = "assets/MainCharacters/MaskDude/idle.png";
String playerImgJump = "assets/MainCharacters/MaskDude/jump.png";
String playerImgFall = "assets/MainCharacters/MaskDude/fall.png";
String playerImgRun = "assets/MainCharacters/MaskDude/run.png";
String spikeHeadImg = "assets/Traps/Spike Head/IdleFix.png";
String snailImg = "assets/Enemies/Snail/Snail.png";
String terrainImg = "assets/Terrain/Terrain.png";
String spikeImg = "assets/Traps/Spikes/IdleFix.png";
String trampImg = "assets/Traps/Trampoline/IdleFix.png";

//Sound stuff
String jumpSound = "assets/Sounds/jump.wav";
String deathSound = "assets/Sounds/death.wav";
String boingSound = "assets/Sounds/boing.wav";

//Font Stuff
String gameFont = "assets/Fonts/Autosquare/autosquare/AutoSquare.otf";
//////////////////////////////////////////////////////////////////////

//Classes
//////////////////////////////////////////////////////////////////////
//Class for player character
class Player {

private:

public:
    //Holds texture for player character
    Sprite playerSprite;
    //Tells program which animation to use
    String spriteSheet;
    //Tracks animations
    int animationCount;
    //Tracks whick direction character is facing
    String direction;
    //Modifier for how much gravity effects player character
    float GRAVITY = 0.1;
    //Tracks how quickly the player is moving in the x axis
    float xVel = 0;
    //Tracks how quickly the player is moving in the y axis
    float yVel = 0;
    //Tracks how many times the player has jumped in succession
    int jumpCount = 0;
    //Not sure what this is for yet UPDATE
    int fallCount = 0;
    //Tracks whether or not the player has been hit by an obstacle
    bool hit = false;

    //Default constructor for player
    Player() {}

    //Constructor for player
    Player(Sprite sprite) {
        playerSprite = sprite;
        //playerSprite.setTexture(playerTexture);
        playerSprite.setTextureRect(IntRect(0, 0, 32, 32));
        direction = "Left";
        animationCount = 0;
        playerSprite.setPosition(Vector2f(100.0,600.0)); //100, 600
    }

    Sprite getPlayerSprite() {
        return playerSprite;
    }

    void setPlayerSprite(Sprite sprite) {
        playerSprite = sprite;
    }

    float getXVel() {
        return xVel;
    }

    float getYVel() {
        return yVel;
    }

    //Makes character jump into the air
    void jump() {
        animationCount = 0;
        if (jumpCount == 0) {
            yVel = -GRAVITY * 15;
        }
        else if (jumpCount == 1) {
            yVel = -GRAVITY * 8;
        }
        jumpCount = jumpCount + 1;
        if (jumpCount >= 1) {
            fallCount = 0;
        }
    }
    //Updates player position on screen
    void move(float dX, float dY) {
        playerSprite.setPosition(Vector2f(playerSprite.getPosition().x + dX, playerSprite.getPosition().y + dY));
    }

    //Moving character toward the left
    void moveLeft(float velocity) {
        xVel = velocity;
        direction = "Left";
        animationCount = 0;
    }

    //Moving character toward the right
    void moveRight(float velocity) {
        xVel = velocity;
        direction = "Right";
        animationCount = 0;
    }
    
    //Controls conditions of character such as position on screen and whether or not they have been hit
    void loop(int fps) {
        
        double y = (60 / fps) * GRAVITY;
        yVel = yVel + min(y, 1.0);
        move(xVel, yVel);

        if (hit == true) {
            //Die
        }

        fallCount = fallCount + 1;
        updateSprite();
    }

    //Update player rectangle
    void update() {
        playerSprite.getGlobalBounds();
    }

    void updateSprite() {
        spriteSheet = "idle";
        if (hit == true) {
            spriteSheet = "hit";
        }
        else if (yVel < 0) {
            if (jumpCount == 1) {
                spriteSheet = "jump";
            }
            else if (jumpCount == 2) {
                spriteSheet = "double_jump";
            }
        }
        else if (yVel > GRAVITY * 2) {
            spriteSheet = "fall";
        }
        else if (xVel != 0) {
            spriteSheet = "run";
        }

        
        update();
    }

    //Toggles whether or not character has been hit
    void makeHit() {
        hit = true;
    }
};

//Class for objects such as platforms and obstacles
class Object {

private:

public:
    //Holds texture for object
    Sprite objectSprite;

    //Tells program what this object is
    String name;

    //Default constructor for objects
    Object() {}

    //Constructor for objects
    Object(Sprite sprite, String word) {
        objectSprite = sprite;
        name = word;
    }

//Constructor for objects
Object(Sprite sprite, float xPos, float yPos) {
    objectSprite = sprite;
    objectSprite.setPosition(Vector2f(xPos, yPos));
}

Sprite getSprite() {
    return objectSprite;
}

void setSprite(Sprite sprite) {
    objectSprite = sprite;
}
};

//Class for GrassBlock
class GrassBlock {

private:

    //Holds object within block
    Object obj;

public:

    //Default constuctor for GrassBlock
    GrassBlock() {}

    //Constructor for GrassBlock
    GrassBlock(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for DirtBlock
class DirtBlock {

private:

    //Holds object within block
    Object obj;

public:

    //Default constuctor for DirtBlock
    DirtBlock() {}

    //Constructor for DirtBlock
    DirtBlock(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for GoldBlock
class GoldBlock {
private:

    //Holds object for gold block
    Object obj;

public:

    //Default constuctor for GoldBlock
    GoldBlock() {}

    //Constructor for GoldBlock
    GoldBlock(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for WoodPlat0
class WoodPlat0 {
private:

    //Holds object for wood platform 0
    Object obj;

public:

    //Default constuctor for WoodPlat0
    WoodPlat0() {}

    //Constructor for WoodPlat0
    WoodPlat0(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for WoodWall0
class WoodWall0 {
private:

    //Holds object for wood wall 0
    Object obj;
public:

    //Default constuctor for WoodWall0
    WoodWall0() {}

    //Constructor for WoodWall0
    WoodWall0(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }
};

//Class for StoneBlock
class StoneBlock {

private:

    //Holds object for spike
    Object obj;

public:

    //Default constuctor for stone block
    StoneBlock() {}

    //Constructor for stone block
    StoneBlock(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for StonePlatform
class StonePlatform {

private:

    //Holds object for stone platform
    Object obj;

public:

    //Default constuctor for stone block
    StonePlatform() {}

    //Constructor for stone block
    StonePlatform(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for Spike
class Spike {

private:
    
    //Holds object for spike
    Object obj;

public:

    //Default constuctor for Spike
    Spike() {}

    //Constructor for Spike
    Spike(Object object, float x, float y) {
        obj = object;
        obj.objectSprite.setPosition(x, y);
    }

    Object getObject() {
        return obj;
    }

    void setObject(Object object) {
        obj = object;
    }

};

//Class for SpikeHead
class SpikeHead {

private:

float xVel = 0;
float yVel = 0;
Sprite sprite;
String name = "SpikeHead";
    
public:

SpikeHead() {}

SpikeHead(Sprite s, float x, float y) {
    sprite = s;
    sprite.setPosition(Vector2f(x, y));
}

void move(float x, float y) {
    sprite.setPosition(Vector2f(sprite.getPosition().x + x, sprite.getPosition().y + y));
}

void moveRight(float velocity) {
    xVel = velocity;
}

void moveLeft(float velocity) {
    xVel = velocity;
}

void moveUp(float velocity) {
    yVel = velocity;
}

void moveDown(float velocity) {
    yVel = velocity;
}

void loop() {
    move(xVel, yVel);
    update();
}

void update() {
    sprite.getGlobalBounds();
}

Sprite getSprite() {
    return sprite;
}

String getName() {
    return name;
}

void setSprite(Sprite s) {
    sprite = s;
}
        
};

//Class for Snail
class Snail {

private:

float xVel = 0;
float yVel = 0;
Sprite sprite;
String name = "Snail";
    
public:

Snail() {}

Snail(Sprite s, float x, float y) {
    sprite = s;
    sprite.setPosition(Vector2f(x, y));
}

void move(float x, float y) {
    sprite.setPosition(Vector2f(sprite.getPosition().x + x, sprite.getPosition().y + y));
}

void moveRight(float velocity) {
    xVel = velocity;
}

void moveLeft(float velocity) {
    xVel = velocity;
}

void moveUp(float velocity) {
    yVel = velocity;
}

void moveDown(float velocity) {
    yVel = velocity;
}

void loop() {
    move(xVel, yVel);
    update();
}

void update() {
    sprite.getGlobalBounds();
}

Sprite getSprite() {
    return sprite;
}

String getName() {
    return name;
}

void setSprite(Sprite s) {
    sprite = s;
}
        
};

//Class for Trampoline
class Trampoline {

private:

Object obj;
int bounciness;

public:

Trampoline() {}

Trampoline(Object o, float x, float y, int b) {
    obj = o;
    obj.objectSprite.setPosition(x, y);
    bounciness = b;
}

Object getObject() {
    return obj;
}

void setObject(Object o) {
    obj = o;
}

void setBounciness(int b) {
    bounciness = b;
}

int getBounciness() {
    return bounciness;
}

};
//////////////////////////////////////////////////////////////////////
/**
*
* Function for drawing everything onto the screen
* 
* Player, obstacles, platforms, etc
*/
void draw(RectangleShape background, Player player, Object things[], int thingsLength, SpikeHead enemy, SpikeHead enemy2, SpikeHead enemy3, SpikeHead enemy4, SpikeHead enemy5, SpikeHead enemy6, SpikeHead enemy7, Text text, Text winner, int win) {
    window.draw(background);
    for (int i = 0; i < thingsLength; ++i) {
        window.draw(things[i].getSprite());
    }

    window.draw(enemy.getSprite());
    window.draw(enemy2.getSprite());
    window.draw(enemy3.getSprite());
    window.draw(enemy4.getSprite());
    window.draw(enemy5.getSprite());
    window.draw(enemy6.getSprite());
    window.draw(enemy7.getSprite());
    window.draw(player.getPlayerSprite());
    window.draw(text);
    if (win == 1) {
        window.draw(winner);
    }
}

int main() {
    //Other stuff
    Clock clk;
    int winScreen = 0;
    int lives = 0;
    RectangleShape rec(Vector2f(WIDTH + 10, HEIGHT));

    //Sprites
    Sprite playerSprite;
    Sprite grassSprite;
    Sprite spikeSprite;
    Sprite goldSprite;
    Sprite dirtSprite;
    Sprite stoneSprite;
    Sprite stonePlatformSprite;
    Sprite woodPlat0Sprite;
    Sprite woodWall0Sprite;
    Sprite spikeHeadSprite;
    Sprite snailSprite;
    Sprite trampSprite;
    //Textures
    Texture terrainTexture;
    Texture spikeTexture;
    Texture dirtTexture;
    Texture playerTexture;
    Texture playerJump;
    Texture playerFall;
    Texture playerRun;
    Texture spikeHeadTexture;
    Texture snailTexture;
    Texture trampTexture;
    //Buffers
    SoundBuffer jumpBuffer;
    SoundBuffer deathBuffer;
    SoundBuffer boingBuffer;
    //Sounds
    Sound jump;
    Sound death;
    Sound boing;

    //Fonts
    Font font;

    //Texts
    Text deaths;
    Text winner;

    //buffer.loadFromFile(jumpSound);
    //jump.setBuffer(buffer);
    window.setFramerateLimit(60);
    window.setView(view);
    terrainTexture.loadFromFile(terrainImg);
    playerTexture.loadFromFile(playerImg1);
    playerJump.loadFromFile(playerImgJump);
    playerFall.loadFromFile(playerImgFall);
    playerRun.loadFromFile(playerImgRun);
    spikeHeadTexture.loadFromFile(spikeHeadImg);
    snailTexture.loadFromFile(snailImg);
    trampTexture.loadFromFile(trampImg);

    //Creating background blue
    rec.setFillColor(Color(81, 196, 242));

    //Creating texts and fonts
    font.loadFromFile(gameFont);
    deaths.setFont(font);
    deaths.setCharacterSize(100);
    deaths.setStyle(sf::Text::Regular);
    deaths.setFillColor(Color(255, 93, 0));
    deaths.setOutlineColor(Color(144, 0, 222));
    deaths.setOutlineThickness(5);

    winner.setFont(font);
    String win = "Winner Winner\nChicken Dinner!";
    winner.setString(win);
    winner.setCharacterSize(100);
    winner.setStyle(sf::Text::Regular);
    winner.setFillColor(Color(222, 26, 227));
    winner.setOutlineColor(Color(57, 151, 245));
    winner.setOutlineThickness(5);

    //Creating player
    playerSprite.setTexture(playerTexture);
    Player player(playerSprite);
    int runX = 0; //Keeps track of where player is in run cycle
    
    //Creating grass
    grassSprite.setTexture(terrainTexture);
    grassSprite.setTextureRect(IntRect(96, 0, 48, 48));
    Object grassObject(grassSprite, "Grass");

    //Creating dirt
    dirtSprite.setTexture(terrainTexture);
    dirtSprite.setTextureRect(IntRect(96, 192, 48, 48));
    Object dirtObject(dirtSprite, "Dirt");

    //Creating gold
    goldSprite.setTexture(terrainTexture);
    goldSprite.setTextureRect(IntRect(288, 144, 32, 32));
    Object goldObject(goldSprite, "Gold");

    //Creating stone
    stoneSprite.setTexture(terrainTexture);
    stoneSprite.setTextureRect(IntRect(208, 80, 32, 32));
    Object stoneObject(stoneSprite, "Stone");

    //Creating stone platform
    stonePlatformSprite.setTexture(terrainTexture);
    stonePlatformSprite.setTextureRect(IntRect(192, 64, 48, 16));
    Object stonePlatformObject(stonePlatformSprite, "Stone");

    //Creating wood platform 0
    woodPlat0Sprite.setTexture(terrainTexture);
    woodPlat0Sprite.setTextureRect(IntRect(0, 64, 48, 9));
    Object woodPlat0Object(woodPlat0Sprite, "Wood0");

    //Creating wood wall 0
    woodWall0Sprite.setTexture(terrainTexture);
    woodWall0Sprite.setTextureRect(IntRect(0, 64, 9, 48));
    Object woodWall0Object(woodWall0Sprite, "Wood1");

    //Creating spike
    //Spike Up
    spikeTexture.loadFromFile(spikeImg);
    spikeSprite.setTexture(spikeTexture);
    //spikeSprite.setTextureRect(IntRect(0, 8, 16, 8));
    spikeSprite.setScale(3.0, 3.0);
    Object spikeObject(spikeSprite, "Spike");
    //Spike Down
    Sprite spikeSprite1 = spikeSprite;
    spikeSprite1.setRotation(180.0);
    Object spikeObject1(spikeSprite1, "Spike");
    //Spike Right
    Sprite spikeSprite2 = spikeSprite;
    spikeSprite2.setRotation(90.0);
    Object spikeObject2(spikeSprite2, "Spike");
    //Spike Small
    Sprite spikeSprite3 = spikeSprite;
    spikeSprite3.setTextureRect(IntRect(0, 0, 7, 7));
    Object spikeObject3(spikeSprite3, "Spike");
    //Spike Left
    Sprite spikeSprite4 = spikeSprite;
    spikeSprite4.setRotation(270.0);
    Object spikeObject4(spikeSprite4, "Spike");

    //Creating spikehead
    spikeHeadSprite.setTexture(spikeHeadTexture);
    spikeHeadSprite.setScale(2.0, 2.0);
    SpikeHead Bill(spikeHeadSprite, 800, 510); //800, 510
    SpikeHead Larry(spikeHeadSprite, 2750, 300);
    SpikeHead Abdul(spikeHeadSprite, 5000, 576);
    SpikeHead Zanzibar(spikeHeadSprite, 5000, 490);
    SpikeHead Wilhelm(spikeHeadSprite, 5000, 404);
    SpikeHead Marco(spikeHeadSprite, 5000, 318);
    SpikeHead Brick(spikeHeadSprite, 5000, 232);

    //Creating snail
    snailSprite.setTexture(snailTexture);
    Snail Solomon(snailSprite, 200, 200);

    //Creating trampoline
    trampSprite.setTexture(trampTexture);
    Object trampObject0(trampSprite, "Trampoline");

    //Array of all objects in level
    Object things[] = {GrassBlock(grassObject, 0, 704).getObject(), GrassBlock(grassObject, 48, 704).getObject(),
    GrassBlock(grassObject, 96, 704).getObject(), GrassBlock(grassObject, 144, 704).getObject(), GrassBlock(grassObject, 192, 704).getObject(),
    GrassBlock(grassObject, 240, 704).getObject(), GrassBlock(grassObject, 288, 704).getObject(), DirtBlock(dirtObject, 336, 704).getObject(),
    GrassBlock(grassObject, 336, 656).getObject(), GrassBlock(grassObject, 384, 656).getObject(), DirtBlock(dirtObject, 432, 656).getObject(),
    GrassBlock(grassObject, 432, 608).getObject(), DirtBlock(dirtObject, 336, 704).getObject(), DirtBlock(dirtObject, 384, 704).getObject(),
    DirtBlock(dirtObject, 432, 704).getObject(), DirtBlock(dirtObject, 480, 704).getObject(), DirtBlock(dirtObject, 480, 656).getObject(),
    DirtBlock(dirtObject, 480, 608).getObject(), DirtBlock(dirtObject, 480, 560).getObject(), DirtBlock(dirtObject, 480, 512).getObject(), 
    DirtBlock(dirtObject, 480, 464).getObject(), DirtBlock(dirtObject, 480, 416).getObject(), DirtBlock(dirtObject, 480, 368).getObject(),
    DirtBlock(dirtObject, 480, 320).getObject(), GrassBlock(grassObject, 288, 512).getObject(), GrassBlock(grassObject, 240, 512).getObject(),
    GrassBlock(grassObject, 192, 512).getObject(), Spike(spikeObject3, 336, 635).getObject(), Spike(spikeObject, 240, 491).getObject(),
    DirtBlock(dirtObject, -48, 704).getObject(), DirtBlock(dirtObject, -48, 656).getObject(), DirtBlock(dirtObject, -48, 608).getObject(),
    DirtBlock(dirtObject, -48, 560).getObject(), DirtBlock(dirtObject, -48, 512).getObject(), DirtBlock(dirtObject, -48, 464).getObject(),
    DirtBlock(dirtObject, -48, 416).getObject(), DirtBlock(dirtObject, -48, 368).getObject(), DirtBlock(dirtObject, -48, 320).getObject(),
    DirtBlock(dirtObject, -48, 272).getObject(), DirtBlock(dirtObject, -48, 224).getObject(), DirtBlock(dirtObject, -48, 176).getObject(),
    DirtBlock(dirtObject, -48, 128).getObject(), DirtBlock(dirtObject, -48, 80).getObject(), GrassBlock(grassObject, -48, 32).getObject(),
    GrassBlock(grassObject, 0, 32).getObject(), GrassBlock(grassObject, 48, 32).getObject(), GrassBlock(grassObject, 96, 32).getObject(),
    GrassBlock(grassObject, 0, 464).getObject(), GrassBlock(grassObject, 0, 368).getObject(), GrassBlock(grassObject, 0, 272).getObject(),
    WoodPlat0(woodPlat0Object, 192, 272).getObject(), WoodPlat0(woodPlat0Object, 240, 272).getObject(), WoodPlat0(woodPlat0Object, 288, 272).getObject(),
    Spike(spikeObject1, 48, 101).getObject(), Spike(spikeObject1, 96, 101).getObject(), Spike(spikeObject1, 144, 101).getObject(),
    Spike(spikeObject2, 20, 321).getObject(), Spike(spikeObject2, 21, 416).getObject(), GrassBlock(grassObject, 480, 272).getObject(),
    Spike(spikeObject3, 495, 251).getObject(), GrassBlock(grassObject, 528, 704).getObject(), GrassBlock(grassObject, 576, 704).getObject(),
    GrassBlock(grassObject, 624, 704).getObject(), GrassBlock(grassObject, 672, 704).getObject(), GrassBlock(grassObject, 720, 704).getObject(),
    StoneBlock(stoneObject, 672, 672).getObject(), StoneBlock(stoneObject, 704, 672).getObject(), StoneBlock(stoneObject, 736, 672).getObject(),
    StoneBlock(stoneObject, 704, 640).getObject(), StoneBlock(stoneObject, 736, 640).getObject(), StoneBlock(stoneObject, 736, 608).getObject(),
    StonePlatform(stonePlatformObject, 768, 608).getObject(), StonePlatform(stonePlatformObject, 816, 608).getObject(), StonePlatform(stonePlatformObject, 864, 608).getObject(),
    StonePlatform(stonePlatformObject, 1056, 608).getObject(), StonePlatform(stonePlatformObject, 1104, 608).getObject(), StonePlatform(stonePlatformObject, 1152, 608).getObject(),
    StoneBlock(stoneObject, 1200, 608).getObject(), StoneBlock(stoneObject, 1200, 640).getObject(), StoneBlock(stoneObject, 1200, 672).getObject(), 
    StoneBlock(stoneObject, 1200, 704).getObject(), StoneBlock(stoneObject, 1200, 736).getObject(), StonePlatform(stonePlatformObject, 1232, 608).getObject(),
    StonePlatform(stonePlatformObject, 1280, 608).getObject(), StonePlatform(stonePlatformObject, 1328, 608).getObject(), StonePlatform(stonePlatformObject, 1376, 608).getObject(),
    StonePlatform(stonePlatformObject, 1568, 608).getObject(), StonePlatform(stonePlatformObject, 1616, 608).getObject(), StoneBlock(stoneObject, 1664, 608).getObject(),
    StoneBlock(stoneObject, 1664, 640).getObject(), StoneBlock(stoneObject, 1664, 672).getObject(), StoneBlock(stoneObject, 1664, 704).getObject(),
    StoneBlock(stoneObject, 1664, 736).getObject(), StonePlatform(stonePlatformObject, 1696, 608).getObject(), StonePlatform(stonePlatformObject, 1744, 608).getObject(), 
    StonePlatform(stonePlatformObject, 1792, 608).getObject(), StonePlatform(stonePlatformObject, 1840, 608).getObject(), StonePlatform(stonePlatformObject, 1888, 608).getObject(),
    StonePlatform(stonePlatformObject, 1936, 608).getObject(), StonePlatform(stonePlatformObject, 1984, 608).getObject(), StonePlatform(stonePlatformObject, 2032, 608).getObject(),
    StonePlatform(stonePlatformObject, 2080, 608).getObject(), GrassBlock(grassObject, 624, 272).getObject(), GrassBlock(grassObject, 672, 272).getObject(),
    GrassBlock(grassObject, 720, 272).getObject(), GrassBlock(grassObject, 768, 272).getObject(), GrassBlock(grassObject, 816, 272).getObject(),
    DirtBlock(dirtObject, 672, 320).getObject(), DirtBlock(dirtObject, 720, 320).getObject(), DirtBlock(dirtObject, 768, 320).getObject(),
    GrassBlock(grassObject, 960, 176).getObject(), GrassBlock(grassObject, 1008, 176).getObject(), GrassBlock(grassObject, 1056, 176).getObject(),
    DirtBlock(dirtObject, 1008, 224).getObject(), DirtBlock(dirtObject, 1056, 224).getObject(), DirtBlock(dirtObject, 1104, 224).getObject(),
    GrassBlock(grassObject, 1104, 176).getObject(), GrassBlock(grassObject, 1152, 176).getObject(), GrassBlock(grassObject, 1296, 176).getObject(),
    GrassBlock(grassObject, 1344, 176).getObject(), GrassBlock(grassObject, 1392, 176).getObject(), GrassBlock(grassObject, 1440, 176).getObject(), 
    GrassBlock(grassObject, 1488, 224).getObject(), GrassBlock(grassObject, 1536, 224).getObject(), DirtBlock(dirtObject, 1344, 224).getObject(),
    DirtBlock(dirtObject, 1392, 224).getObject(), DirtBlock(dirtObject, 1440, 224).getObject(), DirtBlock(dirtObject, 1488, 272).getObject(),
    DirtBlock(dirtObject, 1440, 272).getObject(), GrassBlock(grassObject, 2128, 608).getObject(), GrassBlock(grassObject, 2176, 608).getObject(),
    GrassBlock(grassObject, 2224, 608).getObject(), GrassBlock(grassObject, 2272, 560).getObject(), GrassBlock(grassObject, 2320, 560).getObject(),
    StoneBlock(stoneObject, 2368, 736).getObject(), StoneBlock(stoneObject, 2368, 704).getObject(), StoneBlock(stoneObject, 2368, 672).getObject(),
    StoneBlock(stoneObject, 2368, 640).getObject(), StoneBlock(stoneObject, 2368, 608).getObject(), StoneBlock(stoneObject, 2368, 576).getObject(),
    StoneBlock(stoneObject, 2368, 544).getObject(), StoneBlock(stoneObject, 2368, 512).getObject(), StoneBlock(stoneObject, 2368, 480).getObject(), StoneBlock(stoneObject, 2368, 448).getObject(), 
    StoneBlock(stoneObject, 2368, 416).getObject(), StoneBlock(stoneObject, 2368, 384).getObject(), StoneBlock(stoneObject, 2368, 352).getObject(), 
    StoneBlock(stoneObject, 2368, 320).getObject(), StoneBlock(stoneObject, 2368, 288).getObject(), StoneBlock(stoneObject, 2368, 256).getObject(), 
    StoneBlock(stoneObject, 2368, 224).getObject(), StoneBlock(stoneObject, 2368, 192).getObject(), StoneBlock(stoneObject, 2368, 160).getObject(), 
    StoneBlock(stoneObject, 2368, 96).getObject(), StoneBlock(stoneObject, 2368, 64).getObject(), StoneBlock(stoneObject, 2368, 32).getObject(), StoneBlock(stoneObject, 2368, 0).getObject(),
    GrassBlock(grassObject, 2128, 464).getObject(), GrassBlock(grassObject, 2176, 464).getObject(), GrassBlock(grassObject, 2080, 464).getObject(),
    GrassBlock(grassObject, 2272, 368).getObject(), GrassBlock(grassObject, 2320, 368).getObject(), GrassBlock(grassObject, 2176, 464).getObject(), 
    GrassBlock(grassObject, 2128, 272).getObject(), GrassBlock(grassObject, 2080, 272).getObject(), GrassBlock(grassObject, 2032, 272).getObject(), 
    GrassBlock(grassObject, 2272, 176).getObject(), GrassBlock(grassObject, 2320, 176).getObject(), Spike(spikeObject1, 2320, 437).getObject(), 
    Spike(spikeObject1, 2368, 437).getObject(), Spike(spikeObject1, 2320, 245).getObject(), Spike(spikeObject1, 2368, 245).getObject(), 
    Spike(spikeObject4, 2251, 224).getObject(), Spike(spikeObject4, 2251, 416).getObject(), Spike(spikeObject2, 2197, 272).getObject(),
    StoneBlock(stoneObject, 2464, 736).getObject(), StoneBlock(stoneObject, 2464, 704).getObject(), StoneBlock(stoneObject, 2464, 672).getObject(),
    StoneBlock(stoneObject, 2464, 640).getObject(), StoneBlock(stoneObject, 2464, 608).getObject(), StoneBlock(stoneObject, 2464, 576).getObject(),
    StoneBlock(stoneObject, 2464, 544).getObject(), StoneBlock(stoneObject, 2464, 512).getObject(), StoneBlock(stoneObject, 2464, 480).getObject(), StoneBlock(stoneObject, 2464, 448).getObject(), 
    StoneBlock(stoneObject, 2464, 416).getObject(), StoneBlock(stoneObject, 2464, 384).getObject(), StoneBlock(stoneObject, 2464, 352).getObject(), 
    StoneBlock(stoneObject, 2464, 320).getObject(), StoneBlock(stoneObject, 2464, 288).getObject(), StoneBlock(stoneObject, 2464, 256).getObject(), 
    StoneBlock(stoneObject, 2464, 224).getObject(), StoneBlock(stoneObject, 2464, 192).getObject(), StoneBlock(stoneObject, 2464, 160).getObject(),
    StoneBlock(stoneObject, 2464, 96).getObject(), StoneBlock(stoneObject, 2464, 64).getObject(), StoneBlock(stoneObject, 2464, 32).getObject(), StoneBlock(stoneObject, 2464, 0).getObject(),
    StoneBlock(stoneObject, 2592, 736).getObject(), StoneBlock(stoneObject, 2592, 704).getObject(), StoneBlock(stoneObject, 2592, 672).getObject(),
    StoneBlock(stoneObject, 2592, 640).getObject(), StoneBlock(stoneObject, 2592, 608).getObject(), StoneBlock(stoneObject, 2592, 576).getObject(),
    StoneBlock(stoneObject, 2592, 544).getObject(), StoneBlock(stoneObject, 2592, 480).getObject(), StoneBlock(stoneObject, 2592, 448).getObject(),
    StoneBlock(stoneObject, 2592, 416).getObject(), StoneBlock(stoneObject, 2592, 384).getObject(), StoneBlock(stoneObject, 2592, 352).getObject(),
    StoneBlock(stoneObject, 2592, 320).getObject(), StoneBlock(stoneObject, 2592, 288).getObject(), StoneBlock(stoneObject, 2592, 256).getObject(),
    StoneBlock(stoneObject, 2592, 224).getObject(), StoneBlock(stoneObject, 2592, 192).getObject(), StoneBlock(stoneObject, 2592, 160).getObject(),
    StoneBlock(stoneObject, 2592, 128).getObject(), StoneBlock(stoneObject, 2592, 96).getObject(), StoneBlock(stoneObject, 2592, 64).getObject(),
    StoneBlock(stoneObject, 2592, 32).getObject(), StoneBlock(stoneObject, 2592, 0).getObject(), Spike(spikeObject2, 2517, 288).getObject(),
    Spike(spikeObject4, 2571, 288).getObject(), Spike(spikeObject4, 2571, 416).getObject(), Spike(spikeObject2, 2517, 544).getObject(), Trampoline(trampObject0, 2776, 800, -50).getObject(),
    StoneBlock(stoneObject, 2968, 736).getObject(), StoneBlock(stoneObject, 2968, 704).getObject(), StoneBlock(stoneObject, 2968, 672).getObject(),
    StoneBlock(stoneObject, 2968, 640).getObject(), StoneBlock(stoneObject, 2968, 608).getObject(), StoneBlock(stoneObject, 2968, 576).getObject(),
    StoneBlock(stoneObject, 2968, 544).getObject(), StoneBlock(stoneObject, 2968, 512).getObject(), StoneBlock(stoneObject, 2968, 480).getObject(),
    StoneBlock(stoneObject, 2968, 448).getObject(), StoneBlock(stoneObject, 2968, 416).getObject(), StoneBlock(stoneObject, 2968, 384).getObject(),
    StoneBlock(stoneObject, 2968, 352).getObject(), StoneBlock(stoneObject, 2968, 320).getObject(), StoneBlock(stoneObject, 2968, 288).getObject(),
    StoneBlock(stoneObject, 3128, 736).getObject(), StoneBlock(stoneObject, 3128, 704).getObject(), StoneBlock(stoneObject, 3128, 672).getObject(),
    StoneBlock(stoneObject, 3128, 640).getObject(), StoneBlock(stoneObject, 3128, 608).getObject(), StoneBlock(stoneObject, 3128, 576).getObject(),
    StoneBlock(stoneObject, 3128, 544).getObject(), StoneBlock(stoneObject, 3128, 512).getObject(), StoneBlock(stoneObject, 3128, 480).getObject(),
    StoneBlock(stoneObject, 3128, 416).getObject(), StoneBlock(stoneObject, 3128, 384).getObject(), StoneBlock(stoneObject, 3128, 352).getObject(),
    StoneBlock(stoneObject, 3128, 320).getObject(), StoneBlock(stoneObject, 3128, 288).getObject(), StoneBlock(stoneObject, 3128, 256).getObject(),
    StoneBlock(stoneObject, 3128, 224).getObject(), StoneBlock(stoneObject, 3128, 192).getObject(), StoneBlock(stoneObject, 3128, 160).getObject(),
    StoneBlock(stoneObject, 3128, 128).getObject(), StoneBlock(stoneObject, 3128, 96).getObject(), StoneBlock(stoneObject, 3128, 64).getObject(),
    StoneBlock(stoneObject, 3128, 32).getObject(), StoneBlock(stoneObject, 3096, 512).getObject(), Spike(spikeObject3, 3098, 491).getObject(), 
    StoneBlock(stoneObject, 3096, 384).getObject(), WoodPlat0(woodPlat0Object, 3160, 384).getObject(), StoneBlock(stoneObject, 3160, 480).getObject(),
    Trampoline(trampObject0, 3224, 800, -50).getObject(), WoodPlat0(woodPlat0Object, 3448, 384).getObject(), WoodPlat0(woodPlat0Object, 3496, 384).getObject(),
    Trampoline(trampObject0, 3720, 800, -50).getObject(), Trampoline(trampObject0, 4008, 800, -50).getObject(), Trampoline(trampObject0, 4296, 800, -50).getObject(),
    GrassBlock(grassObject, 4664, 480).getObject(), GrassBlock(grassObject, 4712, 480).getObject(), GrassBlock(grassObject, 4760, 480).getObject(),
    GrassBlock(grassObject, 3720, 32).getObject(), GrassBlock(grassObject, 4008, 32).getObject(), GrassBlock(grassObject, 4296, 32).getObject(), //DELETE BEFORE RELEASE
    GrassBlock(grassObject, 4808, 432).getObject(), GrassBlock(grassObject, 4856, 432).getObject(), GrassBlock(grassObject, 4904, 336).getObject(),
    DirtBlock(dirtObject, 4904, 384).getObject(), GrassBlock(grassObject, 4904, 144).getObject(), GrassBlock(grassObject, 4952, 96).getObject(),
    DirtBlock(dirtObject, 4904, 432).getObject(), DirtBlock(dirtObject, 4904, 480).getObject(), DirtBlock(dirtObject, 4904, 528).getObject(),
    DirtBlock(dirtObject, 4904, 576).getObject(), DirtBlock(dirtObject, 4904, 624).getObject(), DirtBlock(dirtObject, 4904, 672).getObject(),
    DirtBlock(dirtObject, 4952, 672).getObject(), DirtBlock(dirtObject, 5000, 720).getObject(), DirtBlock(dirtObject, 5048, 720).getObject(),
    DirtBlock(dirtObject, 5096, 720).getObject(), DirtBlock(dirtObject, 5144, 720).getObject(), DirtBlock(dirtObject, 5192, 720).getObject(),
    DirtBlock(dirtObject, 5240, 720).getObject(), DirtBlock(dirtObject, 5288, 720).getObject(), DirtBlock(dirtObject, 5336, 720).getObject(),
    DirtBlock(dirtObject, 5384, 720).getObject(), DirtBlock(dirtObject, 5432, 720).getObject(), DirtBlock(dirtObject, 5480, 720).getObject(),
    DirtBlock(dirtObject, 5528, 720).getObject(), DirtBlock(dirtObject, 5576, 720).getObject(), DirtBlock(dirtObject, 5624, 720).getObject(),
    DirtBlock(dirtObject, 5672, 720).getObject(), DirtBlock(dirtObject, 5720, 720).getObject(), DirtBlock(dirtObject, 5768, 720).getObject(),
    GrassBlock(grassObject, 5000, 96).getObject(), GrassBlock(grassObject, 5048, 96).getObject(), GrassBlock(grassObject, 5096, 96).getObject(),
    GrassBlock(grassObject, 5144, 48).getObject(), GrassBlock(grassObject, 5192, 48).getObject(), GrassBlock(grassObject, 5240, 96).getObject(),
    GrassBlock(grassObject, 5288, 96).getObject(), GrassBlock(grassObject, 5336, 96).getObject(), GrassBlock(grassObject, 5384, 96).getObject(),
    GrassBlock(grassObject, 5432, 48).getObject(), GrassBlock(grassObject, 5480, 48).getObject(), GrassBlock(grassObject, 5528, 48).getObject(),
    GrassBlock(grassObject, 5576, 96).getObject(), GrassBlock(grassObject, 5624, 96).getObject(), GrassBlock(grassObject, 5672, 96).getObject(),
    DirtBlock(dirtObject, 5720, 96).getObject(), DirtBlock(dirtObject, 5768, 96).getObject(), DirtBlock(dirtObject, 5768, 48).getObject(),
    GrassBlock(grassObject, 5720, 48).getObject(), GrassBlock(grassObject, 5768, 0).getObject(),
    WoodWall0(woodWall0Object, 5048, 624).getObject(), WoodWall0(woodWall0Object, 5048, 576).getObject(), WoodWall0(woodWall0Object, 5048, 528).getObject(),
    WoodWall0(woodWall0Object, 5048, 480).getObject(), WoodWall0(woodWall0Object, 5048, 432).getObject(), WoodWall0(woodWall0Object, 5048, 384).getObject(),
    WoodWall0(woodWall0Object, 5048, 336).getObject(), WoodWall0(woodWall0Object, 5048, 288).getObject(), WoodWall0(woodWall0Object, 5048, 240).getObject(),
    WoodWall0(woodWall0Object, 5048, 192).getObject(), WoodWall0(woodWall0Object, 5048, 144).getObject(),
    WoodWall0(woodWall0Object, 5192, 624).getObject(), WoodWall0(woodWall0Object, 5192, 576).getObject(), WoodWall0(woodWall0Object, 5192, 528).getObject(),
    WoodWall0(woodWall0Object, 5192, 480).getObject(), WoodWall0(woodWall0Object, 5192, 432).getObject(), WoodWall0(woodWall0Object, 5192, 384).getObject(),
    WoodWall0(woodWall0Object, 5192, 336).getObject(), WoodWall0(woodWall0Object, 5192, 288).getObject(), WoodWall0(woodWall0Object, 5192, 240).getObject(),
    WoodPlat0(woodPlat0Object, 5048, 624).getObject(), WoodPlat0(woodPlat0Object, 5096, 624).getObject(), WoodWall0(woodWall0Object, 5192, 672).getObject(),
    WoodWall0(woodWall0Object, 5336, 624).getObject(), WoodWall0(woodWall0Object, 5336, 576).getObject(), WoodWall0(woodWall0Object, 5336, 528).getObject(),
    WoodWall0(woodWall0Object, 5336, 480).getObject(), WoodWall0(woodWall0Object, 5336, 432).getObject(), WoodWall0(woodWall0Object, 5336, 384).getObject(),
    WoodWall0(woodWall0Object, 5336, 336).getObject(), WoodWall0(woodWall0Object, 5336, 288).getObject(), WoodWall0(woodWall0Object, 5336, 240).getObject(),
    WoodWall0(woodWall0Object, 5336, 192).getObject(), WoodWall0(woodWall0Object, 5336, 144).getObject(),
    WoodWall0(woodWall0Object, 5480, 624).getObject(), WoodWall0(woodWall0Object, 5480, 576).getObject(), WoodWall0(woodWall0Object, 5480, 528).getObject(),
    WoodWall0(woodWall0Object, 5480, 480).getObject(), WoodWall0(woodWall0Object, 5480, 432).getObject(), WoodWall0(woodWall0Object, 5480, 384).getObject(),
    WoodWall0(woodWall0Object, 5480, 336).getObject(), WoodWall0(woodWall0Object, 5480, 288).getObject(), WoodWall0(woodWall0Object, 5480, 240).getObject(), WoodWall0(woodWall0Object, 5480, 672).getObject(),
    WoodPlat0(woodPlat0Object, 5104, 528).getObject(), WoodPlat0(woodPlat0Object, 5152, 528).getObject(), 
    WoodPlat0(woodPlat0Object, 5048, 432).getObject(), WoodPlat0(woodPlat0Object, 5096, 432).getObject(), 
    WoodPlat0(woodPlat0Object, 5104, 336).getObject(), WoodPlat0(woodPlat0Object, 5152, 336).getObject(),
    WoodPlat0(woodPlat0Object, 5192, 528).getObject(), WoodPlat0(woodPlat0Object, 5240, 528).getObject(), 
    WoodPlat0(woodPlat0Object, 5248, 432).getObject(), WoodPlat0(woodPlat0Object, 5296, 432).getObject(), 
    WoodPlat0(woodPlat0Object, 5192, 336).getObject(), WoodPlat0(woodPlat0Object, 5240, 336).getObject(),
    WoodPlat0(woodPlat0Object, 5248, 624).getObject(), WoodPlat0(woodPlat0Object, 5296, 624).getObject(),
    WoodPlat0(woodPlat0Object, 5388, 624).getObject(), WoodPlat0(woodPlat0Object, 5388, 528).getObject(),
    WoodPlat0(woodPlat0Object, 5388, 432).getObject(), WoodPlat0(woodPlat0Object, 5388, 336).getObject(),
    WoodPlat0(woodPlat0Object, 5480, 240).getObject(), WoodPlat0(woodPlat0Object, 5528, 240).getObject(), WoodPlat0(woodPlat0Object, 5576, 240).getObject(),
    WoodPlat0(woodPlat0Object, 5624, 240).getObject(), WoodPlat0(woodPlat0Object, 5672, 240).getObject(), 
    WoodPlat0(woodPlat0Object, 5528, 336).getObject(), WoodPlat0(woodPlat0Object, 5576, 336).getObject(), WoodPlat0(woodPlat0Object, 5624, 336).getObject(),
    WoodPlat0(woodPlat0Object, 5672, 336).getObject(), WoodPlat0(woodPlat0Object, 5720, 336).getObject(),
    WoodPlat0(woodPlat0Object, 5480, 432).getObject(), WoodPlat0(woodPlat0Object, 5528, 432).getObject(), WoodPlat0(woodPlat0Object, 5576, 432).getObject(),
    WoodPlat0(woodPlat0Object, 5624, 432).getObject(), WoodPlat0(woodPlat0Object, 5672, 432).getObject(),
    WoodPlat0(woodPlat0Object, 5576, 528).getObject(), WoodPlat0(woodPlat0Object, 5624, 528).getObject(),
    WoodPlat0(woodPlat0Object, 5672, 528).getObject(), WoodPlat0(woodPlat0Object, 5720, 528).getObject(),
    WoodWall0(woodWall0Object, 5768, 144).getObject(), WoodWall0(woodWall0Object, 5768, 192).getObject(), WoodWall0(woodWall0Object, 5768, 240).getObject(),
    WoodWall0(woodWall0Object, 5768, 288).getObject(), WoodWall0(woodWall0Object, 5768, 336).getObject(), WoodWall0(woodWall0Object, 5768, 384).getObject(),
    WoodWall0(woodWall0Object, 5768, 432).getObject(), WoodWall0(woodWall0Object, 5768, 480).getObject(), WoodWall0(woodWall0Object, 5768, 512).getObject(),
    GrassBlock(grassObject, 5864, 672).getObject(), GrassBlock(grassObject, 5912, 672).getObject(), GrassBlock(grassObject, 5960, 672).getObject(),
    GrassBlock(grassObject, 6008, 672).getObject(), GrassBlock(grassObject, 6056, 672).getObject(), GrassBlock(grassObject, 6200, 624).getObject(),
    GrassBlock(grassObject, 6248, 624).getObject(), GrassBlock(grassObject, 6296, 624).getObject(),
    StoneBlock(stoneObject, 6344, 624).getObject(), StoneBlock(stoneObject, 6376, 624).getObject(), StoneBlock(stoneObject, 6408, 624).getObject(),
    StoneBlock(stoneObject, 6440, 624).getObject(), StoneBlock(stoneObject, 6472, 624).getObject(), StoneBlock(stoneObject, 6504, 624).getObject(),
    StoneBlock(stoneObject, 6536, 624).getObject(), StoneBlock(stoneObject, 6568, 624).getObject(), StoneBlock(stoneObject, 6600, 624).getObject(),
    StoneBlock(stoneObject, 6440, 496).getObject(), StoneBlock(stoneObject, 6472, 496).getObject(), StoneBlock(stoneObject, 6504, 496).getObject(),
    StoneBlock(stoneObject, 6344, 496).getObject(), StoneBlock(stoneObject, 6376, 496).getObject(), StoneBlock(stoneObject, 6408, 496).getObject(),
    StoneBlock(stoneObject, 6312, 496).getObject(), StoneBlock(stoneObject, 6344, 496).getObject(), StoneBlock(stoneObject, 6376, 496).getObject(),
    StoneBlock(stoneObject, 6216, 496).getObject(), StoneBlock(stoneObject, 6248, 496).getObject(), StoneBlock(stoneObject, 6280, 496).getObject(),
    StoneBlock(stoneObject, 5992, 496).getObject(), StoneBlock(stoneObject, 6024, 496).getObject(), StoneBlock(stoneObject, 6056, 496).getObject(),
    StoneBlock(stoneObject, 5896, 496).getObject(), StoneBlock(stoneObject, 5928, 496).getObject(), StoneBlock(stoneObject, 5960, 496).getObject(),
    StoneBlock(stoneObject, 5896, 368).getObject(), StoneBlock(stoneObject, 5928, 368).getObject(), StoneBlock(stoneObject, 5960, 368).getObject(),
    StoneBlock(stoneObject, 5992, 368).getObject(), StoneBlock(stoneObject, 6024, 368).getObject(), StoneBlock(stoneObject, 6056, 368).getObject(),
    StoneBlock(stoneObject, 6088, 368).getObject(), StoneBlock(stoneObject, 6120, 368).getObject(), StoneBlock(stoneObject, 6152, 368).getObject(),
    StoneBlock(stoneObject, 6184, 368).getObject(), StoneBlock(stoneObject, 6216, 368).getObject(), StoneBlock(stoneObject, 6248, 368).getObject(),
    StoneBlock(stoneObject, 6280, 368).getObject(), StoneBlock(stoneObject, 6312, 368).getObject(), StoneBlock(stoneObject, 6344, 368).getObject(),
    StoneBlock(stoneObject, 6376, 368).getObject(), StoneBlock(stoneObject, 6408, 368).getObject(), StoneBlock(stoneObject, 6440, 368).getObject(),
    StoneBlock(stoneObject, 6472, 368).getObject(), StoneBlock(stoneObject, 6504, 368).getObject(), StoneBlock(stoneObject, 6536, 368).getObject(), 
    StoneBlock(stoneObject, 5864, 240).getObject(), StoneBlock(stoneObject, 5832, 240).getObject(), StoneBlock(stoneObject, 6568, 368).getObject(), StoneBlock(stoneObject, 6504, 240).getObject(),
    StoneBlock(stoneObject, 6408, 240).getObject(), StoneBlock(stoneObject, 6440, 240).getObject(), StoneBlock(stoneObject, 6472, 240).getObject(),
    StoneBlock(stoneObject, 6312, 240).getObject(), StoneBlock(stoneObject, 6344, 240).getObject(), StoneBlock(stoneObject, 6376, 240).getObject(),
    StoneBlock(stoneObject, 6216, 240).getObject(), StoneBlock(stoneObject, 6248, 240).getObject(), StoneBlock(stoneObject, 6280, 240).getObject(),
    StoneBlock(stoneObject, 6184, 240).getObject(), StoneBlock(stoneObject, 6152, 240).getObject(), StoneBlock(stoneObject, 6120, 240).getObject(),
    StoneBlock(stoneObject, 6088, 240).getObject(), StoneBlock(stoneObject, 6056, 240).getObject(), StoneBlock(stoneObject, 6024, 240).getObject(),
    StoneBlock(stoneObject, 5992, 240).getObject(), StoneBlock(stoneObject, 5960, 240).getObject(), StoneBlock(stoneObject, 5928, 240).getObject(), StoneBlock(stoneObject, 5896, 240).getObject(),
    StoneBlock(stoneObject, 5960, 112).getObject(), StoneBlock(stoneObject, 5928, 112).getObject(), StoneBlock(stoneObject, 5896, 112).getObject(),
    StoneBlock(stoneObject, 5928, 112).getObject(), StoneBlock(stoneObject, 5960, 112).getObject(), StoneBlock(stoneObject, 5992, 112).getObject(),
    StoneBlock(stoneObject, 6024, 112).getObject(), StoneBlock(stoneObject, 6056, 112).getObject(), StoneBlock(stoneObject, 6088, 112).getObject(),
    StoneBlock(stoneObject, 6120, 112).getObject(), StoneBlock(stoneObject, 6152, 112).getObject(), StoneBlock(stoneObject, 6184, 112).getObject(),
    StoneBlock(stoneObject, 6216, 112).getObject(), StoneBlock(stoneObject, 6248, 112).getObject(), StoneBlock(stoneObject, 6280, 112).getObject(),
    StoneBlock(stoneObject, 6312, 112).getObject(), StoneBlock(stoneObject, 6344, 112).getObject(), StoneBlock(stoneObject, 6376, 112).getObject(),
    StoneBlock(stoneObject, 6408, 112).getObject(), StoneBlock(stoneObject, 6440, 112).getObject(), StoneBlock(stoneObject, 6472, 112).getObject(),
    StoneBlock(stoneObject, 6504, 112).getObject(), StoneBlock(stoneObject, 6536, 112).getObject(), StoneBlock(stoneObject, 6568, 112).getObject(),
    StoneBlock(stoneObject, 6600, 112).getObject(), StoneBlock(stoneObject, 6632, 112).getObject(), StoneBlock(stoneObject, 6664, 112).getObject(),
    StoneBlock(stoneObject, 6600, 592).getObject(), StoneBlock(stoneObject, 6600, 560).getObject(), StoneBlock(stoneObject, 6600, 528).getObject(),
    StoneBlock(stoneObject, 6600, 496).getObject(), StoneBlock(stoneObject, 6600, 464).getObject(), StoneBlock(stoneObject, 6600, 432).getObject(),
    StoneBlock(stoneObject, 6600, 400).getObject(), StoneBlock(stoneObject, 6600, 368).getObject(), StoneBlock(stoneObject, 6600, 336).getObject(),
    StoneBlock(stoneObject, 6600, 304).getObject(), StoneBlock(stoneObject, 6600, 272).getObject(), StoneBlock(stoneObject, 6600, 240).getObject(),
    StoneBlock(stoneObject, 6600, 208).getObject(), StoneBlock(stoneObject, 6600, 176).getObject(), StoneBlock(stoneObject, 6600, 144).getObject(),
    Trampoline(trampObject0, 6764, 800, -50).getObject(),
    GrassBlock(grassObject, 6984, 672).getObject(), GrassBlock(grassObject, 7032, 672).getObject(), GrassBlock(grassObject, 7080, 672).getObject(),
    GrassBlock(grassObject, 7128, 672).getObject(), GrassBlock(grassObject, 7176, 672).getObject(), GrassBlock(grassObject, 7224, 672).getObject(),
    GoldBlock(goldObject, 7176, 640).getObject(), 
    Spike(spikeObject3, 5200, 508).getObject(), Spike(spikeObject3, 5316, 412).getObject(), Spike(spikeObject, 5200, 316).getObject(),
    Spike(spikeObject3, 5200, 700).getObject(), Spike(spikeObject3, 5316, 604).getObject(), Spike(spikeObject, 5148, 316).getObject(),
    Spike(spikeObject1, 5434, 654).getObject(), Spike(spikeObject1, 5434, 558).getObject(), Spike(spikeObject1, 5434, 462).getObject(),
    Spike(spikeObject1, 5434, 366).getObject(), Spike(spikeObject3, 5626, 220).getObject(), Spike(spikeObject, 5626, 700).getObject(),
    Spike(spikeObject, 5954, 652).getObject(), Spike(spikeObject1, 6026, 548).getObject(), Spike(spikeObject3, 6226, 604).getObject(),
    Spike(spikeObject3, 6526, 604).getObject(), Spike(spikeObject3, 6226, 476).getObject(), Spike(spikeObject3, 6026, 476).getObject(),
    Spike(spikeObject3, 5910, 476).getObject(), Spike(spikeObject3, 5910, 348).getObject(), Spike(spikeObject3, 6000, 348).getObject(),
    Spike(spikeObject3, 6100, 348).getObject(), Spike(spikeObject3, 6200, 348).getObject(), Spike(spikeObject3, 6300, 348).getObject(),
    Spike(spikeObject3, 6400, 348).getObject(), Spike(spikeObject3, 6500, 348).getObject(), Spike(spikeObject3, 6300, 220).getObject(),};

    //Pointers can go to hell
    int thingsLength = sizeof(things) / sizeof(things[0]);

    //Tracks whether or not jump button is pressed to allow for multiple jumps
    bool jumpButton = false;
    bool toggle = false; //Bill
    bool toggle2 = false; //Larry
    bool toggle3 = false; //Abdul, Zanzibar, Wilhelm, Marco, Brick
    
    while (window.isOpen()) {                                                                               //Joystick supports
    String lifeCount = "DEATHS: " + to_string(lives);
        Event event;                                                                                        //X, Y, Z, R, U, PovX, PovY axis
        window.pollEvent(event);                                                                            //X: Left and Right
                                                                                                            //Y: Forward Backward
        // Joystick::update();                                                                               //Z, R, U, PovX, PovY: ???
        // if (Joystick::isConnected(0)) {      
        //     //cout << "Joystick detected" << endl;                                                            //To Do List
        // }                                                                                                   //Finish level
        // else {                                                                                              //Add animations
        //     //cout << "Joysticks ain't connected" << endl;
        //     window.close();
        // }

        // //Request for closing the window
        // if (event.type == Event::Closed) {
        //     window.close();
        // }
        // if ((Joystick::isButtonPressed(0, 0)) || (Joystick::isButtonPressed(1, 0))) {
        //     window.close();
        // }
        // //Joystick and button controls for moving left and right
        // if ((Joystick::getAxisPosition(0, Joystick::Axis::X) > 99) || (Joystick::getAxisPosition(1, Joystick::Axis::X) > 99)) {
        //     player.moveRight(-3);
        //     if (player.yVel == 0) {
        //         player.playerSprite.setTexture(playerRun);
        //         player.playerSprite.setTextureRect(IntRect(runX, 0, 32, 32));
        //         if (clk.getElapsedTime().asMilliseconds()  > 40.0f) {
        //             if (runX >= 352) {
        //                 runX = 0;
        //             }
        //             runX = runX + 32;
        //             clk.restart();
        //         }
        //         if (runX < 0 || runX >= 352) {
        //             runX = 0;
        //         }
        //     }
        // }
        // else if ((Joystick::getAxisPosition(0, Joystick::Axis::X) < -99) || (Joystick::getAxisPosition(1, Joystick::Axis::X) < -99)) {
        //     player.moveLeft(3);
        //     if (player.yVel == 0) {
        //         player.playerSprite.setTexture(playerRun);
        //         player.playerSprite.setTextureRect(IntRect(runX, 0, 32, 32));
        //         if (clk.getElapsedTime().asMilliseconds()  > 40.0f) {
        //             if (runX >= 352) {
        //                 runX = 0;
        //             }
        //             runX = runX + 32;
        //             clk.restart();
        //         }
        //         if (runX < 0 || runX >= 352) {
        //             runX = 0;
        //         }
        //     }
        // }
        // else {
        //     player.xVel = 0;
        //     player.playerSprite.setTexture(playerTexture);
        // }
        // //Controls for joystick and button jumping
        // if (((Joystick::isButtonPressed(0, 1)) || (Joystick::isButtonPressed(1, 1))) && jumpButton == false && player.jumpCount < 2) {
        //     jumpBuffer.loadFromFile(jumpSound);
        //     jump.setBuffer(jumpBuffer);
        //     jump.play();    
        //     jumpButton = true;
        //     player.jump();
        // }
        // else if (((!Joystick::isButtonPressed(0, 1)) && (!Joystick::isButtonPressed(1, 1))) && jumpButton == true) {
        //     jumpButton = false;
        // }
        if (Keyboard::isKeyPressed(Keyboard::Q)) {
            window.close();
        }
        //Keyboard controls for moving left and right
        if (Keyboard::isKeyPressed(Keyboard::A)) {
            player.moveLeft(-3);
            if (player.yVel == 0) {
                player.playerSprite.setTexture(playerRun);
                player.playerSprite.setTextureRect(IntRect(runX, 0, 32, 32));
                if (clk.getElapsedTime().asMilliseconds()  > 40.0f) {
                    if (runX >= 352) {
                        runX = 0;
                    }
                    runX = runX + 32;
                    clk.restart();
                }
                if (runX < 0 || runX >= 352) {
                    runX = 0;
                }
            }
        }
        else if (Keyboard::isKeyPressed(Keyboard::D)) {
            player.moveRight(3);
            if (player.yVel == 0) {
                player.playerSprite.setTexture(playerRun);
                player.playerSprite.setTextureRect(IntRect(runX, 0, 32, 32));
                if (clk.getElapsedTime().asMilliseconds()  > 40.0f) {
                    if (runX >= 352) {
                        runX = 0;
                    }
                    runX = runX + 32;
                    clk.restart();
                }
                if (runX < 0 || runX >= 352) {
                    runX = 0;
                }
            }
        }
        else {
            player.xVel = 0;
            player.playerSprite.setTexture(playerTexture);
        }
        //Controls for keyboard jumping
        if (Keyboard::isKeyPressed(Keyboard::Space) && jumpButton == false && player.jumpCount < 2) {
            jumpBuffer.loadFromFile(jumpSound);
            jump.setBuffer(jumpBuffer);
            jump.play();            
            jumpButton = true;
            player.jump();
        }
        else if (Keyboard::isKeyPressed(Keyboard::Space) == false && jumpButton == true) {
            jumpButton = false;
        }
        if (toggle == false) {
            Bill.moveRight(5);
        }
        else if (toggle == true) {
            Bill.moveLeft(-5);
        }
        if (Bill.getSprite().getPosition().x >= 2000) { //2000
            toggle = true;
        }
        if (Bill.getSprite().getPosition().x <= 800) { //800
            toggle = false;
        }
        if(toggle2 == false) {
            Larry.moveUp(-3);
        }
        else if (toggle2 == true) {
            Larry.moveDown(3);
        }
        if (Larry.getSprite().getPosition().y >= 650) {
            toggle2 = false;
        }
        if (Larry.getSprite().getPosition().y <= 0) {
            toggle2 = true;
        }
        /*if(toggle3 == false) {
            Abdul.moveRight(5);
        }
        else if (toggle3 == true) {
            Abdul.moveLeft(-5);
        }
        if (Abdul.getSprite().getPosition().x >= 6000) {
            toggle3 = true;
        }
        if (Abdul.getSprite().getPosition().x <= 5000) {
            toggle3 = false;
        }*/
        if(toggle3 == false) {
            Abdul.moveRight(5);
            Zanzibar.moveRight(4);
            Wilhelm.moveRight(4);
            Marco.moveRight(4);
            Brick.moveRight(3);
        }
        if(toggle3 == true) {
            Abdul.moveLeft(-5);
            Zanzibar.moveLeft(-4);
            Wilhelm.moveLeft(-4);
            Marco.moveLeft(-4);
            Brick.moveLeft(-3);
        }
        if ((Abdul.getSprite().getPosition().x >= 6000) || (Zanzibar.getSprite().getPosition().x >= 6000) || (Wilhelm.getSprite().getPosition().x >= 6000) || (Marco.getSprite().getPosition().x >= 6000) || (Brick.getSprite().getPosition().x >= 6000)) {
            toggle3 = true;
        }
        if ((Abdul.getSprite().getPosition().x <= 5000) || (Zanzibar.getSprite().getPosition().x <= 5000) || (Wilhelm.getSprite().getPosition().x <= 5000) || (Marco.getSprite().getPosition().x <= 5000) || (Brick.getSprite().getPosition().x <= 5000)) {
            toggle3 = false;
        }

        if (player.yVel < -1) {
            player.playerSprite.setTexture(playerJump);
            player.playerSprite.setTextureRect(IntRect(0, 0, 32, 32));
        }
        if (player.yVel > 2) {
            player.playerSprite.setTexture(playerFall);
            player.playerSprite.setTextureRect(IntRect(0, 0, 32, 32));
        }

        player.loop(FPS);
        Bill.loop();
        Larry.loop();
        Abdul.loop();
        Zanzibar.loop();
        Wilhelm.loop();
        Marco.loop();
        Brick.loop();

        rec.setPosition(player.playerSprite.getPosition().x - 505, 0);
        deaths.setString(lifeCount);
        deaths.setPosition(player.playerSprite.getPosition().x - 490, 30);
        winner.setPosition(player.playerSprite.getPosition().x - 250, 200);

        FloatRect nextPos;
        FloatRect enemy = Bill.getSprite().getGlobalBounds();
        FloatRect enemy2 = Larry.getSprite().getGlobalBounds();
        FloatRect enemy3 = Abdul.getSprite().getGlobalBounds();
        FloatRect enemy4 = Zanzibar.getSprite().getGlobalBounds();
        FloatRect enemy5 = Wilhelm.getSprite().getGlobalBounds();
        FloatRect enemy6 = Marco.getSprite().getGlobalBounds();
        FloatRect enemy7 = Brick.getSprite().getGlobalBounds();

        if (enemy.intersects(player.getPlayerSprite().getGlobalBounds()) || enemy2.intersects(player.getPlayerSprite().getGlobalBounds()) || enemy3.intersects(player.getPlayerSprite().getGlobalBounds()) || enemy4.intersects(player.getPlayerSprite().getGlobalBounds()) || enemy5.intersects(player.getPlayerSprite().getGlobalBounds()) || enemy6.intersects(player.getPlayerSprite().getGlobalBounds()) || enemy7.intersects(player.getPlayerSprite().getGlobalBounds())) {
            deathBuffer.loadFromFile(deathSound);
            death.setBuffer(deathBuffer);
            death.play();   
            lives = lives + 1;
            //cout << "LIVES: " << lives << "\n";
            player.playerSprite.setPosition(100.0, 600.0); //100, 600
        }
        for (int i = 0; i < thingsLength; ++i) {
            FloatRect playerBounds = player.playerSprite.getGlobalBounds();
            FloatRect wall = things[i].getSprite().getGlobalBounds();

            nextPos = playerBounds;
            nextPos.left = nextPos.left + player.xVel;
            nextPos.top = nextPos.top + player.yVel;

            if ((things[i].name == "Spike") && (wall.intersects(playerBounds))) {
                deathBuffer.loadFromFile(deathSound);
                death.setBuffer(deathBuffer);
                death.play();   
                lives = lives + 1;
                //cout << "LIVES: " << lives << "\n";
                player.playerSprite.setPosition(100.0, 600.0); //100, 600
                break;
            }
            if ((things[i].name == "Trampoline") && (wall.intersects(playerBounds))) {
                boingBuffer.loadFromFile(boingSound);
                boing.setBuffer(boingBuffer);
                boing.play();   
                player.yVel = -40;
                player.fallCount = 0;
                player.jumpCount = 0;
                break;
            }
            if ((things[i].name == "Gold") && (wall.intersects(playerBounds))) {
                //cout << "YOU WIN ";
                winScreen = 1;
                if (clk.getElapsedTime().asSeconds() > 1.0f) {
                    window.close();
                }
            }
            if (player.playerSprite.getPosition().y > 1200) {
                lives = lives + 1;
                //cout << "LIVES: " << lives << "\n";
                player.playerSprite.setPosition(100.0, 600.0);
            }
            if (wall.intersects(nextPos)) {
                //Player Bottom Collision
                if (playerBounds.top < wall.top &&
                    playerBounds.top + playerBounds.height < wall.top + wall.height &&
                    playerBounds.left < wall.left + wall.width &&
                    playerBounds.left + playerBounds.width > wall.left && things[i].name != "Spike") {
                        player.yVel = 0;
                        player.fallCount = 0;
                        player.jumpCount = 0;
                        player.playerSprite.setPosition(playerBounds.left, wall.top - playerBounds.height);
                }
                //Player Top Collision
                else if (playerBounds.top > wall.top &&
                    playerBounds.top + playerBounds.height > wall.top + wall.height &&
                    playerBounds.left < wall.left + wall.width &&
                    playerBounds.left + playerBounds.width > wall.left && things[i].name != "Spike") {
                        player.yVel = 0;
                        player.playerSprite.setPosition(playerBounds.left, wall.top + wall.height);
                }
                //Player Right Collision
                else if (playerBounds.left < wall.left &&
                    playerBounds.left + playerBounds.width < wall.left + wall.width &&
                    playerBounds.top < wall.top + wall.height &&
                    playerBounds.top + playerBounds.height - 1 > wall.top && things[i].name != "Spike") {
                        player.move(-player.xVel, 0);
                }
                //Player Left Collision
                else if (playerBounds.left > wall.left &&
                    playerBounds.left + playerBounds.width > wall.left + wall.width &&
                    playerBounds.top < wall.top + wall.height &&
                    playerBounds.top + playerBounds.height - 1 > wall.top && things[i].name != "Spike") {
                    player.move(-player.xVel, 0);
                }
            }
        }

        window.setActive();
        window.clear();
        draw(rec, player, things, thingsLength, Bill, Larry, Abdul, Zanzibar, Wilhelm, Marco, Brick, deaths, winner, winScreen);
        window.display();

        view.setCenter(player.playerSprite.getPosition().x, 400);
        window.setView(view);
        //Joystick::update();
    }

    return 0;
}
