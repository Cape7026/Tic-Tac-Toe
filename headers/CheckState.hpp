#pragma once
#include <SFML/Graphics.hpp>

namespace eventStateList
{
    enum class state
    {
        none,
        closed,

        leftClick,
    };
    state checkEvent(sf::RenderWindow &window);
};