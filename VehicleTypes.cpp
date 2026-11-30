#include "VehicleTypes.hpp"

Bike::Bike(const std::string& licensePlate) : Vehicle(licensePlate, 20.0, 8.0) {}
std::string Bike::getType() const { return "Bike"; }

Sedan::Sedan(const std::string& licensePlate) : Vehicle(licensePlate, 40.0, 14.0) {}
std::string Sedan::getType() const { return "Sedan"; }

SUV::SUV(const std::string& licensePlate) : Vehicle(licensePlate, 70.0, 20.0) {}
std::string SUV::getType() const { return "SUV"; }
