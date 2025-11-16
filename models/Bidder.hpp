#ifndef BIDDER_HPP
#define BIDDER_HPP

#include "User.hpp"

class Bidder: public User {
    double bid;
public:
    Bidder(string name, string password, double bid);
    void setBid(double bid);
    double getBid();
};

#endif