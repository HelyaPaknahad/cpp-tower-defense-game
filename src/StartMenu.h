#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class StartMenu
{
private:
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Font font;
    sf::Text startText;
    sf::Text exitText;
    sf::RectangleShape startButton;
    sf::RectangleShape exitButton;
    sf::Music startMusic;

    void resizeBackground();

public:
    StartMenu();
    void draw(sf::RenderWindow &window);
    void playMusic();
    void stopMusic();
    bool isStartClicked(sf::Vector2f mousePos);
    bool isExitClicked(sf::Vector2f mousePos);
};
