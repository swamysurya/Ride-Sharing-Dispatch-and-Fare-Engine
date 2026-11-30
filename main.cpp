#include <iostream>

#include "Driver.hpp"
#include "Location.hpp"
#include "Rider.hpp"
#include "VehicleTypes.hpp"

int main() {
    Rider rider("Aarav", 500.0);
    Driver driver("Vikram", Location(2.0, 3.0));
    Bike bike("KA-01-B-101");
    Sedan sedan("KA-01-S-202");
    SUV suv("KA-01-X-303");
    int choice = 0;

    while (true) {
        std::cout << "\n=== Ride-Sharing Dispatch Engine ===\n"
                  << "1. Check Wallet\n"
                  << "2. Add Funds\n"
                  << "3. Estimate Trip Distance\n"
                  << "4. Check Driver Distance\n"
                  << "5. Estimate Fare by Vehicle\n"
                  << "6. Exit\n"
                  << "Choose: ";

        if (!(std::cin >> choice) || choice == 6) {
            break;
        }

        if (choice == 1) {
            std::cout << rider.getName() << " Balance: " << rider.getWalletBalance() << '\n';
        } else if (choice == 2) {
            double amount = 0.0;
            std::cout << "Amount to add: ";
            // std::cin >> amount -> it can fail if user enters a string or special character
            // if it fails then if condition will be false and it will skip the code inside if block
            if (std::cin >> amount) {
                rider.addFunds(amount);
                std::cout << "Updated Balance: " << rider.getWalletBalance() << '\n';
            }
        } else if (choice == 3) {
            double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0;
            std::cout << "Pickup (x y): ";
            std::cin >> x1 >> y1;
            std::cout << "Dropoff (x y): ";
            if (std::cin >> x2 >> y2) {
                Location pickup(x1, y1);
                Location dropoff(x2, y2);
                std::cout << "Distance: " << pickup.distanceTo(dropoff) << " km\n";
            }
        } else if (choice == 4) {
            double x = 0.0, y = 0.0;
            std::cout << "Your pickup (x y): ";
            if (std::cin >> x >> y) {
                Location pickup(x, y);
                std::cout << driver.getName() << " is "
                          << driver.getLocation().distanceTo(pickup)
                          << " km away (" << (driver.isAvailable() ? "Available" : "Busy") << ")\n";
            }
        } else if (choice == 5) {
            double km = 0.0;
            std::cout << "Distance (km): ";
            if (std::cin >> km) {
                std::cout << bike.getType() << " (" << bike.getLicensePlate() << "): " << bike.calculateFare(km) << '\n';
                std::cout << sedan.getType() << " (" << sedan.getLicensePlate() << "): " << sedan.calculateFare(km) << '\n';
                std::cout << suv.getType() << " (" << suv.getLicensePlate() << "): " << suv.calculateFare(km) << '\n';
            }
        } else {
            std::cout << "Invalid option.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}

