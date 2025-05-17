#include "StartMenu.h"
#include <iostream>

void StartMenu::resizeBackground()
{
    sf::Vector2u windowSize(1100, 790);
    float scaleX = static_cast<float>(windowSize.x) / backgroundTexture.getSize().x;
    float scaleY = static_cast<float>(windowSize.y) / backgroundTexture.getSize().y;
    backgroundSprite.setScale(scaleX, scaleY);
}

StartMenu::StartMenu()
{
    if (!backgroundTexture.loadFromFile("assets/background/startMenu.png"))
    {
        std::cerr << "Failed to load menu background!" << std::endl;
    }
    backgroundSprite.setTexture(backgroundTexture);
    resizeBackground();
    if (!font.loadFromFile("assets/fonts/font.ttf"))
    {
        std::cerr << "Failed to load font for menu!" << std::endl;
    }

    if (!startMusic.openFromFile("assets/music/startMusic.ogg"))
    {
        std::cerr << "Failed to load music!" << std::endl;
    }

    startMusic.setLoop(true);
    startMusic.play();

    startText.setFont(font);
    startText.setString("Start Game");
    startText.setCharacterSize(50);
    startText.setFillColor(sf::Color::Black);
    startText.setPosition(410, 300);
    exitText.setFont(font);
    exitText.setString("Exit");
    exitText.setCharacterSize(50);
    exitText.setFillColor(sf::Color::Black);
    exitText.setPosition(510, 400);
    startButton.setSize(sf::Vector2f(300, 80));
    startButton.setPosition(400, 300);
    startButton.setFillColor(sf::Color::Transparent);
    startButton.setOutlineThickness(2);
    startButton.setOutlineColor(sf::Color::White);

    exitButton.setSize(sf::Vector2f(120, 80));
    exitButton.setPosition(500, 400);
    exitButton.setFillColor(sf::Color::Transparent);
    exitButton.setOutlineThickness(2);
    exitButton.setOutlineColor(sf::Color::White);
}

void StartMenu::draw(sf::RenderWindow &window)
{
    window.draw(backgroundSprite);
    window.draw(startButton);
    window.draw(exitButton);
    window.draw(startText);
    window.draw(exitText);
}

void StartMenu::playMusic()
{
    startMusic.play();
}

void StartMenu::stopMusic()
{
    startMusic.stop();
}

bool StartMenu::isStartClicked(sf::Vector2f mousePos)
{
    return startButton.getGlobalBounds().contains(mousePos);
}

bool StartMenu::isExitClicked(sf::Vector2f mousePos)
{
    return exitButton.getGlobalBounds().contains(mousePos);
}
