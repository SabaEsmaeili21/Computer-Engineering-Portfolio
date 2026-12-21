#ifndef __TRADESYSTEM_HPP__
#define __TRADESYSTEM_HPP__
#include <iostream>
#include <memory>
#include <vector>
#include "ShareHolder.hpp"
#include "Company.hpp"
#include "Market.hpp"


using namespace std;

class TradeSystem{
    public:
    TradeSystem(string companyFileName, string shareHolderFileName);
    string UserRegistration(string username, int credit);
    string ReportShareHolder(string username);
    string SellShare(Order& order);
    string BuyShare(Order& order);
    string ReportCompany(string companyName);
    string CancelOrder(int id);

    private:
    void ReadCompany(string fileName);
    void ReadShareHolder(string fileName);
    shared_ptr<ShareHolder> FindShareHolder(string name);
    shared_ptr<Company> FindCompany(string name);
    void ProcessTradeHoldings(shared_ptr<ShareHolder>& buyer, shared_ptr<ShareHolder>& seller, const Order& order);
    void SetLastTradedPrice(string companyName, int price);
    void ExecuteTrade(const Order& buyOrder, const Order& sellOrder, string companyName);
    void UpdateHolderAfterCancelation(const Order& order);

    vector<shared_ptr<ShareHolder>> shareHolders_;
    vector<shared_ptr<Company>> companies_;
    Market market_;

};


#endif