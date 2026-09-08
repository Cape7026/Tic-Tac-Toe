#pragma once

extern int board[3][3];

constexpr int N = 3;

enum class winType
{
    None,
    Row,
    Column,
    DiagonalMain,
    DiagonalAnti
};

struct winInfo
{
    int player;
    winType type;
    int index;
};

enum players
{
    none = 0,
    xPlayer = 1,
    oPlayer = 2,
};

winInfo checkWin(int board[N][N]);
bool isBoardFull(int board[N][N]);