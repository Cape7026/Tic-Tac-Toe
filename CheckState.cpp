#include "headers/CheckState.hpp"
#include <optional>

namespace eventStateList
{
    state checkEvent(sf::RenderWindow &window)
    {
        while (std::optional<sf::Event> event = window.pollEvent())
        {
            if (!event.has_value())
                break;
            if (event->is<sf::Event::Closed>())
                return state::closed;
            if (event->is<sf::Event::MouseButtonPressed>())
            {
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
                    return state::leftClick;
            }
        }
        return state::none;
    }

};