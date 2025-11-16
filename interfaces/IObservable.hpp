#ifndef OBSERVABLE_HPP
#define OBSERVABLE_HPP

#include <string>
using namespace std;

class IObservable {
public:
    virtual void notify(string message) = 0;
};

#endif