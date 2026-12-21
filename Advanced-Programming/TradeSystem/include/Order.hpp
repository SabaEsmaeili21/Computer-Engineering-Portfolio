#ifndef __ORDER_HPP__
#define __ORDER_HPP__

#include <iostream>
#include <map>
using namespace std;

struct Order {
    int id;
    string username;
    int shareCount;
    string companyName;
    int price;
    enum class Type { BUY, SELL } type;
    double GetTotalValue() const {
        return shareCount * price;}
};

#endif