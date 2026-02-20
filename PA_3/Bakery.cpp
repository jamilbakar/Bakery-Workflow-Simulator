#include "Bakery.h"
#include <sstream>
#include <iomanip>

//initialize bakery time
Bakery::Bakery(int openDuration) {
    currentTime = 0;
    closeTime = openDuration;
}

//Charges the customer with tax and tip
//always takes 5 minutes
std::string Bakery::chargeCustomer(const Order& o) {
    double total = o.getPrice() * 1.075 * 1.15;

    //formats output string
    std::ostringstream out;
    out << "Charging " << o.getCustomer() << " $"
        << std::fixed << std::setprecision(2) << total
        << " for: " << o.getItem();
        
        //Charging takes 5 minutes
    currentTime += 5;
    return out.str();
    
}

std::string Bakery::prepareOrder(const Order& o) {
    std::ostringstream out;
    out << "An employee has started preparing: " << o.getItem();

    //Preparing takes as many minutes as characters of the item name
    currentTime += o.getItem().size();
    return out.str();
}

std::string Bakery::callForCustomer(const Order& o) {
    std::ostringstream out;
    out << "Order for " << o.getCustomer() << " is ready!";

    //Calling takes as many minutes as characters of the customer's name
    currentTime += o.getCustomer().size();
    return out.str();
}

//bakery is only open if the current time hasnt reached closing time
bool Bakery::isOpen() const {
    return currentTime < closeTime;
}
