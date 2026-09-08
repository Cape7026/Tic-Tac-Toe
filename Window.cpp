
#include <windows.h>
#include "headers/Window.hpp"

static HANDLE gMutex = nullptr;

void ensureSingleInstance()
{
    const wchar_t* mutexName = L"Tictactoe_SingleInstanceMutex";
    gMutex = CreateMutexW(nullptr, TRUE, mutexName);

    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND hwnd = FindWindowA(nullptr, "Tic tac toe");
        if (hwnd) {
            ShowWindow(hwnd, SW_RESTORE);
            SetForegroundWindow(hwnd);
        }
        exit(0);
    }
}

sf::RenderWindow createWindow()
{
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;

    sf::RenderWindow window(sf::VideoMode({500, 500}), "Tic tac toe", sf::Style::Close, sf::State::Windowed, settings);

    window.setFramerateLimit(100);

    return window;
}
