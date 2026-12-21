#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

#include "Market.hpp"

int Market::GetPrice(string CompanyName) const{
    return prices_.at(CompanyName);
}

void Market::SetLastTradePrice(int price, string CompanyName){
    prices_[CompanyName] = price;
}

void Market::SetPrice(string name, int price){
    prices_[name] = price;
}
