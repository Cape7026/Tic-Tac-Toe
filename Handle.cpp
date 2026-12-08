
#include "headers/CheckState.hpp"
#include "headers/Window.hpp"
#include "headers/Game.hpp"
#include "headers/Handle.hpp"
#include "headers/Home.hpp"

void runGame()
{
    ensureSingleInstance(); // windows os internal window object handeling for single window
    sf::RenderWindow window = createWindow();

    gameScenes currentScene = gameScenes::mainMenue;

    sf::Font font("assets/fonts/arial.ttf");

    // creating HOME, PLAY, SETTINGS & BACK buttons
    button playButton("PLAY", font, {200, 200}, {200, 55}, sf::Color(253, 188, 180));
    button settingsButton("SETTINGS", font, {200, 280}, {200, 55}, sf::Color(153, 102, 204));
    button exitButton("EXIT", font, {200, 360}, {200, 55}, sf::Color(125, 249, 255));
    button backButton("BACK", font, {200, 450}, {200, 55}, sf::Color(41, 171, 135));

    sf::Vector2f mousePos(0.f, 0.f);
    eventStateList::state clickState = eventStateList::state::none;

    while (window.isOpen())
    {

        while (const std::optional event = window.pollEvent())
        {
            //clickState = eventStateList::state::none;
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            const auto *mouse = event->getIf<sf::Event::MouseButtonPressed>();
            if (!mouse)
            {
                continue;
            }
            if (mouse->button != sf::Mouse::Button::Left)
            {
                clickState = eventStateList::state::none;
                continue;
            }

            mousePos = sf::Vector2f(static_cast<float>(mouse->position.x), static_cast<float>(mouse->position.y));
            clickState = eventStateList::state::leftClick;

            if (currentScene == gameScenes::mainMenue)
            {
                if (playButton.isCLicked(mousePos))
                {
                    currentScene = gameScenes::gamePlaying;
                    clickState = eventStateList::state::none;
                }
                else if (settingsButton.isCLicked(mousePos))
                {
                    currentScene = gameScenes::settings;
                }
                else if (exitButton.isCLicked(mousePos))
                {
                    window.close();
                }
                else if (currentScene == gameScenes::settings)
                {
                    if (backButton.isCLicked(mousePos))
                    {
                        currentScene = gameScenes::mainMenue;
                    }
                }
            }
        }
        window.clear(sf::Color::White);
        if (currentScene == gameScenes::mainMenue)
        {
            playButton.draw(window);
            settingsButton.draw(window);
            exitButton.draw(window);
        }
        else if (currentScene == gameScenes::settings)
        {
            backButton.draw(window);
        }
        else if (currentScene == gameScenes::gamePlaying)
        {
            enterGame(window, mousePos, clickState);
        }

        window.display();
    }
}
