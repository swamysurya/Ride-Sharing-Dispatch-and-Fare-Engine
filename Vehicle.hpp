#pragma once

#include <string>

class Vehicle {
private:
    std::string licensePlate_;
    double baseFare_;
    double perKmRate_;

public:
    Vehicle(const std::string& licensePlate, double baseFare, double perKmRate);
    virtual ~Vehicle() = default;

    double calculateFare(double distanceKm) const;
    const std::string& getLicensePlate() const;
    virtual std::string getType() const;
};
