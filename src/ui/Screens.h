#ifndef SCREENS_H
#define SCREENS_H

#include "../models/User.h"

class Screens {
public:
    static void DrawBox(int x, int y, int width, int height);
    static void ShowSplashScreen();
    static void ShowLoginScreen();
    static int ShowDashboard();
    static void ShowQuestMenu();
    static void ShowAchievements();
};

#endif
