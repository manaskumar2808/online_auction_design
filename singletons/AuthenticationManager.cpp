#include <iostream>
#include "AuthenticationManager.hpp"
#include "UserManager.hpp"
#include "../models/User.hpp"

AuthenticationManager* AuthenticationManager::instance = nullptr;

AuthenticationManager::AuthenticationManager() {}

AuthenticationManager* AuthenticationManager::getInstance() {
    if(instance == nullptr)
        instance = new AuthenticationManager();
    return instance;
}

User* AuthenticationManager::getCurrentUser() {
    return currentUser;
}

bool AuthenticationManager::login(string name, string password) {
    User* user = UserManager::getInstance()->getUser(name);
    if(!user) {
        cout << "[LOGIN FAILURE user:\"" << name << "\" not found!]" << endl;
        return false;
    }
    if(user->getPassword() != password) {
        cout << "[LOGIN FAILURE user:\"" << name << "\" wrong password!]" << endl;
        return false;
    }

    currentUser = user;
    cout << "[LOGIN SUCCESS user:\"" << name << "\"]" << endl;
    return false;
}

void AuthenticationManager::logout() {
    cout << "[LOGOUT SUCCESS user:\"" << currentUser->getName() << "\"]" << endl;
    currentUser = nullptr;
}