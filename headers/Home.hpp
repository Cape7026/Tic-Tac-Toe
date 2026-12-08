#pragma once
#include <SFML/Graphics.hpp>
#include <string>

enum class GameState
{
    HOME,
    PLAY,
    SETTINGS
};

struct button
{
    sf::RectangleShape shape;
    sf::Text buttontext;

    button(std::string text, sf::Font &font, sf::Vector2f position, sf::Vector2f size, sf::Color color)
    : buttontext(font)
    {

        shape.setSize(size);
        shape.setPosition(position);
        shape.setFillColor(color);

        buttontext.setFont(font);
        buttontext.setString(text);
        buttontext.setCharacterSize(24);
        buttontext.setFillColor(sf::Color::Red);

        sf::FloatRect textBounds = buttontext.getLocalBounds();
        buttontext.setOrigin({textBounds.position.x + textBounds.size.x / 2.0f, textBounds.position.y + textBounds.size.y / 2.0f});
        buttontext.setPosition({position.x + size.x / 2.0f, position.y + size.y / 2.0f});
    }
    bool isCLicked(sf::Vector2f mouseposition)
    {
        return shape.getGlobalBounds().contains(mouseposition);
    }
    void draw(sf::RenderWindow &window)
    {
        window.draw(shape);
        window.draw(buttontext);
    }
};


