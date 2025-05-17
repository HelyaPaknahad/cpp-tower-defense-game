#include "BombMenu.h"
#include <iostream>

BombMenu::BombMenu()
{
    if (!font.loadFromFile("assets/fonts/font.ttf"))
    {
        std::cerr << "Failed to load font!" << std::endl;
    }

    if (!normal.loadFromFile("assets/bombs/normal.jpg"))
    {
        std::cerr << "Failed to load normal texture!" << std::endl;
    }

    if (!ice.loadFromFile("assets/bombs/ice.jpg"))
    {
        std::cerr << "Failed to load ice texture!" << std::endl;
    }

    if (!bomb.loadFromFile("assets/bombs/bomb.jpg"))
    {
        std::cerr << "Failed to load bomb texture!" << std::endl;
    }

    bombBW.loadFromFile("assets/bombs/bomb_bw.jpg");
    iceBW.loadFromFile("assets/bombs/ice_bw.jpg");
    normalBW.loadFromFile("assets/bombs/normal_bw.jpg");

    bombSprite.setTexture(bomb);
    bombSprite.setPosition(890, 150);
    bombSprite.setScale(0.13f, 0.13f);

    bombInfoText.setFont(font);
    bombInfoText.setString("80");
    bombInfoText.setCharacterSize(30);
    bombInfoText.setFillColor(sf::Color::Black);
    bombInfoText.setPosition(990, 180);

    iceSprite.setTexture(ice);
    iceSprite.setPosition(890, 350);
    iceSprite.setScale(0.13f, 0.13f);

    iceInfoText.setFont(font);
    iceInfoText.setString("30");
    iceInfoText.setCharacterSize(30);
    iceInfoText.setFillColor(sf::Color::Black);
    iceInfoText.setPosition(990, 380);

    normalSprite.setTexture(normal);
    normalSprite.setPosition(890, 550);
    normalSprite.setScale(0.13f, 0.13f);

    normalInfoText.setFont(font);
    normalInfoText.setString("15");
    normalInfoText.setCharacterSize(30);
    normalInfoText.setFillColor(sf::Color::Black);
    normalInfoText.setPosition(990, 580);

    bombBorder.setSize(sf::Vector2f(85, 85));
    bombBorder.setOutlineThickness(5);
    bombBorder.setOutlineColor(sf::Color::Red);
    bombBorder.setFillColor(sf::Color::Transparent);

    iceBorder.setSize(sf::Vector2f(85, 85));
    iceBorder.setOutlineThickness(5);
    iceBorder.setOutlineColor(sf::Color::Blue);
    iceBorder.setFillColor(sf::Color::Transparent);

    normalBorder.setSize(sf::Vector2f(85, 85));
    normalBorder.setOutlineThickness(5);
    normalBorder.setOutlineColor(sf::Color(255, 165, 0));
    normalBorder.setFillColor(sf::Color::Transparent);
}

int BombMenu::getBombCost(BombType type) const
{
    switch (type)
    {
    case BombType::BOMB:
        return 80;
    case BombType::ICE:
        return 30;
    case BombType::NORMAL:
        return 15;
    default:
        return 0;
    }
}

void BombMenu::handleMouseEvents(sf::RenderWindow& window, int currentScore)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        if (bombSprite.getGlobalBounds().contains(mousePos.x, mousePos.y) &&
            currentScore >= getBombCost(BombType::BOMB))
        {
            selectedBomb = BombType::BOMB;
        }
        else if (iceSprite.getGlobalBounds().contains(mousePos.x, mousePos.y) &&
                 currentScore >= getBombCost(BombType::ICE))
        {
            selectedBomb = BombType::ICE;
        }
        else if (normalSprite.getGlobalBounds().contains(mousePos.x, mousePos.y) &&
                 currentScore >= getBombCost(BombType::NORMAL))
        {
            selectedBomb = BombType::NORMAL;
        }
    }
}

void BombMenu::draw(sf::RenderWindow& window, int currentScore)
{
    bombSprite.setTexture(currentScore >= getBombCost(BombType::BOMB) ? bomb : bombBW);
    iceSprite.setTexture(currentScore >= getBombCost(BombType::ICE) ? ice : iceBW);
    normalSprite.setTexture(currentScore >= getBombCost(BombType::NORMAL) ? normal : normalBW);
    switch (selectedBomb)
    {
    case BombType::BOMB:
        if (currentScore >= getBombCost(BombType::BOMB))
        {
            bombBorder.setPosition(bombSprite.getPosition());
            window.draw(bombBorder);
        }
        break;
    case BombType::ICE:
        if (currentScore >= getBombCost(BombType::ICE))
        {
            iceBorder.setPosition(iceSprite.getPosition());
            window.draw(iceBorder);
        }
        break;
    case BombType::NORMAL:
        if (currentScore >= getBombCost(BombType::NORMAL))
        {
            normalBorder.setPosition(normalSprite.getPosition());
            window.draw(normalBorder);
        }
        break;
    default:
        break;
    }

    window.draw(bombSprite);
    window.draw(normalSprite);
    window.draw(iceSprite);
    window.draw(bombInfoText);
    window.draw(normalInfoText);
    window.draw(iceInfoText);
}

BombMenu::BombType BombMenu::getSelectedBomb() const
{
    return selectedBomb;
}

void BombMenu::resetSelection()
{
    selectedBomb = BombType::NONE;
}
