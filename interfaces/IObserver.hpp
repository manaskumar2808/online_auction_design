#ifndef IOBSERVER_HPP
#define IOBSERVER_HPP

#include <string>
using namespace std;

class IObserver {
public:
    virtual void update(string message) = 0;
};

#endif