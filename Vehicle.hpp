#pragma once

#include <string>

class Vehicle {
private:
    std::string licensePlate_;
    // in simple terms base fare me minimum amount of money the customer has to pay for the ride, say customer covers just 1 km then he has to pay baseFare_. if he covers more th that distance then the fare will be baseFare_+perKmRate_*distace Km 
    double baseFare_;
    double perKmRate_;

public:
    Vehicle(const std::string& licensePlate, double baseFare, double perKmRate);
    virtual ~Vehicle() = default;

    double calculateFare(double distanceKm) const;
    const std::string& getLicensePlate() const;
    virtual std::string getType() const;
};
