#include "Map.h"
#include <fstream>
#include <iostream>

using namespace std;
using namespace sf;

bool Map::loadFromFile(const std::string &filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open map file!" << std::endl;
        return false;
    }

    std::string line;
    while (getline(file, line)) {
        grid.push_back(line);
    }
    file.close();

    if (!tileTextures['-'].loadFromFile("assets/tiles/empty.png"))
        std::cerr << "Failed to load empty.png" << std::endl;
    tileTextures['-'].setSmooth(false);

    if (!tileTextures['0'].loadFromFile("assets/tiles/path.png"))
        std::cerr << "Failed to load path.png" << std::endl;
    tileTextures['0'].setSmooth(false);
    tileTextures['S'] = tileTextures['0'];
    tileTextures['F'] = tileTextures['0'];

    return true;
}

void Map::draw(sf::RenderWindow &window, float tileSize, float offsetX, float offsetY) {
    for (int y = 0; y < grid.size(); ++y) {
        for (int x = 0; x < grid[y].size(); ++x) {
            char tileChar = grid[y][x];
            if (tileTextures[static_cast<unsigned char>(tileChar)].getSize().x > 0) {
                tileSprite.setTexture(tileTextures[static_cast<unsigned char>(tileChar)]);

                sf::Vector2u textureSize = tileTextures[static_cast<unsigned char>(tileChar)].getSize();
                tileSprite.setScale(
                    tileSize / textureSize.x,
                    tileSize / textureSize.y);
                float posX = offsetX + x * tileSize;
                float posY = offsetY + y * tileSize;
                tileSprite.setPosition(posX, posY);

                window.draw(tileSprite);
            }
        }
    }
}

const std::vector<std::string> &Map::getGrid() const {
    return grid;
}
