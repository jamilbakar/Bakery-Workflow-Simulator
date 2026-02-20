#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

#include "Order.h"
#include "Bakery.h"

int main(int argc, char* argv[]) {

    //Checks for the correct number of command line arguments
    if (argc != 3) {
        std::cerr << "Incorrect number of command line arguments.\n";
        return 1;
    }

    std::ifstream inFile;
    std::ofstream outFile;

    //try and catch for input file
    try {
        inFile.open(argv[1]);
        if (!inFile.is_open()) { 
            throw std::runtime_error("Could not open input file");
        }
    } catch (...) {
        std::cerr << "Failed to open input file.\n";
        return 1;
    }

        //try and catch for output file
    try {
        outFile.open(argv[2]);
        if (!outFile.is_open()) {
            throw std::runtime_error("Could not open Output file");
        }
    } catch (...) {
        std::cerr << "Failed to open output file.\n";
        inFile.close();
        return 1;
    }

    // Duration for when the bakery is open from first line
    int openMinutes = 0;
    inFile >> openMinutes;
    inFile.ignore(); //ignores/removes the newline "/n" character

    Bakery bakery(openMinutes);

    std::string line;
    
    //read each order line from the input file.
    while (std::getline(inFile, line)) {

        std::stringstream ss(line);
        std::string customer, item, priceStr;

        // Extracts and separates the customer, item, and price fields using ':'
        std::getline(ss, customer, ':');
        std::getline(ss, item, ':');
        std::getline(ss, priceStr);

        double price = std::stod(priceStr);

        Order order(customer, item, price);


        // Outputs each step 
        int Time = bakery.currentTime;
        outFile << Time << " | " 
                << bakery.chargeCustomer(order) << "\n";

        Time = bakery.currentTime;
        outFile << Time << " | " 
                << bakery.prepareOrder(order) << "\n";

        Time = bakery.currentTime;
        outFile << Time << " | " 
                << bakery.callForCustomer(order) << "\n";

               
        //For when the bakery reaches or passes closing time after completing an order
        if (bakery.currentTime >= bakery.closeTime) {
            outFile << "Sorry, the Bakery is now closed.\n";
            break;
        }
    }

    //close files
    inFile.close();
    outFile.close();

    return 0;
}
