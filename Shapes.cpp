#include "headers/Shapes.hpp"

O::O(float posX, float posY) // create shape
{
    o.setFillColor(sf::Color::Transparent);
    o.setOutlineColor(sf::Color::Blue);
    o.setRadius(45.f);
    o.setOutlineThickness(15.f);
    o.setOrigin(o.getGeometricCenter());
    o.setPosition({posX, posY});
}
void O::draw(sf::RenderWindow &window)
{
    window.draw(o);
}

X::X(float posX, float posY) // create shape
{

    x1.setSize({125.f, 20.f});
    x2.setSize({125.f, 20.f});

    x1.setFillColor(sf::Color::Red);
    x2.setFillColor(sf::Color::Red);

    x1.setOrigin(x1.getGeometricCenter());
    x2.setOrigin(x2.getGeometricCenter());

    x1.setRotation(sf::degrees(45));
    x2.setRotation(sf::degrees(-45));

    x1.setPosition({posX, posY});
    x2.setPosition({posX, posY});
}
void X::draw(sf::RenderWindow &window)
{
    window.draw(x1);
    window.draw(x2);
}

Cross::Cross(int windowX, int windowY)
{
    cross.setFillColor(sf::Color::Green);
    cross.setPosition({static_cast<float>(windowX / 2), static_cast<float>(windowY / 2)});
    cross.setSize({2.f, 2.f});
    cross.setRotation(sf::degrees(0.f));
}

void Cross::setWinLine(winInfo win, int windowX, int windowY)
{
    int sectionX = windowX / 3;
    int sectionY = windowY / 3;

    cross.setRotation(sf::degrees(0.f));

    switch (win.type)
    {
    case winType::Row:
    {
        float y = win.index * sectionY + sectionY / 2.f;
        cross.setSize({static_cast<float>(windowX * 0.9f), 10.f});
        cross.setPosition({static_cast<float>(windowX / 2), y});
        cross.setOrigin(cross.getGeometricCenter());
        break;
    }

    case winType::Column:
    {
        float x = win.index * sectionX + sectionX / 2.f;
        cross.setSize({10.f, static_cast<float>(windowY * 0.9f)});
        cross.setPosition({x, static_cast<float>(windowY / 2.f)});
        cross.setOrigin(cross.getGeometricCenter());
        break;
    }

    case winType::DiagonalMain:
        cross.setSize({10.f, static_cast<float>(windowX + (windowX * 0.3f))});
        cross.setPosition(sf::Vector2f(windowX / 2, windowY /2));
        cross.setRotation(sf::degrees(-45.f));
        cross.setOrigin(cross.getGeometricCenter());
        break;

    case winType::DiagonalAnti:
        cross.setSize({10.f, static_cast<float>(windowX + (windowX * 0.3f))});
        cross.setPosition(sf::Vector2f(windowX / 2, windowY /2));
        cross.setRotation(sf::degrees(45.f));
        cross.setOrigin(cross.getGeometricCenter());
        break;

    default:
        cross.setSize({0.f, 0.f});
        break;
    }
}

void Cross::draw(sf::RenderWindow &window)
{
    window.draw(cross);
}


void drawWinLine(winInfo win, int windowX, int windowY, sf::RenderWindow& window)
{
    Cross winLine(windowX, windowY);
    if (win.type == winType::None)
        return;

    winLine.setWinLine(win, windowX, windowY);
    winLine.draw(window);
}

sf::VertexArray grid(sf::PrimitiveType::Lines, 8);
sf::Color gridColor = sf::Color::Black;

void drawGrid(sf::RenderWindow &window, int windowX, int windowY)
{
    int sectionX = windowX / 3;
    int sectionY = windowY / 3;

    grid[0].position = sf::Vector2f(sectionX, 0.f);
    grid[1].position = sf::Vector2f(sectionX, sectionY * 3);

    grid[2].position = sf::Vector2f(sectionX * 2, 0.f);
    grid[3].position = sf::Vector2f(sectionX * 2, sectionY * 3);

    grid[4].position = sf::Vector2f(0.f, sectionY);
    grid[5].position = sf::Vector2f(sectionX * 3, sectionY);

    grid[6].position = sf::Vector2f(0.f, sectionY * 2);
    grid[7].position = sf::Vector2f(sectionX * 3, sectionY * 2);

    grid[0].color = gridColor;
    grid[1].color = gridColor;

    grid[2].color = gridColor;
    grid[3].color = gridColor;

    grid[4].color = gridColor;
    grid[5].color = gridColor;

    grid[6].color = gridColor;
    grid[7].color = gridColor;

    window.draw(grid);
}