#ifndef AUTHENTICATION_MANAGER_HPP
#define AUTHENTICATION_MANAGER_HPP

#include <string>
using namespace std;

class User;

class AuthenticationManager {
    User* currentUser;
    static AuthenticationManager* instance;
    
    AuthenticationManager();
public:

    static AuthenticationManager* getInstance();
    User* getCurrentUser();
    bool login(string name, string password);
    void logout();
};

#endif