#ifndef __ORDERIDGENERATOR_HPP__
#define __ORDERBOOK__ORDERIDGENERATOR_HPP__

#include <iostream>
using namespace std;

class OrderIdGenerator{
    public:
    static int generateId(); //You don’t want to create an object just to generate an ID thats why it should be static
    private:
    static int largestId;
};
#endif