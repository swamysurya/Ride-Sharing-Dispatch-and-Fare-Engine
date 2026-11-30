#include "Vehicle.hpp"

Vehicle::Vehicle(const std::string& licensePlate, double baseFare, double perKmRate)
    : licensePlate_(licensePlate),
      baseFare_(baseFare >= 0.0 ? baseFare : 0.0),
      perKmRate_(perKmRate >= 0.0 ? perKmRate : 0.0) {}

double Vehicle::calculateFare(double distanceKm) const {
    if (distanceKm <= 0.0) return baseFare_;
    return baseFare_ + (distanceKm * perKmRate_);
}

const std::string& Vehicle::getLicensePlate() const { return licensePlate_; }

std::string Vehicle::getType() const { return "Vehicle"; }
