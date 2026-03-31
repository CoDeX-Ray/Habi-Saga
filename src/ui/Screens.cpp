#include "Screens.h"
#include "Console.h"
#include "AsciiArt.h"
#include "../systems/AuthSystem.h"
#include "../systems/QuestSystem.h"
#include "../systems/SearchSort.h"
#include "../core/Storage.h"
#include <iostream>
#include <conio.h>
#include <vector>

void Screens::DrawBox(int x, int y, int width, int height) {
    Console::SetCursor(x, y);
    std::cout << "\xC9"; 
    for(int i=0; i<width-2; i++) std::cout << "\xCD"; 
    std::cout << "\xBB"; 
    
    for(int i=1; i<height-1; i++) {
        Console::SetCursor(x, y+i); std::cout << "\xBA";
        Console::SetCursor(x+width-1, y+i); std::cout << "\xBA";
    }
    
    Console::SetCursor(x, y+height-1);
    std::cout << "\xC8"; 
    for(int i=0; i<width-2; i++) std::cout << "\xCD"; 
    std::cout << "\xBC"; 
}

void Screens::ShowSplashScreen() {
    while(true) {
        Console::Clear();
        Console::SetColor(11);
        auto logo = AsciiArt::GetLogo();
        int startY = 11; // Moved down to correctly center vertically
        int startX = (Console::GetConsoleWidth() - logo[0].length()) / 2;
        for(size_t i=0; i<logo.size(); i++) {
            Console::SetCursor(startX, startY+i);
            std::cout << logo[i];
        }
        Console::SetColor(8);
        std::string msg = "--- Press [A] About Habi Saga   |   Press [C] Continue to Login ---";
        Console::SetCursor((Console::GetConsoleWidth() - msg.length())/2, startY + logo.size() + 2);
        std::cout << msg;
        
        char c = _getch();
        if(c == 'c' || c == 'C') {
            break;
        } else if(c == 'a' || c == 'A') {
            Console::Clear();
            Console::SetColor(11);
            DrawBox(20, 5, 80, 20);
            Console::SetColor(14);
            Console::SetCursor(48, 7); std::cout << "--- ABOUT HABI SAGA ---";
            Console::SetColor(15);
            Console::SetCursor(25, 10); std::cout << "Habi Saga is a console-based gamified habit formation system.";
            Console::SetCursor(25, 12); std::cout << "Transform your daily habits into an RPG adventure! Complete real-world";
            Console::SetCursor(25, 13); std::cout << "tasks to earn experience points (XP) and level up your custom avatar.";
            Console::SetCursor(25, 15); std::cout << "The application stores your data securely and dynamically scales";
            Console::SetCursor(25, 16); std::cout << "its beautiful geometric ASCII art to your terminal window.";
            Console::SetColor(10);
            Console::SetCursor(40, 22); std::cout << "Press any key to return to Title...";
            _getch();
        }
    }
}

void Screens::ShowLoginScreen() {
    bool loggedIn = false;
    while(!loggedIn) {
        Console::Clear();
        Console::SetColor(15);
        DrawBox(25, 8, 70, 15);
        
        Console::SetColor(14);
        Console::SetCursor(52, 10); std::cout << "LOGIN / REGISTER";
        
        Console::SetColor(15);
        Console::SetCursor(40, 13); std::cout << "Username : [               ]";
        Console::SetCursor(40, 15); std::cout << "Password : [               ]";
        
        Console::SetColor(14);
        Console::SetCursor(32, 18); std::cout << "Available Commands: [L] Login  [R] Register  [Q] Quit";
        Console::SetColor(15);
        Console::SetCursor(32, 20); std::cout << "Select command: ";

        char choice = _getch();
        if(choice == 'q' || choice == 'Q') {
            exit(0);
        } else if(choice == 'l' || choice == 'L' || choice == 'r' || choice == 'R') {
            Console::SetCursor(32, 20); std::cout << "                            ";
            std::string user = Console::GetStringInput(52, 13, 13, false);
            std::string pass = Console::GetStringInput(52, 15, 13, true);
            
            if(choice == 'l' || choice == 'L') {
                if(AuthSystem::Login(user, pass)) {
                    loggedIn = true;
                    QuestSystem::PopulateDefaultQuestsIfEmpty();
                } else {
                    Console::SetColor(12);
                    Console::SetCursor(40, 21); std::cout << "Invalid credentials! Press any key.";
                    _getch();
                }
            } else {
                if(AuthSystem::Register(user, pass)) {
                    loggedIn = true;
                    QuestSystem::PopulateDefaultQuestsIfEmpty();
                } else {
                    Console::SetColor(12);
                    Console::SetCursor(40, 21); std::cout << "Username taken! Press any key.";
                    _getch();
                }
            }
        }
    }
}

