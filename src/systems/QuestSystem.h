#ifndef QUESTSYSTEM_H
#define QUESTSYSTEM_H

#include <vector>
#include <string>
#include "../models/Quest.h"

class QuestSystem {
public:
    static void AddQuest(std::string title, std::string desc, int xpReward);
    static void CompleteQuest(int id);
    static std::vector<Quest> GetActiveQuests();
    static std::vector<Quest> GetCompletedQuests();
    static std::vector<Quest> GetAllQuests();
    static void PopulateDefaultQuestsIfEmpty();
};

#endif
