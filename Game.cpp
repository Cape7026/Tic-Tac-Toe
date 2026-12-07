
#include "headers/CheckState.hpp"
#include "headers/Shapes.hpp"
#include "headers/Game.hpp"
#include "headers/Board.hpp"
#include "headers/Home.hpp"

std::vector<O> o;
std::vector<X> x;

int currentPlayer = static_cast<int>(players::xPlayer);

bool gameOver = false;

void enterGame(sf::RenderWindow &window, sf::Vector2f mouse, eventStateList::state currentState)
{

    int windowX = window.getSize().x;
    int windowY = window.getSize().y;
    int sectionX = windowX / 3;
    int sectionY = windowY / 3;

    if (!gameOver && currentState == eventStateList::state::leftClick)
    {
        int cellX = static_cast<unsigned int>(mouse.x) / sectionX;
        int cellY = static_cast<unsigned int>(mouse.y) / sectionY;

        float posX = cellX * sectionX + sectionX / 2.f;
        float posY = cellY * sectionY + sectionY / 2.f;

        if (cellX >= 0 && cellX < 3 && cellY >= 0 && cellY < 3)

        {
            if (board[cellY][cellX] == 0)
            {
                board[cellY][cellX] = static_cast<int>(currentPlayer);

                if (currentPlayer == players::oPlayer)
                    o.emplace_back(posX, posY);
                else
                    x.emplace_back(posX, posY);

                currentPlayer =
                    (currentPlayer == players::oPlayer)
                        ? players::xPlayer
                        : players::oPlayer;
            }
        }
    }

    winInfo winPlayer = checkWin(board);

    if (winPlayer.type != winType::None)
    {
        gameOver = true;
    }

    if (isBoardFull(board) && winPlayer.type == winType::None)
    {
        gameOver = true; // tie
    }

    drawGrid(window, windowX, windowY);

    for (auto &a : o)
        a.draw(window);

    for (auto &b : x)
        b.draw(window);

    drawWinLine(winPlayer, windowX, windowY, window);
}