int Screens::ShowDashboard() {
    Console::Clear();
    User* user = AuthSystem::GetCurrentUser();
    
    // Draw Dashboard Frame
    Console::SetColor(11);
    DrawBox(5, 2, 110, 28);
    DrawBox(7, 4, 30, 20); // Avatar Box
    
    // Dynamic Avatar Color Scaling
    int colorMapping[] = {10, 11, 9, 13, 12, 14, 6, 5, 3, 15, 15};
    int colorIdx = (user->level / 10);
    if(colorIdx > 10) colorIdx = 10;
    Console::SetColor(colorMapping[colorIdx]);
    
    auto knight = AsciiArt::GetKnight();
    for(size_t i=0; i<knight.size(); i++) {
        Console::SetCursor(13, 9+i); // Moved Y offset to 9 to vertically center exactly in a 20-height internal box
        std::cout << knight[i];
    }
    
    // User Stats
    Console::SetColor(14);
    Console::SetCursor(40, 5); std::cout << "--- Adventurer Profile ---";
    Console::SetColor(15);
    Console::SetCursor(40, 7); std::cout << "Name    : " << user->username;
    Console::SetCursor(40, 8); std::cout << "Class   : " << user->avatarClass;
    Console::SetCursor(40, 9); std::cout << "Level   : " << user->level << (user->level >= 100 ? " (MAX)" : "");
    Console::SetColor(14);
    Console::SetCursor(40, 10); std::cout << "Rebirth : " << user->rebirths << " Badges";
    
    // XP Bar
    Console::SetColor(15);
    Console::SetCursor(40, 12); std::cout << "XP Progress [" << user->xp << "/" << user->nextLevelXp << "]";
    Console::SetCursor(40, 13); std::cout << "[";
    int progressBars = (static_cast<double>(user->xp) / user->nextLevelXp) * 40;
    for(int i=0; i<40; i++) {
        if(i < progressBars) { Console::SetColor(10); std::cout << "#"; }
        else { Console::SetColor(8); std::cout << "-"; }
    }
    Console::SetColor(15); std::cout << "]";

    // Menu
    DrawBox(40, 15, 65, 14);
    Console::SetColor(14);
    Console::SetCursor(42, 16); std::cout << "[1] View Active Quests (HabiTracker)";
    Console::SetCursor(42, 18); std::cout << "[2] Add Custom Quest (New Habit)";
    Console::SetCursor(42, 20); std::cout << "[3] Logout (Return to Login Screen)";
    Console::SetCursor(42, 22); std::cout << "[4] Quit Application";
    Console::SetCursor(42, 24); std::cout << "[5] Rebirth (Require Lv.100)";

    // Instructions
    Console::SetColor(8);
    Console::SetCursor(42, 26); std::cout << "Instruction: Input a number key (1-5).";
    
    Console::SetColor(15);
    Console::SetCursor(42, 27); std::cout << "Choose an action: ";
    
    while(true) {
        char c = _getch();
        if(c == '1') return 1;
        if(c == '2') return 2;
        if(c == '3') return 3;
        if(c == '4') return 4;
        if(c == '5') {
            if(user->level >= 100) {
                user->level = 1;
                user->xp = 0;
                user->nextLevelXp = 100;
                user->rebirths += 1;
                
                std::vector<User> users = Storage::LoadUsers();
                for(auto& u : users) {
                    if(u.username == user->username) { u = *user; break; }
                }
                Storage::SaveUsers(users);
                
                Console::SetColor(13);
                Console::SetCursor(42, 28); std::cout << "Ascension successful! Rebirth Badge Acquired.";
                _getch();
                return 5;
            } else {
                Console::SetColor(12);
                Console::SetCursor(42, 28); std::cout << "You must be Level 100 to rebirth!       ";
                _getch();
                Console::SetCursor(42, 28); std::cout << "                                        ";
            }
        }
    }
}

