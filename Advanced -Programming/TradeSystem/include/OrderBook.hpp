#ifndef __ORDERBOOK_HPP__
#define __ORDERBOOK_HPP__

#include <vector>
#include <iostream>
#include <memory>
#include <optional>

#include "Order.hpp"

using namespace std;

class OrderBook{
    public:

    optional<Order> SellShare(const Order& order);
    optional<Order> BuyShare(const Order& order);
    bool CanMatch(const Order& buyOrder, const Order& sellOrder) const;
    string GetSellQueue() const;
    string GetBuyQueue() const;
    optional<Order> CancelOrder(int id);
    bool HasPendingOrderFrom(string username, Order::Type type) const;

    private:

    void SortSellQueue(vector<pair<int, Order>>& ordersByPrice)const;
    void SortBuyQueue(vector<pair<int, Order>>& ordersByPrice)const;

    map<int, Order> sellQueue; //map saves orderIds and orders
    map<int, Order> buyQueue;
    
};
#endif