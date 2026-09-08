
#include "headers/CheckState.hpp"
#include "headers/Window.hpp"
#include "headers/Game.hpp"
#include "headers/Handle.hpp"

void runGame()
{
    ensureSingleInstance(); // windows os internal window object handeling for single window
    sf::RenderWindow window = createWindow();

    gameScenes currentScene = gameScenes::mainMenue;

    while (window.isOpen())
    {

        window.clear(sf::Color::White);

        eventStateList::state currentState = eventStateList::checkEvent(window);
        if (currentState == eventStateList::state::closed)
        {
            window.close();
        }
        sf::Vector2f mouse = sf::Vector2f(sf::Mouse::getPosition(window));

        enterGame(window, mouse, currentState);

        window.display();
    }
}
