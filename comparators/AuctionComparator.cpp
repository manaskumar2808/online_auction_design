#include "AuctionComparator.hpp"
#include "../models/Auction.hpp"

bool AuctionComparator::operator()(Auction* a, Auction* b) {
    return a->getEndTime() > b->getEndTime();
}