void Screens::ShowQuestMenu() {
    bool sortByXp = false;
    while(true) {
        Console::Clear();
        Console::SetColor(13);
        DrawBox(5, 2, 110, 26);
        
        Console::SetColor(15);
        Console::SetCursor(8, 4); 
        if(sortByXp) std::cout << "--- Active Quests (Sorted by XP) ---";
        else std::cout << "--- Active Quests ---";
        
        std::vector<Quest> quests = QuestSystem::GetActiveQuests();
        if(sortByXp && !quests.empty()) {
            SearchSort::QuickSortQuestsByReward(quests, 0, quests.size() - 1);
        }
        
        int row = 6;
        if(quests.empty()) {
            Console::SetColor(8);
            Console::SetCursor(8, 6); std::cout << "No active quests! You conquered everything.";
        }
        for(size_t i=0; i<quests.size(); i++) {
            if(row > 22) break; // Basic pagination prevention for simplicity
            Console::SetColor(10);
            Console::SetCursor(8, row);
            std::cout << (i + 1) << ". [ ] " << quests[i].title << " (XP: " << quests[i].rewardXp << ")";
            row += 2;
        }
        
        Console::SetColor(8);
        Console::SetCursor(8, 23); std::cout << "Instruction: Enter a command letter to interact with quests.";

        Console::SetColor(14);
        Console::SetCursor(8, 24);
        std::cout << "Available Commands: [C] Complete   [S] Sort XP   [F] Search   [B] Back";
        
        Console::SetColor(15);
        Console::SetCursor(8, 26); std::cout << "Select command: ";
        
        char c = _getch();
        if(c == 'b' || c == 'B') return;
        if(c == 's' || c == 'S') {
            sortByXp = !sortByXp; // Toggle sorting
        }
        if(c == 'c' || c == 'C') {
            Console::SetCursor(8, 26); std::cout << "                                                           ";
            Console::SetCursor(8, 26); std::cout << "Enter List Number to complete: [     ]";
            std::string idStr = Console::GetStringInput(40, 26, 4);
            if(!idStr.empty()) {
                try {
                    int listNum = std::stoi(idStr);
                    int idx = listNum - 1;
                    if(idx >= 0 && idx < quests.size()) {
                        int realId = quests[idx].id;
                        QuestSystem::CompleteQuest(realId);
                        Console::SetColor(10);
                        Console::SetCursor(8, 27); std::cout << "+ " << quests[idx].rewardXp << " XP GAINED! Quest Cleared! Press any key.";
                        _getch();
                    }
                } catch(...) {}
            }
        }
        if(c == 'f' || c == 'F') {
            Console::SetCursor(8, 26); std::cout << "                                                           ";
            Console::SetCursor(8, 26); std::cout << "Enter Keyword: [                    ]";
            std::string kw = Console::GetStringInput(24, 26, 19);
            auto found = SearchSort::SearchQuestsByTitle(quests, kw);
            Console::Clear(); DrawBox(5,2,110,26); Console::SetCursor(8,4); std::cout << "--- Search Results ---";
            row = 6;
            for(size_t i=0; i<found.size(); i++) {
                Console::SetColor(10);
                Console::SetCursor(8, row);
                std::cout << "- [ ] " << found[i].title << " (XP: " << found[i].rewardXp << ")";
                row += 2;
            }
            Console::SetColor(14);
            Console::SetCursor(8, 26); std::cout << "Press any key to return to Quest Menu...";
            _getch();
        }
    }
}

void Screens::ShowAchievements() {
    Console::Clear();
    Console::SetColor(11);
    DrawBox(5, 2, 110, 26);
    
    Console::SetColor(14);
    Console::SetCursor(8, 4); std::cout << "--- Create New Custom Quest ---";
    
    Console::SetColor(8);
    Console::SetCursor(8, 5); std::cout << "Instruction: Enter custom quest details to forge a new habit. Press Enter after each field.";

    Console::SetColor(15);
    Console::SetCursor(8, 7); std::cout << "Title: [                                        ]";
    std::string title = Console::GetStringInput(16, 7, 38);
    
    Console::SetCursor(8, 9); std::cout << "Desc : [                                                            ]";
    std::string desc = Console::GetStringInput(16, 9, 58);
    
    Console::SetCursor(8, 11); std::cout << "Reward XP (integer): [     ]";
    std::string xpStr = Console::GetStringInput(30, 11, 4);
    int xp = 50;
    try { if(!xpStr.empty()) xp = std::stoi(xpStr); } catch(...) {}
    
    QuestSystem::AddQuest(title, desc, xp);
    
    Console::SetColor(10);
    Console::SetCursor(8, 14); std::cout << "Quest Successfully forged in the Saga! Press any key to return...";
    _getch();
}
