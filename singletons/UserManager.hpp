#ifndef USER_MANAGER_HPP
#define USER_MANAGER_HPP

#include <vector>
#include <string>
using namespace std;

class User;

class UserManager {
    vector<User*> users;
    static UserManager* instance;

    UserManager();
public:

    static UserManager* getInstance();
    User* addUser(string name, string password);
    User* getUser(string name);
    vector<User*> getUsers();
};

#endif