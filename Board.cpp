#include "headers/Board.hpp"

int board[3][3] =
    {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0},
};

winInfo checkWin(int board[N][N])
{
    // Rows
    for (int i = 0; i < N; i++)
    {
        if (board[i][0] && board[i][0] == board[i][1] && board[i][1] == board[i][2])
        {
            return {board[i][0], winType::Row, i};
        }
    }

    // Columns
    for (int j = 0; j < N; j++)
    {
        if (board[0][j] && board[0][j] == board[1][j] && board[1][j] == board[2][j])
        {
            return {board[0][j], winType::Column, j};
        }
    }

    // Main diagonal
    if (board[0][0] && board[0][0] == board[1][1] && board[1][1] == board[2][2])
    {
        return {board[0][0], winType::DiagonalMain, 0};
        // diagnoal retrun 0 index as dummy place holder
    }

    // Anti diagonal
    if (board[0][2] && board[0][2] == board[1][1] && board[1][1] == board[2][0])
    {
        return {board[0][2], winType::DiagonalAnti, 0};
        // diagnoal retrun 0 index as dummy place holder
    }

    return {0, winType::None, 0};
}

bool isBoardFull(int board[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == 0)
                return false;
        }
    }
    return true;
}
