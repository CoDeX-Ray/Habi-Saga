#ifndef USER_H
#define USER_H

#include <string>

class User {
public:
    std::string username;
    std::string password;
    std::string avatarClass;
    int level;
    int xp;
    int nextLevelXp;
    int rebirths;
    
    User();
    User(std::string uname, std::string pwd);
    void GainXP(int amount);
};

#endif
