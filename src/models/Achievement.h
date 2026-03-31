#ifndef ACHIEVEMENT_H
#define ACHIEVEMENT_H

#include <string>

class Achievement {
public:
    std::string title;
    std::string description;
    bool unlocked;

    Achievement(std::string t, std::string d) : title(t), description(d), unlocked(false) {}
};

#endif
