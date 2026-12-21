#ifndef __SHAREHOLDER_HPP__
#define __SHAREHOLDER_HPP__
#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <string>

#include "Market.hpp"

using namespace std;

class ShareHolder{
    public:

    ShareHolder(std::string username, int credit, const map<std::string, int>& shares = {});
    string Report(const Market& market)const;
    string GetName() const;
    bool HasEnoughShares(int shareCount, string companyName) const;
    void AddFreeShare(string companyName, int shareCount);
    void RemoveLockedShares(string companyName);
    void AddFreeCredit(int value);
    void RemoveLockedCredit(int value);
    void LockShares(string companyName, int shareCount);
    bool HasEnoughCredit(int value) const;
    void LockCredit(int value);
    void FreeCredit(int value);
    void FreeShares(string companyName, int shareCount);

    private:

    int calculateAssets(const Market& market) const;
    string GetFreeShares() const;
    string GetLockedShares() const;
    string username_;
    int lockedCredit_ = 0;
    int freeCredit_;
    map<string, int> freeShares_;   
    map<string, int> lockedShares_; //name of company and number of shares
};

#endif