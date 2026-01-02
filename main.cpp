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
    NONE,
    LEFT,
    RIGHT,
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

    side playerSide = side::RIGHT;

    bool beeActive = false;
    bool paused = false;
    bool playerActive = true;
    float beeSpeed;
    float timeLeft = 60;
    int score = 0;


    sf::Texture graveTexture;
    sf::Sprite graveSprite;
    graveTexture.loadFromFile("src/graphics/rip.png");
    graveSprite.setTexture(graveTexture);
    graveSprite.setPosition(600,860);


    sf::Sprite axeSprite;
    sf::Texture axeTexture;
    axeTexture.loadFromFile("src/graphics/axe.png");
    axeSprite.setTexture(axeTexture);
    axeSprite.setPosition(playerSprite.getPosition().x, playerSprite.getPosition().y);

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
    sf::Text deadMessage;



    deadMessage.setFont(font);
    deadMessage.setCharacterSize(20);
    deadMessage.setFillColor(sf::Color::Red);
    deadMessage.setString("YOU DIED");
    deadMessage.setPosition(1920/2, 1080/2);
    deadMessage.setFont(font);


    pausedText.setFont(font);
    pausedText.setString("Pause");
    pausedText.setCharacterSize(40);
    pausedText.setPosition(480,270);
    pausedText.setFillColor(sf::Color::White);

    sf::Rect pauseMessageRect = pausedText.getLocalBounds();
    pausedText.setOrigin(pauseMessageRect.left + pauseMessageRect.width/2, pauseMessageRect.top + pauseMessageRect.height/2);

    sf::Rect playerRect = playerSprite.getLocalBounds();
    playerSprite.setOrigin(playerRect.width/2, 0);

    sf::Rect treeRect = treeSprite.getLocalBounds();
    sf:: Rect globalTreeRect = treeSprite.getGlobalBounds();
    treeSprite.setOrigin(treeRect.left +treeRect.width/2, treeRect.top);


    sf::Rect axeRect = axeSprite.getLocalBounds();
    axeSprite.setOrigin(axeRect.left, (axeRect.top + axeRect.height/2)- 100);


    sf::Texture branchTexture;
    branchTexture.loadFromFile("src/graphics/branch.png");


    for (int i = 0; i < NUM_BRANCHES; i++) {
        branches[i].setTexture(branchTexture);
        branches[i].setPosition(-1000,-1000);
    }





    std::string ScoremessageString;
    sf::Text scoreMessage;
    scoreMessage.setFont(font);
    scoreMessage.setCharacterSize(20);
    scoreMessage.setPosition(10,10);
    scoreMessage.setFillColor(sf::Color::White);

    srand(5);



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
                if (playerActive) {
                    if (event.key.code == sf::Keyboard::Left) {
                        playerSide = side::LEFT;
                        score++;
                        updateBranches(score);
                        timeLeft += (2/score) + 0.15;
                        playerSprite.setScale(-1,1);
                        axeSprite.setScale(1,1);

                    }
                    if (event.key.code == sf::Keyboard::Right) {
                        playerSide = side::RIGHT;
                        score++;
                        updateBranches(score);
                        timeLeft += (2/score) + 0.15;
                        playerSprite.setScale(1,1);
                        axeSprite.setScale(-1,1);
                    }
                }
                scoreMessage.setString("Score:" + std::to_string(score));


            }
            if (event.type == sf::Event::Closed) {
                window.close();
            }


        }
        sf::Time dt = clock.restart();
        if (!paused) {
            if (!beeActive) {
                beeActive = true;
                srand((int) time(0));
                beeSpeed = rand() % 200 + 200;

                float height = (rand() % 500) + 500;
                beeSprite.setPosition(2000, height);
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
                    branches[i].setPosition(globalTreeRect.left - globalTreeRect.width/2, height);
                    branches[i].setScale(-1,1);


                }else if (branchPosition[i] == side::RIGHT) {
                    branches[i].setPosition(globalTreeRect.left + globalTreeRect.width/2, height);
                    branches[i].setScale(1,1);


                }else {
                    branches[i].setPosition(-1000,-1000);
                }
            }
            if (playerSide == side::LEFT) {
                playerSprite.setPosition(globalTreeRect.left -globalTreeRect.width/2 -125, globalTreeRect.top + globalTreeRect.height -200);
                axeSprite.setPosition(playerSprite.getPosition().x, playerSprite.getPosition().y);

            }
            else if (playerSide == side::RIGHT) {
                playerSprite.setPosition(globalTreeRect.left + globalTreeRect.width/2 +125, globalTreeRect.top + globalTreeRect.height -200);
                axeSprite.setPosition(playerSprite.getPosition().x, playerSprite.getPosition().y);

            }
            if (playerActive) {
                if (branchPosition[5] == playerSide) {
                    playerActive = false;
                    graveSprite.setPosition(playerSprite.getPosition());
                }
            }
        }








        window.draw(backgroundSprite);
        window.draw(treeSprite);

        for (int i = 0; i < NUM_BRANCHES; i++) {
            window.draw(branches[i]);
        }




        window.draw(beeSprite);

        window.draw(scoreMessage);

        if (playerActive) {
            window.draw(playerSprite);
            window.draw(axeSprite);

        }



        window.draw(timeLeftText);

        if (paused) {
            window.draw(pausedText);

        }
        if (!playerActive) {
            window.draw(deadMessage);
            window.draw(graveSprite);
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
