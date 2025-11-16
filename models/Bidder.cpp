#include "Bidder.hpp"

Bidder::Bidder(string name, string password, double bid): User(name, password) {
    this->bid = bid;
}

void Bidder::setBid(double bid) {
    this->bid = bid;
}

double Bidder::getBid() {
    return this->bid;
}