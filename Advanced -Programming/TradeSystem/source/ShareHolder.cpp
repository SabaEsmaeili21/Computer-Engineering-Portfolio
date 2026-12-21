#include <iostream>
#include <memory>

using namespace std;

#include "ShareHolder.hpp"
#include "Market.hpp"

ShareHolder::ShareHolder(std::string username, int credit, const map<std::string, int>& shares)
    : username_(username), freeCredit_(credit), freeShares_(shares){}

string ShareHolder::GetName() const{
    return username_;
}

string ShareHolder::Report(const Market& market) const{
    return username_ + " Portfolio\n"
    + "Total free assets: $" + to_string(calculateAssets(market)) + "\n"
    + "Free credit: $" + to_string(freeCredit_) + "\n"
    + "Locked credit: $" + to_string(lockedCredit_) + "\n"
    + "Free shares:\n"
    + GetFreeShares()
    + "Locked shares:\n"
    + GetLockedShares();
}

int ShareHolder::calculateAssets(const Market& market) const{
    int shareCredit = 0;
    for(const auto& pair : freeShares_){
        int currentPrice = market.GetPrice(pair.first);
        shareCredit += pair.second * currentPrice;
    }
    return shareCredit + freeCredit_;
}

bool ShareHolder::HasEnoughShares(int shareCount, string companyName) const{
    auto it = freeShares_.find(companyName);
    if(it == freeShares_.end())
        return false;
    return it->second >= shareCount;
}

void ShareHolder::AddFreeShare(string companyName, int shareCount){
    freeShares_[companyName] += shareCount;
}

void ShareHolder::RemoveLockedShares(string companyName){
    lockedShares_.erase(companyName);
}

void ShareHolder::AddFreeCredit(int value){
    freeCredit_ += value;
}

void ShareHolder::RemoveLockedCredit(int value){
    lockedCredit_ -= value;
}

void ShareHolder::LockShares(string companyName, int shareCount){
    if(freeShares_[companyName] == shareCount)
        freeShares_.erase(companyName);
    else
        freeShares_[companyName] -= shareCount;

    lockedShares_[companyName] += shareCount;
}

bool ShareHolder::HasEnoughCredit(int value) const{
    return value <= freeCredit_;
}

void ShareHolder::LockCredit(int value){
    freeCredit_ -= value;
    lockedCredit_ += value;
}

string ShareHolder::GetFreeShares()const{
    if(freeShares_.empty())
        return "(empty)\n" ;
    string message;
    int i = 1;
    for (const auto& [name, count] : freeShares_) {
        message += to_string(i) + ". " + name + ": " + to_string(count) + "\n";
        i++;
    }
    return message;
}

string ShareHolder::GetLockedShares()const{
    if(lockedShares_.empty())
    return "(empty)\n";
    string message;
    int i = 1;
    for (const auto& [name, count] : lockedShares_) {
        message += to_string(i) + ". " + name + ": " + to_string(count) + "\n";
        i++;
    }
    return message;
}

void ShareHolder::FreeCredit(int value){
    freeCredit_ += value;
    lockedCredit_ -= value;
}

void ShareHolder::FreeShares(string companyName, int shareCount){
    if(lockedShares_[companyName] == shareCount)
        lockedShares_.erase(companyName);
    else
        lockedShares_[companyName] -= shareCount;

    freeShares_[companyName] += shareCount;
}
