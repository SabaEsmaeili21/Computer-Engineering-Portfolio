#include "OrderIdGenerator.hpp"

int OrderIdGenerator::largestId = 1;

int OrderIdGenerator::generateId()
{
    return largestId++;
}