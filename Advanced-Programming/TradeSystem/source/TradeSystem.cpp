#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <memory>
#include <map>
#include <algorithm>

#include  "TradeSystem.hpp"
#include "ShareHolder.hpp"
#include "OrderIdGenerator.hpp"
#include "Market.hpp"

using namespace std;

TradeSystem::TradeSystem(string companyFileName, string shareHolderFileName): market_(){
    ReadCompany(companyFileName);
    ReadShareHolder(shareHolderFileName);
}
void TradeSystem::ReadCompany(string filename){
    ifstream file(filename);
    if (!file.is_open()){
        cerr << "Error opening the company.csv file.\n";
        return;}
    string line;
    getline(file, line);
    while(getline(file, line)){
        stringstream ss(line);
        string name;
        int price;
        getline(ss, name, ',');
        ss >> price; 
        companies_.push_back(make_shared<Company>(name));
        market_.SetPrice(name, price);
    }
}

void TradeSystem::ReadShareHolder(string filename){
    ifstream file(filename);
    if (!file.is_open()){
        cerr << "Error opening the shareHolders.csv file.\n";
        return;}

    string line;
    getline(file, line); //skip header
    while (getline(file, line)){
        stringstream ss(line);

        string username;
        int credit;

        getline(ss, username, ',');

        string creditStr;
        getline(ss, creditStr, ',');
        credit = stoi(creditStr);

        map<string, int> shares;

        string shareData;
        while (getline(ss, shareData, ';'))
        {
            stringstream shareStream(shareData);
            string shareName;
            string countStr;

            getline(shareStream, shareName, ':');
            getline(shareStream, countStr);

            int shareCount = stoi(countStr);

            shares[shareName] = shareCount;
        }
        shareHolders_.push_back(make_shared<ShareHolder>(username, credit, shares));
    }
}

string TradeSystem::UserRegistration(string username, int credit){
    if(FindShareHolder(username) != nullptr)
        return  username + " already exists.\n";

    shareHolders_.push_back(make_shared<ShareHolder>(username, credit));
    return username + " registered successfully.\n";
}
shared_ptr<ShareHolder> TradeSystem::FindShareHolder(string username){
    auto it = find_if(shareHolders_.begin(), shareHolders_.end(), [=](auto shareHolder) { 
        return shareHolder->GetName() == username; 
    });
    if (it != shareHolders_.end())
        return *it;
    return nullptr;
}

string TradeSystem::ReportShareHolder(string username){
    shared_ptr<ShareHolder> shareHolderPtr = FindShareHolder(username);
    if(shareHolderPtr == nullptr)
        return  username + " not found.\n";
    return shareHolderPtr->Report(market_);  
}

string TradeSystem::SellShare(Order& sellOrder){

    shared_ptr<ShareHolder> seller = FindShareHolder(sellOrder.username);
    shared_ptr<Company> company = FindCompany(sellOrder.companyName);

    if(company == nullptr)
        return sellOrder.companyName + " not Found.\n";
    if(seller == nullptr)
        return sellOrder.username + " not found.\n";
    if(company->HasPendingOrderFrom(sellOrder.username, Order::Type::BUY))
        return sellOrder.username + " already has a buy order queued for " + sellOrder.companyName + ".\n";
    if(!seller->HasEnoughShares(sellOrder.shareCount, sellOrder.companyName))
        return "Insufficient free shares.\n";

    sellOrder.id = OrderIdGenerator::generateId();
    seller->LockShares(sellOrder.companyName, sellOrder.shareCount);
    auto buyOrder = company->SellShare(sellOrder);

    if (buyOrder.has_value()){
        ExecuteTrade(*buyOrder, sellOrder, sellOrder.companyName);
        return "Order " + to_string(sellOrder.id)
        + " matched with order " + to_string(buyOrder->id) + ".\n";
    }
    return "Order " + to_string(sellOrder.id) + " queued.\n";
}

shared_ptr<Company> TradeSystem::FindCompany(string name){
    auto it = find_if(companies_.begin(), companies_.end(), [=](const auto& company)
        {return company->GetName() == name;});
    if(it == companies_.end())
        return nullptr;
    return *it;
}

void TradeSystem::ExecuteTrade(const Order& buyOrder, const Order& sellOrder, string companyName){
    shared_ptr<ShareHolder> buyer = FindShareHolder(buyOrder.username);
    shared_ptr<ShareHolder> seller = FindShareHolder(sellOrder.username);
    ProcessTradeHoldings(buyer, seller, sellOrder);
    SetLastTradedPrice(companyName, sellOrder.price);
}

void TradeSystem::ProcessTradeHoldings(shared_ptr<ShareHolder>& buyer, shared_ptr<ShareHolder>& seller, const Order& order){
    seller->RemoveLockedShares(order.companyName);
    buyer->AddFreeShare(order.companyName, order.shareCount);
    seller->AddFreeCredit(order.GetTotalValue());
    buyer->RemoveLockedCredit(order.GetTotalValue());
}

void TradeSystem::SetLastTradedPrice(string companyName, int price){
    market_.SetLastTradePrice(price, companyName);
}

string TradeSystem::BuyShare(Order& buyOrder){

    shared_ptr<ShareHolder> buyer = FindShareHolder(buyOrder.username);
    shared_ptr<Company> company = FindCompany(buyOrder.companyName);

    if(company == nullptr)
        return buyOrder.companyName + " not Found.\n";
    if(buyer == nullptr)
        return buyOrder.username + " not found.\n";
    if(company->HasPendingOrderFrom(buyOrder.username, Order::Type::SELL))
        return buyOrder.username + " already has a sell order queued for " + buyOrder.companyName + ".\n";
    if(!buyer->HasEnoughCredit(buyOrder.GetTotalValue()))
        return "Insufficient free credit.\n";


    buyOrder.id = OrderIdGenerator::generateId();
    buyer->LockCredit(buyOrder.GetTotalValue());
    auto sellOrder = company->BuyShare(buyOrder);

    if (sellOrder.has_value()){
        ExecuteTrade(buyOrder, *sellOrder, buyOrder.companyName);
        return "Order " + to_string(buyOrder.id) + " matched with order "
        + to_string(sellOrder->id) + ".\n";
    }
    return "Order " + to_string(buyOrder.id) + " queued.\n";
}

string TradeSystem::ReportCompany(string companyName){
    shared_ptr<Company> company = FindCompany(companyName);
    if(company == nullptr)
        return companyName + " not found.\n";
    return company->Report(market_.GetPrice(companyName));
}

string TradeSystem::CancelOrder(int id){
    for(const auto& company: companies_){
        auto canceledOrder = company->CancelOrder(id);
        if(canceledOrder.has_value()){
            UpdateHolderAfterCancelation(*canceledOrder);
            return "Canceled order " + to_string(id) + ".\n";
        }
    }
    return "Order " + to_string(id) + " not found.\n";
}

void TradeSystem::UpdateHolderAfterCancelation(const Order& canceledOrder){
    if(canceledOrder.type == Order::Type::BUY){
        shared_ptr<ShareHolder> buyer = FindShareHolder(canceledOrder.username);
        buyer->FreeCredit(canceledOrder.GetTotalValue());
        return;
    }
    if(canceledOrder.type == Order::Type::SELL){
        shared_ptr<ShareHolder> seller = FindShareHolder(canceledOrder.username);
        seller->FreeShares(canceledOrder.companyName, canceledOrder.shareCount);
        return;
    }
}