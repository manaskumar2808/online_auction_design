#include "UserManager.hpp"
#include "../models/User.hpp"

UserManager* UserManager::instance = nullptr;

UserManager::UserManager() {}

UserManager* UserManager::getInstance() {
    if(instance == nullptr)
        instance = new UserManager();
    return instance;
}

User* UserManager::addUser(string name, string password) {
    User* user = new User(name, password);
    users.push_back(user);
    return user;
}

User* UserManager::getUser(string name) {
    for(User* user : users) {
        if(user->getName() == name)
            return user;
    }
    return nullptr;
}

vector<User*> UserManager::getUsers() {
    return this->users;
}