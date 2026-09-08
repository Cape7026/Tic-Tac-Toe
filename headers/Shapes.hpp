#pragma once
#include <SFML/Graphics.hpp>
#include "Board.hpp"

struct O
{
    sf::CircleShape o;
    O(float posX, float posY);
    void draw(sf::RenderWindow &window);
};

struct X
{
    sf::RectangleShape x1;
    sf::RectangleShape x2;
    X(float posX, float posY);
    void draw(sf::RenderWindow &window);
};

struct Cross
{
public:
    Cross(int windowX, int windowY);
    void setWinLine(winInfo win, int windowX, int windowY);
    void draw(sf::RenderWindow &window);

private:
    sf::RectangleShape cross;
};

void drawWinLine(winInfo win, int windowX, int windowY, sf::RenderWindow& window);

void drawGrid(sf::RenderWindow &window, int windowX, int windowY);