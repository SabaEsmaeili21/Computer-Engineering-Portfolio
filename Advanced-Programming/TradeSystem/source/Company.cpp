#include <iostream>
#include <optional>

#include "Company.hpp"
using namespace std;

string Company::GetName()const{
    return name_;
}

optional<Order> Company::SellShare(const Order& order){
    return orderBook.SellShare(order);
}

optional<Order> Company::BuyShare(const Order& order){
    return orderBook.BuyShare(order);
}

string Company::Report(int currentPrice) const{
    return name_ + " report\n"
    + "Current price: $" + to_string(currentPrice)
    + "\nsell queue:\n"
    + orderBook.GetSellQueue()
    + "buy queue:\n"
    + orderBook.GetBuyQueue();
}

optional<Order> Company::CancelOrder(int id){
    return orderBook.CancelOrder(id);
}

bool Company::HasPendingOrderFrom(string username, Order::Type type) const{
    return orderBook.HasPendingOrderFrom(username, type);
}

