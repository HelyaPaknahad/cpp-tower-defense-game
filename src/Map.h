#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Map {
private:
    std::vector<std::string> grid;
    sf::Texture tileTextures[256];
    sf::Sprite tileSprite;

public:
    bool loadFromFile(const std::string &filePath);
    void draw(sf::RenderWindow &window, float tileSize, float offsetX, float offsetY);
    const std::vector<std::string> &getGrid() const;
};
