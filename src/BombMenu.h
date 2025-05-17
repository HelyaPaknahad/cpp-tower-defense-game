#pragma once
#include <SFML/Graphics.hpp>

class BombMenu
{
public:
    enum class BombType
    {
        NONE,
        BOMB,
        ICE,
        NORMAL
    };

private:
    sf::Font font;
    sf::Texture bomb, ice, normal;
    sf::Texture bombBW, iceBW, normalBW;
    sf::Text bombInfoText, normalInfoText, iceInfoText;
    sf::Sprite bombSprite, iceSprite, normalSprite;
    BombType selectedBomb = BombType::NONE;
    sf::RectangleShape bombBorder, iceBorder, normalBorder;

public:
    BombMenu();
    int getBombCost(BombType type) const;
    void handleMouseEvents(sf::RenderWindow& window, int currentScore);
    void draw(sf::RenderWindow& window, int currentScore);
    BombType getSelectedBomb() const;
    void resetSelection();
};
