#ifndef __COMPANY_HPP__
#define __COMPANY_HPP__
#include <iostream>
#include <memory>
#include <vector>

#include "OrderBook.hpp"


using namespace std;

class Company{
    public:

    Company(string name): name_(name){}
    string GetName() const;
    optional<Order> SellShare(const Order& order);
    optional<Order> BuyShare(const Order& order);
    string Report(int currentPrice) const;
    optional<Order> CancelOrder(int id);
    bool HasPendingOrderFrom(string username, Order::Type type) const;

    private:

    OrderBook orderBook;
    string name_;
};
#endif