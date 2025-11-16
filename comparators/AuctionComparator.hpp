#ifndef AUCTION_COMPARATOR_HPP
#define AUCTION_COMPARATOR_HPP

#include "../models/Auction.hpp"

struct AuctionComparator {
    bool operator()(Auction* a, Auction* b);
};

#endif