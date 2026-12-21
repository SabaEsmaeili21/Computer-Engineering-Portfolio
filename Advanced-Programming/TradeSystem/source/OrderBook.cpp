#include <iostream>
#include <optional>
#include <vector>
#include <algorithm>

#include "OrderBook.hpp"
using namespace std;


optional<Order> OrderBook::SellShare(const Order& order){

    for (auto it = buyQueue.begin(); it != buyQueue.end(); ++it)
    {
       if (CanMatch(it->second, order))
        {
            Order matchedOrder = it->second;
            buyQueue.erase(it);
            return matchedOrder;
        }
    }
    sellQueue[order.id] = order;
    return nullopt;
}

optional<Order> OrderBook::BuyShare(const Order& order){

    for (auto it = sellQueue.begin(); it != sellQueue.end(); ++it)
    {
       if (CanMatch(order, it->second))
        {
            Order matchedOrder = it->second;
            sellQueue.erase(it);
            return matchedOrder;
        }
    }
    buyQueue[order.id] = order;
    return nullopt;
}

bool OrderBook::CanMatch(const Order& buyOrder, const Order& sellOrder)const{

    if (buyOrder.companyName != sellOrder.companyName || buyOrder.price != sellOrder.price || buyOrder.shareCount != sellOrder.shareCount)
        return false;              
    return true;
}

string OrderBook::GetSellQueue()const{

    if(sellQueue.empty())
        return "(empty)\n";
        
    vector<pair<int, Order>> ordersByPrice(sellQueue.begin(), sellQueue.end());
    SortSellQueue(ordersByPrice);

    int i = 1;
    string message;
    for(const auto& [id, order] : ordersByPrice){
        message += to_string(i) + ". Shares: " + to_string(order.shareCount) 
        + " - Price: $" + to_string(order.price) + " - ID: " + to_string(id) + "\n";
        i++;
    }
    return message;
}

void OrderBook::SortSellQueue(vector<pair<int, Order>>& ordersByPrice) const{
    sort(ordersByPrice.begin(), ordersByPrice.end(),  [](const auto& a, const auto& b) {
        if (a.second.price == b.second.price)
            return a.first < b.first;   // lower id first

        return a.second.price < b.second.price; // lower price first
    });
}

string OrderBook::GetBuyQueue() const{

    if(buyQueue.empty())
        return "(empty)\n";

    vector<pair<int, Order>> ordersByPrice(buyQueue.begin(), buyQueue.end());
    SortBuyQueue(ordersByPrice);

    int i = 1;
    string message;
    for(const auto& [id, order] : ordersByPrice){
        message += to_string(i) + ". Shares: " + to_string(order.shareCount) 
        + " - Price: $" + to_string(order.price) + " - ID: " + to_string(id) + "\n";
        i++;
    }
    return message;
}

void OrderBook::SortBuyQueue(vector<pair<int, Order>>& ordersByPrice) const{
    sort(ordersByPrice.begin(), ordersByPrice.end(),  [](const auto& a, const auto& b) {
        if (a.second.price == b.second.price)
            return a.first < b.first;   // lower id first

        return a.second.price > b.second.price; // upper price first
    });
}

optional<Order> OrderBook::CancelOrder(int id){
    Order canceledOrder;
    if (buyQueue.find(id) != buyQueue.end()) {
        canceledOrder = buyQueue[id];
        buyQueue.erase(id);
        return canceledOrder;
    }
    if (sellQueue.find(id) != sellQueue.end()) {
        canceledOrder = sellQueue[id];
        sellQueue.erase(id);
        return canceledOrder;
    }
    return nullopt;
}

bool OrderBook::HasPendingOrderFrom(string username, Order::Type type)const{
    if(type == Order::Type::BUY){
        for(const auto& [id, order] : buyQueue){
            if(order.username == username)
                return true;
        }
        return false;
    }
    if(type == Order::Type::SELL){
        for(const auto& [id, order] : sellQueue){
            if(order.username == username)
                return true;
        }
        return false;
    }
    return false;
}

