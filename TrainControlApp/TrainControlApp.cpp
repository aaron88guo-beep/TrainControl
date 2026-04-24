// TrainControlApp.cpp - entry point

#include "TrainControlSystem.h"
#include "PassengerUI.h"
#include "StaffUI.h"
#include "Utils.h"
#include <iostream>

int main() {
    TrainControlSystem sys;
    sys.seedData();

    PassengerUI passengerUI(sys);
    StaffUI     staffUI(sys);

    while (true) {
        std::cout << "\n";
        printHeader("RAILWAY TRAIN CONTROL SYSTEM");
        std::cout << "  1. Passenger Interface\n"
                  << "  2. Staff Interface\n"
                  << "  0. Exit\n";
        printSeparator();

        switch (readInt("  Select: ")) {
            case 1: passengerUI.show(); break;
            case 2: staffUI.show();     break;
            case 0:
                std::cout << "  Goodbye!\n";
                return 0;
            default:
                std::cout << "  Invalid option.\n";
                pressEnterToContinue();
                break;
        }
    }
}
