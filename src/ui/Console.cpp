#include "Console.h"
#include <iostream>
#include <conio.h>

int Console::width = 120;
int Console::height = 30;

void Console::Initialize() {
    HWND console = GetConsoleWindow();
    RECT r;
    GetWindowRect(console, &r);
    
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Set buffer size and window size sequentially to prevent errors
    COORD bufferSize;
    bufferSize.X = width;
    bufferSize.Y = height;
    
    SMALL_RECT windowSize;
    windowSize.Left = 0;
    windowSize.Top = 0;
    windowSize.Right = width - 1;
    windowSize.Bottom = height - 1;

    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
    SetConsoleScreenBufferSize(hConsole, bufferSize);
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

    // Center window
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int consoleWidth = r.right - r.left;
    int consoleHeight = r.bottom - r.top;

    MoveWindow(console, (screenWidth - consoleWidth) / 2,
               (screenHeight - consoleHeight) / 2, consoleWidth, consoleHeight, TRUE);

    SetConsoleTitleA("Habi Saga - Habit Formation System");
    
    // Disable resizing
    LONG lStyle = GetWindowLong(console, GWL_STYLE);
    lStyle &= ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    SetWindowLong(console, GWL_STYLE, lStyle);

    // Hide blinking cursor by default to keep ASCII clean
    ShowCursor(false);
}

void Console::SetCursor(int x, int y) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int currentWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int currentHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    int offsetX = (currentWidth - width) / 2;
    int offsetY = (currentHeight - height) / 2;

    if (offsetX < 0) offsetX = 0;
    if (offsetY < 0) offsetY = 0;

    COORD c;
    c.X = x + offsetX;
    c.Y = y + offsetY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void Console::Clear() {
    system("cls");
}

void Console::SetColor(int colorCode) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorCode);
}

void Console::ShowCursor(bool show) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = show;
    SetConsoleCursorInfo(out, &cursorInfo);
}

int Console::GetConsoleWidth() { return width; }
int Console::GetConsoleHeight() { return height; }

std::string Console::GetStringInput(int x, int y, int maxLength, bool isPassword) {
    SetCursor(x, y);
    ShowCursor(true);
    std::string input = "";
    while (true) {
        char ch = _getch();
        if (ch == 13) { // Enter
            break;
        } else if (ch == 8) { // Backspace
            if (!input.empty()) {
                input.pop_back();
                SetCursor(x + input.length(), y);
                std::cout << " ";
                SetCursor(x + input.length(), y);
            }
        } else if (input.length() < maxLength && ch >= 32 && ch <= 126) {
            input += ch;
            if (isPassword) {
                std::cout << "*";
            } else {
                std::cout << ch;
            }
        }
    }
    ShowCursor(false);
    return input;
}
