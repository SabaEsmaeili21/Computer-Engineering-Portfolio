#ifndef MARKET_HPP
#define MARKET_HPP

#include <string>
#include <unordered_map>

using namespace std;

class Market {
public:
    Market() = default;
    void SetLastTradePrice(int price, string CompanyName);
    int GetPrice(string companyName) const;
    void SetPrice(string name, int price);

private:
    unordered_map<string, int> prices_;
};

#endif