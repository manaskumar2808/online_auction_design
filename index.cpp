#include <iostream>
#include <thread>
#include "singletons/AuthenticationManager.hpp"
#include "singletons/UserManager.hpp"
#include "singletons/AuctionManager.hpp"
#include "models/Auction.hpp"
#include "models/User.hpp"
#include "models/Bidder.hpp"
#include "enums/Category.hpp"
#include "enums/Status.hpp"
using namespace std;

int main() {
    AuthenticationManager* authenticationManager = AuthenticationManager::getInstance();
    UserManager* userManager = UserManager::getInstance();
    AuctionManager* auctionManager = AuctionManager::getInstance();

    User* john = userManager->addUser("john", "12345");
    User* mark = userManager->addUser("mark", "12345");
    User* jane = userManager->addUser("jane", "12345");

    bool flag = true;
    while(flag) {
        User* currentUser = authenticationManager->getCurrentUser();
        if(currentUser) {
            cout << "Choices:" << endl;
            cout << "1. Create Auction" << endl;
            cout << "2. View Auctions" << endl;
            cout << "3. Place Bid" << endl;
            cout << "4. Logout" << endl;
            cout << "Press any other key to exit." << endl;

            int choice;
            cout << "Choice: ";
            cin >> choice;

            switch(choice) {
                case 1: {
                    string name, description;
                    int categoryRaw;
                    Category category;
                    double startingPrice, duration;
                    cout << "Name: ";
                    getline(cin >> ws, name);
                    cout << "Description: ";
                    getline(cin >> ws, description);
                    cout << "Category: ";
                    cin >> categoryRaw;
                    category = static_cast<Category>(categoryRaw);
                    cout << "Starting Price: ";
                    cin >> startingPrice;
                    cout << "Duration (in seconds): ";
                    cin >> duration;
                    auctionManager->addAuction(name, description, category, startingPrice, duration, currentUser);
                    break;
                }
                case 2: {
                    vector<Auction*> auctions = auctionManager->getAuctions();
                    for(Auction* auction : auctions) {
                        string categoryStr = "";
                        switch(auction->getCategory()) {
                            case Category::ART:
                                categoryStr = "Art";
                                break;
                            case Category::ELECTRONICS:
                                categoryStr = "Electronics";
                                break;
                            case Category::VEHICLE:
                                categoryStr = "Vehicle";
                                break;
                            default:
                                break;
                        }

                        string statusStr = "";
                        switch(auction->getStatus()) {
                            case Status::ACTIVE:
                                statusStr = "Active";
                                break;
                            case Status::EXPIRED:
                                statusStr = "Expired";
                                break;
                            default:
                                break;
                        }

                        cout << "[Auction id:" << auction->getId() << " name:\"" << auction->getName() << "\" category:\"" << categoryStr << "\" starting price:$" << auction->getStartingPrice() << " duration:" << auction->getDuration() << " status:\"" << statusStr << "\"";
                        Bidder* highestBidder = auction->getHighestBidder();
                        if(highestBidder)
                            cout << " highest bidder:\"" << highestBidder->getName() << "\" highest bid:$" << highestBidder->getBid() << "]";
                        else
                            cout << "]";
                        cout << endl;
                    }
                    break;
                }
                case 3: {
                    string auctionId;
                    cout << "Auction ID: ";
                    cin >> auctionId;
                    Auction* auction = auctionManager->getAuction(auctionId);
                    if(!auction) {
                        cout << "Auction not found!" << endl;
                        break;
                    }
                    if(auction->getStatus() != Status::ACTIVE) {
                        cout << "Auction is not active!" << endl;
                        break;
                    }
                    double bid;
                    cout << "Bid: ";
                    cin >> bid;
                    Bidder* bidder = new Bidder(currentUser->getName(), currentUser->getPassword(), bid);
                    auctionManager->placeBid(bid, bidder, auction);
                    break;
                }
                case 4: {
                    authenticationManager->logout();
                    break;
                }
                default: {
                    flag = false;
                    continue;
                }
            }
        } else {
            cout << "Choices:" << endl;
            cout << "1. Login" << endl;
            cout << "Press any other key to exit." << endl;

            int choice;
            cout << "Choice: ";
            cin >> choice;
            if(choice != 1) {
                flag = false;
                continue;
            }

            string username, password;
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;
            authenticationManager->login(username, password);
        }
    }

    return 0;
}