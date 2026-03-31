#include "Engine.h"
#include "../ui/Console.h"
#include "../ui/Screens.h"
#include "../systems/AuthSystem.h"

Engine::Engine() {
    isRunning = true;
}

Engine::~Engine() {}

void Engine::Run() {
    Console::Initialize();
    GameLoop();
}

void Engine::GameLoop() {
    while(isRunning) {
        Screens::ShowSplashScreen();
        Screens::ShowLoginScreen();
        bool loggedIn = true;
        while(loggedIn) {
            int choice = Screens::ShowDashboard();
            if (choice == 3) {
                AuthSystem::Logout();
                loggedIn = false; 
            } else if (choice == 4) {
                loggedIn = false;
                isRunning = false;
            } else if (choice == 1) {
                Screens::ShowQuestMenu();
            } else if (choice == 2) {
                Screens::ShowAchievements();
            }
        }
    }
    Console::Clear();
    Console::SetCursor(Console::GetConsoleWidth()/2 - 10, Console::GetConsoleHeight()/2);
    Console::SetColor(15);
    // std::cout << "Farewell, Adventurer!" << std::endl;
}
