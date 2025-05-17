#include "StartMenu.h"
#include "Game.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <math.h>
#include <queue>

using namespace std;
using namespace sf;

int main()
{
    RenderWindow window(VideoMode(1100, 790), "Tile Map", Style::Titlebar | Style::Close);
    StartMenu startMenu;
    Game game;
    bool gameStarted = false;
    bool gameMusicStarted = false;

    if (!game.loadBackground("assets/background/background.png") ||
        !game.loadMap("assets/maps/map.txt"))
    {
        return 1;
    }

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed ||
                (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
            {
                window.close();
            }
            if (event.type == Event::MouseButtonReleased)
            {
                if (event.mouseButton.button == Mouse::Left)
                {
                    Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));

                    if (!gameStarted)
                    {
                        if (startMenu.isStartClicked(mousePos))
                        {
                            gameStarted = true;
                            startMenu.stopMusic();
                            game.playGameMusic();
                            gameMusicStarted = true;
                        }
                        else if (startMenu.isExitClicked(mousePos))
                        {
                            window.close();
                        }
                    }
                }
            }
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
            {
                if (gameStarted)
                {
                    gameStarted = false;
                    game.stopGameMusic();
                    startMenu.playMusic();
                    gameMusicStarted = false;
                }
            }
        }
        window.clear();
        if (gameStarted)
        {
            game.update(window);
            game.render(window);
        }
        else
        {
            startMenu.draw(window);
        }

        window.display();
    }
    return 0;
}
