#ifndef USER_HPP
#define USER_HPP

#include <string>
#include "../interfaces/IObserver.hpp"
using namespace std;

class User: public IObserver {
    string name;
    string password;

public:
    User(string name, string password);
    string getName();
    string getPassword();
    void update(string message);
};

#endif