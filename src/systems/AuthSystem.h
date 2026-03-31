#ifndef AUTHSYSTEM_H
#define AUTHSYSTEM_H

#include <string>
#include "../models/User.h"

class AuthSystem {
public:
    static bool Login(std::string username, std::string password);
    static bool Register(std::string username, std::string password);
    static User* GetCurrentUser();
    static void Logout();
private:
    static User* currentUser;
};

#endif
