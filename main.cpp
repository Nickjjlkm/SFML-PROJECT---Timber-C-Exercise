#include <complex>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <sstream>
#include <iostream>


#include "math_utils.h"

void updateBranches(int seed);

const int NUM_BRANCHES = 6;

enum class side {
    LEFT,
    RIGHT,
    NONE,
};

side branchPosition[NUM_BRANCHES];
sf::Sprite branches[NUM_BRANCHES];

int main() {
    const int TREE_HORIZONTAL_POSITION = 960;
    const int TREE_VERTICAL_POSITION = 0;

    sf::VideoMode videoMode(1920, 1080);
    sf::RenderWindow window(videoMode, "Timber - SFML Window", sf::Style::Default);

    window.setFramerateLimit(60);

    sf::Sprite backgroundSprite;
    sf::Texture backgroundTexture;
    sf::Sprite beeSprite;
    sf::Texture beeTexture;

    sf::Sprite playerSprite;
    sf::Texture playerTexture;

    sf::Sprite treeSprite;
    sf::Texture treeTexture;

    bool beeActive = false;
    bool paused = false;
    float beeSpeed;
    int beeCount = 0;
    float timeLeft = 60;


    beeTexture.loadFromFile("src/graphics/bee.png");
    beeSprite.setTexture(beeTexture);
    beeSprite.setPosition(0, 400);


    backgroundTexture.loadFromFile("src/graphics/background.png");
    playerTexture.loadFromFile("src/graphics/player.png");
    treeTexture.loadFromFile("src/graphics/tree.png");


    playerSprite.setTexture(playerTexture);
    treeSprite.setTexture(treeTexture);

    treeSprite.setPosition(TREE_HORIZONTAL_POSITION, TREE_VERTICAL_POSITION);



    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setPosition(0, 0);

    sf::Clock clock;
    sf::Font font;
    font.loadFromFile("src/fonts/KOMIKAP_.ttf");



    std::string timeLeftSting;
    sf::Text timeLeftText;
    timeLeftText.setFont(font);
    timeLeftText.setCharacterSize(20);
    timeLeftText.setFillColor(sf::Color::White);

    std::string pausedString;
    sf::Text pausedText;

    pausedText.setFont(font);
    pausedText.setString("Pause");
    pausedText.setCharacterSize(40);
    pausedText.setPosition(480,270);
    pausedText.setFillColor(sf::Color::White);

    sf::Rect pauseMessageRect = pausedText.getLocalBounds();
    pausedText.setOrigin(pauseMessageRect.left + pauseMessageRect.width/2, pauseMessageRect.top + pauseMessageRect.height/2);

    sf::Rect treeRect = treeSprite.getLocalBounds();
    sf:: Rect globalTreeRect = treeSprite.getGlobalBounds();
    treeSprite.setOrigin(treeRect.left +treeRect.width/2, treeRect.top);


    sf::Texture branchTexture;
    branchTexture.loadFromFile("src/graphics/branch.png");


    for (int i = 0; i < NUM_BRANCHES; i++) {
        branches[i].setTexture(branchTexture);
        branches[i].setPosition(-1000,-1000);
    }





    std::string messageString;
    sf::Text message;
    message.setFont(font);
    message.setCharacterSize(20);
    message.setPosition(10,10);
    message.setFillColor(sf::Color::White);

    srand(5);

    updateBranches(0);
    updateBranches(1);
    updateBranches(2);
    updateBranches(3);
    updateBranches(4);
    updateBranches(5);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
                if (event.key.code == sf::Keyboard::P) {
                    paused = !paused;
                }
                if (event.key.code == sf::Keyboard::E) {
                    updateBranches(rand());
                }

            }
            if (event.type == sf::Event::Closed) {
                window.close();
            }


        }
        sf::Time dt = clock.restart();
        if (!paused) {
            if (!beeActive) {
                beeActive = true;
                beeCount++;
                srand((int) time(0));
                beeSpeed = rand() % 200 + 200;

                float height = (rand() % 500) + 500;
                beeSprite.setPosition(2000, height);
                message.setString(messageString);
            }

            timeLeft -= dt.asSeconds();
            timeLeftSting = "Time left: " + std::to_string(timeLeft);
            timeLeftText.setString(timeLeftSting);

            beeSprite.move(-beeSpeed * dt.asSeconds(), 0);

            if (beeSprite.getPosition().x < -100) {
                beeActive = false;
            }
            for (int i = 0; i < NUM_BRANCHES; i++) {

                int height = i * 150;
                if (branchPosition[i] == side::LEFT) {
                    branches[i].setPosition(globalTreeRect.left + globalTreeRect.width/2, height);
                    branches[i].setScale(1,1);


                }else if (branchPosition[i] == side::RIGHT) {
                    branches[i].setPosition(globalTreeRect.left - globalTreeRect.width/2, height);
                    branches[i].setScale(-1,1);


                }else {
                    branches[i].setPosition(-1000,-1000);
                }
            }
        }


        messageString = "beecount =" + std::to_string(beeCount);






        window.draw(backgroundSprite);
        window.draw(treeSprite);

        for (int i = 0; i < NUM_BRANCHES; i++) {
            window.draw(branches[i]);
        }

        window.draw(beeSprite);

        window.draw(message);

        window.draw(playerSprite);

        window.draw(timeLeftText);

        if (paused) {
            window.draw(pausedText);

        }

        window.display();


    }

    return 0;
}





void updateBranches(int seed) {
    for (int j = NUM_BRANCHES - 1; j>0; j--) {
        branchPosition[j] = branchPosition[j - 1];
    }

    srand((int) time(0)+ seed);
    int r = (rand()%5);

    switch (r) {
        case 0:
            branchPosition[0] = side::LEFT;
            break;
        case 1:
            branchPosition[0] = side::RIGHT;
            break;

        default:
            branchPosition[0] = side::NONE;
            break;

    }
}
