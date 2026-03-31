#include "AuthSystem.h"
#include "../core/Storage.h"

User* AuthSystem::currentUser = nullptr;

bool AuthSystem::Login(std::string username, std::string password) {
    std::vector<User> users = Storage::LoadUsers();
    for (auto& u : users) {
        if (u.username == username && u.password == password) {
            currentUser = new User(u);
            return true;
        }
    }
    return false;
}

bool AuthSystem::Register(std::string username, std::string password) {
    std::vector<User> users = Storage::LoadUsers();
    for (auto& u : users) {
        if (u.username == username) {
            return false;
        }
    }
    User newUser(username, password);
    users.push_back(newUser);
    Storage::SaveUsers(users);
    currentUser = new User(newUser);
    return true;
}

User* AuthSystem::GetCurrentUser() {
    return currentUser;
}

void AuthSystem::Logout() {
    if(currentUser) {
        // Find existing user and update before logout
        std::vector<User> users = Storage::LoadUsers();
        for(auto& u : users) {
            if(u.username == currentUser->username) {
                u = *currentUser;
                break;
            }
        }
        Storage::SaveUsers(users);
        delete currentUser;
        currentUser = nullptr;
    }
}
