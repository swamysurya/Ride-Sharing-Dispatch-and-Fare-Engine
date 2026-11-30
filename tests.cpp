#include <cassert>
#include <cmath>
#include <iostream>

#include "Driver.hpp"
#include "Location.hpp"
#include "Rider.hpp"
#include "VehicleTypes.hpp"

namespace {

bool approxEqual(double a, double b) {
    return std::abs(a - b) < 1e-9;
}

void testRider() {
    Rider invalidRider("Test", -100.0);
    assert(approxEqual(invalidRider.getWalletBalance(), 0.0));

    Rider rider("Aarav", 500.0);
    rider.addFunds(-50.0);
    assert(approxEqual(rider.getWalletBalance(), 500.0));

    rider.addFunds(200.0);
    assert(approxEqual(rider.getWalletBalance(), 700.0));

    assert(!rider.payFare(0.0));
    assert(!rider.payFare(800.0));
    assert(rider.payFare(250.0));
    assert(approxEqual(rider.getWalletBalance(), 450.0));
}

void testLocation() {
    Location origin;
    Location target(3.0, 4.0);
    assert(approxEqual(origin.distanceTo(target), 5.0));
    assert(approxEqual(target.distanceTo(origin), 5.0));
}

void testDriver() {
    Driver driver("Vikram", Location(1.0, 2.0));
    assert(driver.getName() == "Vikram");
    assert(driver.isAvailable());
    assert(approxEqual(driver.getLocation().distanceTo(Location(1.0, 6.0)), 4.0));

    driver.setAvailable(false);
    driver.updateLocation(Location(5.0, 5.0));
    assert(!driver.isAvailable());
    assert(approxEqual(driver.getLocation().getX(), 5.0));
}

void testVehicles() {
    Bike bike("KA-01-B-101");
    Sedan sedan("KA-01-S-202");
    SUV suv("KA-01-X-303");

    // Verify virtual dispatch through base Vehicle* pointers
    const Vehicle* vehicles[] = {&bike, &sedan, &suv};
    assert(vehicles[0]->getType() == "Bike");
    assert(vehicles[1]->getType() == "Sedan");
    assert(vehicles[2]->getType() == "SUV");

    assert(approxEqual(bike.calculateFare(10.0), 100.0));
    assert(approxEqual(sedan.calculateFare(10.0), 180.0));
    assert(approxEqual(suv.calculateFare(10.0), 270.0));
    assert(approxEqual(bike.calculateFare(-5.0), 20.0));
}

} // namespace

int main() {
    testRider();
    testLocation();
    testDriver();
    testVehicles();

    std::cout << "All unit tests passed!\n";
    return 0;
}
