#include <iostream>
#include <chrono>
#include <iomanip>
#include <ctime>
#include "AuctionManager.hpp"
#include "../models/Auction.hpp"
#include "../models/User.hpp"
#include "../models/Bidder.hpp"


std::string toISO(const std::chrono::steady_clock::time_point& tp) {
    using namespace std::chrono;

    auto sys_now = system_clock::now();
    auto steady_now = steady_clock::now();

    auto diff = tp - steady_now;

    auto sys_tp = time_point_cast<system_clock::duration>(sys_now + diff);

    std::time_t tt = system_clock::to_time_t(sys_tp);
    std::tm tm = *std::gmtime(&tt);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
    return oss.str();
}

AuctionManager* AuctionManager::instance = nullptr;

AuctionManager::AuctionManager() {
    auctionId = 0;
    thread(&AuctionManager::auctionWorker, this).detach();
}

AuctionManager* AuctionManager::getInstance() {
    if(instance == nullptr)
        instance = new AuctionManager();
    return instance;
}

void AuctionManager::addAuction(string name, string description, Category category, double startingPrice, double duration, User* auctioneer) {
    Auction* auction = new Auction("auction_" + to_string(auctionId++), name, description, category, startingPrice, duration, auctioneer);
    activeAuctionsHeap.push(auction);
    auctions.push_back(auction);
    cout << "[AUCTION MANAGER  New auction created: " << auction->getId() << "]" << endl;
}

Auction* AuctionManager::getAuction(string id) {
    for(Auction* a : auctions) {
        if(a->getId() == id)
            return a;
    }
    return nullptr;
}

vector<Auction*> AuctionManager::getAuctions() {
    return auctions;
}

void AuctionManager::placeBid(double bid, Bidder* bidder, Auction* auction) {
    if(auction->getStatus() == Status::EXPIRED) {
        cout << "[AUCTION MANAGER  Auction already expired: " << auction->getId() << "]" << endl;
        return;
    }
    if(bid < auction->getStartingPrice()) {
        cout << "[AUCTION MANAGER  Bid too low: " << bid << " (minimum bid: " << auction->getStartingPrice() << ")]" << endl;
        return;
    }
    auction->placeBid(bid, bidder);
    cout << "[AUCTION MANAGER  Bid placed: " << bid << " by " << bidder->getName() << "]" << endl;
}

void AuctionManager::auctionWorker() {
    while (true) {
        if (!activeAuctionsHeap.empty()) {
            Auction* next = activeAuctionsHeap.top();

            auto now = steady_clock::now();
            auto endTime = next->getEndTime();
            // cout << "[AUCTION MANAGER  Auction " << next->getId() << " now " << toISO(now) << "]" << endl;
            // cout << "[AUCTION MANAGER  Auction " << next->getId() << " ends at " << toISO(endTime) << "]" << endl;

            if (now >= endTime) {
                Auction* expired = next;
                activeAuctionsHeap.pop();

                expired->setStatus(Status::EXPIRED);
            } else {
                auto sleepDuration = endTime - now;
                this_thread::sleep_for(sleepDuration);
            }
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}