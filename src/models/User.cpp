#include "User.h"

User::User() : level(1), xp(0), nextLevelXp(100), rebirths(0), avatarClass("Novice") {}

User::User(std::string uname, std::string pwd) : username(uname), password(pwd), level(1), xp(0), nextLevelXp(100), rebirths(0), avatarClass("Novice") {}

void User::GainXP(int amount) {
    if(level >= 100) return; // Max level established
    xp += amount;
    while(xp >= nextLevelXp && level < 100) {
        level++;
        xp -= nextLevelXp;
        nextLevelXp = static_cast<int>(nextLevelXp * 1.5);
    }
    if (level >= 100) {
        level = 100;
        xp = nextLevelXp;
    }
}
