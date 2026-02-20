#ifndef ORDER_H
#define ORDER_H

#include <string>


// For a single Bakery Order
class Order {
public:
    Order(const std::string& customer, const std::string& item, double price);
    std::string getCustomer() const;
    std::string getItem() const;
    double getPrice() const;

private:
    std::string customer;
    std::string item;
    double price;
};

#endif
