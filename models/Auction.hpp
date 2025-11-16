#ifndef AUCTION_HPP
#define AUCTION_HPP

#include <string>
#include <vector>
#include <chrono>
#include "../interfaces/IObservable.hpp"
#include "../enums/Category.hpp"
#include "../enums/Status.hpp"
using namespace std;
using namespace chrono;

class User;
class Bidder;

class Auction: public IObservable {
    string id;
    string name;
    string description;
    Category category;
    double startingPrice;
    Bidder* highestBidder;
    vector<Bidder*> bidders;
    steady_clock::time_point startTime;
    double duration;
    User* auctioneer;
    Status status;

public:
    Auction(string id, string name, string description, Category category, double startingPrice, double duration, User* auctioneer);
    string getId();
    string getName();
    string getDescription();
    Category getCategory();
    double getStartingPrice();
    Bidder* getHighestBidder();
    vector<Bidder*> getBidders();
    steady_clock::time_point getStartTime();
    double getDuration();
    steady_clock::time_point getEndTime() const;
    User* getAuctioneer();
    Status getStatus();
    void setStatus(Status status);
    void placeBid(double bid, Bidder* bidder);
    void notify(string message);
};

#endif