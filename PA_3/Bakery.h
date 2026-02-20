#ifndef BAKERY_H
#define BAKERY_H

#include <string>
#include "Order.h"


//Takes care of time tracking and processing each iteration for an order.
class Bakery {
public:
    Bakery(int openDuration);
    std::string chargeCustomer(const Order& o);
    std::string prepareOrder(const Order& o);
    std::string callForCustomer(const Order& o);

    //bakery is only open when current time is less than close time
    bool isOpen() const;

    int currentTime;
    int closeTime;
};

#endif
