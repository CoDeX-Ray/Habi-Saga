#include "Storage.h"
#include <fstream>
#include <sstream>

std::vector<User> Storage::LoadUsers() {
    std::vector<User> users;
    std::ifstream file("users.dat");
    if (!file.is_open()) return users;

    std::string line;
    while(std::getline(file, line)) {
        if(line.empty()) continue;
        std::stringstream ss(line);
        std::string user, pass, avatar;
        int lvl, xp, nXp;
        std::getline(ss, user, ',');
        std::getline(ss, pass, ',');
        std::getline(ss, avatar, ',');
        ss >> lvl; ss.ignore();
        ss >> xp; ss.ignore();
        ss >> nXp;
        
        int reb = 0;
        if (!ss.eof() && ss.peek() == ',') {
            ss.ignore();
            ss >> reb;
        }
        
        User u(user, pass);
        u.avatarClass = avatar;
        u.level = lvl;
        u.xp = xp;
        u.nextLevelXp = nXp;
        u.rebirths = reb;
        users.push_back(u);
    }
    return users;
}

void Storage::SaveUsers(const std::vector<User>& users) {
    std::ofstream file("users.dat");
    for(const auto& u : users) {
        file << u.username << "," << u.password << "," << u.avatarClass << ","
             << u.level << "," << u.xp << "," << u.nextLevelXp << "," << u.rebirths << "\n";
    }
}

std::vector<Quest> Storage::LoadQuests(std::string username) {
    std::vector<Quest> quests;
    std::ifstream file(username + "_quests.dat");
    if(!file.is_open()) return quests;

    std::string line;
    while(std::getline(file, line)) {
        if(line.empty()) continue;
        std::stringstream ss(line);
        int id, xp, completed;
        std::string title, desc;
        long long date;

        ss >> id; ss.ignore();
        std::getline(ss, title, ',');
        std::getline(ss, desc, ',');
        ss >> xp; ss.ignore();
        ss >> completed; ss.ignore();
        ss >> date;

        Quest q(id, title, desc, xp);
        q.isCompleted = (completed == 1);
        q.dateAdded = date;
        quests.push_back(q);
    }
    return quests;
}

void Storage::SaveQuests(std::string username, const std::vector<Quest>& quests) {
    std::ofstream file(username + "_quests.dat");
    for(const auto& q : quests) {
        file << q.id << "," << q.title << "," << q.description << "," 
             << q.rewardXp << "," << (q.isCompleted ? 1 : 0) << "," << q.dateAdded << "\n";
    }
}
