#include "Auction.hpp"
#include "User.hpp"
#include "Bidder.hpp"

Auction::Auction(string id, string name, string description, Category category, double startingPrice, double duration, User* auctioneer) {
    this->id = id;
    this->name = name;
    this->description = description;
    this->category = category;
    this->startingPrice = startingPrice;
    this->startTime = steady_clock::now();
    this->duration = duration;
    this->auctioneer = auctioneer;
}

string Auction::getId() {
    return this->id;
}

string Auction::getName() {
    return this->name;
}

string Auction::getDescription() {
    return this->description;
}

Category Auction::getCategory() {
    return this->category;
}

double Auction::getStartingPrice() {
    return this->startingPrice;
}

Bidder* Auction::getHighestBidder() {
    return this->highestBidder;
}

vector<Bidder*> Auction::getBidders() {
    return this->bidders;
}

steady_clock::time_point Auction::getStartTime() {
    return this->startTime;
}

double Auction::getDuration() {
    return this->duration;
}

steady_clock::time_point Auction::getEndTime() const {
    steady_clock::time_point endTime = startTime + std::chrono::seconds((long long)duration);
    return endTime;
}

User* Auction::getAuctioneer() {
    return this->auctioneer;
}

Status Auction::getStatus() {
    return this->status;
}

void Auction::setStatus(Status status) {
    this->status = status;
}

void Auction::placeBid(double bid, Bidder* bidder) {
    Bidder* exitingBidder = nullptr;
    for(Bidder* b : bidders) {
        if(b->getName() == bidder->getName()) {
            exitingBidder = b;
            break;
        }
    }

    if(exitingBidder == nullptr)
        bidders.push_back(bidder);
    else
        exitingBidder->setBid(bid);

    if(highestBidder == nullptr || highestBidder->getBid() < bid) {
        notify("New highest bidder:\"" + bidder->getName() + "\" with bid:" + to_string(bid));
        highestBidder = bidder;
    }
}

void Auction::notify(string message) {
    for(Bidder* bidder : this->bidders) {
        bidder->update(message);
    }
}