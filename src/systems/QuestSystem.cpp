#include "QuestSystem.h"
#include "AuthSystem.h"
#include "../core/Storage.h"
#include <algorithm>

void QuestSystem::AddQuest(std::string title, std::string desc, int xpReward) {
    User* u = AuthSystem::GetCurrentUser();
    if(!u) return;

    std::vector<Quest> quests = Storage::LoadQuests(u->username);
    int newId = quests.empty() ? 1 : quests.back().id + 1;
    Quest q(newId, title, desc, xpReward);
    quests.push_back(q);
    Storage::SaveQuests(u->username, quests);
}

void QuestSystem::CompleteQuest(int id) {
    User* u = AuthSystem::GetCurrentUser();
    if(!u) return;

    std::vector<Quest> quests = Storage::LoadQuests(u->username);
    for(size_t i=0; i<quests.size(); i++) {
        if(quests[i].id == id && !quests[i].isCompleted) {
            quests[i].isCompleted = true;
            u->GainXP(quests[i].rewardXp);
            Storage::SaveQuests(u->username, quests);
            
            // Save user XP
            std::vector<User> users = Storage::LoadUsers();
            for(auto& userObj : users) {
                if(userObj.username == u->username) {
                    userObj = *u;
                    break;
                }
            }
            Storage::SaveUsers(users);
            break;
        }
    }
}

std::vector<Quest> QuestSystem::GetActiveQuests() {
    User* u = AuthSystem::GetCurrentUser();
    std::vector<Quest> active;
    if(!u) return active;
    std::vector<Quest> quests = Storage::LoadQuests(u->username);
    for(const auto& q : quests) {
        if(!q.isCompleted) active.push_back(q);
    }
    return active;
}

std::vector<Quest> QuestSystem::GetCompletedQuests() {
    User* u = AuthSystem::GetCurrentUser();
    std::vector<Quest> completed;
    if(!u) return completed;
    std::vector<Quest> quests = Storage::LoadQuests(u->username);
    for(const auto& q : quests) {
        if(q.isCompleted) completed.push_back(q);
    }
    return completed;
}

std::vector<Quest> QuestSystem::GetAllQuests() {
    User* u = AuthSystem::GetCurrentUser();
    if(!u) return std::vector<Quest>();
    return Storage::LoadQuests(u->username);
}

void QuestSystem::PopulateDefaultQuestsIfEmpty() {
    User* u = AuthSystem::GetCurrentUser();
    if(!u) return;
    std::vector<Quest> quests = Storage::LoadQuests(u->username);
    if(quests.empty()) {
        AddQuest("The Awakening", "Drink a glass of water first thing in the morning.", 50);
        AddQuest("Warrior's Stride", "Run or walk for 30 minutes outside.", 150);
        AddQuest("Scholar's Focus", "Read 10 pages of a book uninterrupted.", 100);
    }
}
