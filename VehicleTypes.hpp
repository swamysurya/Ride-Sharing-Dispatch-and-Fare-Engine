#pragma once

#include <string>

#include "Vehicle.hpp"

class Bike : public Vehicle {
public:
    explicit Bike(const std::string& licensePlate);
    std::string getType() const override;
};

class Sedan : public Vehicle {
public:
    explicit Sedan(const std::string& licensePlate);
    std::string getType() const override;
};

class SUV : public Vehicle {
public:
    explicit SUV(const std::string& licensePlate);
    std::string getType() const override;
};
