#ifndef CONSOLE_H
#define CONSOLE_H

#include <string>
#include <windows.h>

class Console {
public:
    static void Initialize();
    static void SetCursor(int x, int y);
    static void Clear();
    static void SetColor(int colorCode);
    static void ShowCursor(bool show);
    static std::string GetStringInput(int x, int y, int maxLength, bool isPassword = false);
    static int GetConsoleWidth();
    static int GetConsoleHeight();
private:
    static int width;
    static int height;
};

#endif
