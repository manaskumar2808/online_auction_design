#ifndef AUCTION_MANAGER_HPP
#define AUCTION_MANAGER_HPP

#include <vector>
#include <thread>
#include <queue>
#include "../enums/Category.hpp"
#include "../enums/Status.hpp"
#include "../comparators/AuctionComparator.hpp"
using namespace std;
using namespace chrono;

class Auction;
class Bidder;
class User;

class AuctionManager {
    vector<Auction*> auctions;
    priority_queue<Auction*, vector<Auction*>, AuctionComparator> activeAuctionsHeap;
    static AuctionManager* instance;
    int auctionId;

    AuctionManager();
public:

    static AuctionManager* getInstance();
    void addAuction(string name, string description, Category category, double startingPrice, double duration, User* auctioneer);
    Auction* getAuction(string id);
    vector<Auction*> getAuctions();
    void placeBid(double bid, Bidder* bidder, Auction* auction);
    void auctionWorker();
};

#endif