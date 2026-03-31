#ifndef STORAGE_H
#define STORAGE_H

#include "../models/User.h"
#include "../models/Quest.h"
#include <vector>

class Storage {
public:
    static std::vector<User> LoadUsers();
    static void SaveUsers(const std::vector<User>& users);
    
    static std::vector<Quest> LoadQuests(std::string username);
    static void SaveQuests(std::string username, const std::vector<Quest>& quests);
};

#endif
