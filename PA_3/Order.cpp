#include "Order.h"

//Stores the provided values
Order::Order(const std::string& c, const std::string& i, double p)
    : customer(c), item(i), price(p) {}

std::string Order::getCustomer() const { return customer; }
std::string Order::getItem() const { return item; }
double Order::getPrice() const { return price; }
