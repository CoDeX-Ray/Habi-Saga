#ifndef QUEST_H
#define QUEST_H

#include <string>
#include <ctime>

class Quest {
public:
    int id;
    std::string title;
    std::string description;
    int rewardXp;
    bool isCompleted;
    std::time_t dateAdded;

    Quest() : id(0), rewardXp(0), isCompleted(false) {}
    Quest(int i, std::string t, std::string d, int xp) 
        : id(i), title(t), description(d), rewardXp(xp), isCompleted(false) {
        dateAdded = std::time(nullptr);
    }
};

#endif
