#include <iostream>
#include "User.hpp"
using namespace std;

User::User(string name, string password) {
    this->name = name;
    this->password = password;
}

string User::getName() {
    return this->name;
}

string User::getPassword() {
    return this->password;
}

void User::update(string message) {
    cout << "[RECEIVED NOTIFICATION user:\"" << name << "\" message:\"" << message << "\"]" << endl;
}