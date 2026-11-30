#include "Driver.hpp"

Driver::Driver(const std::string& name, const Location& startLocation)
    : name_(name), location_(startLocation), isAvailable_(true) {}

void Driver::setAvailable(bool available) { isAvailable_ = available; }

void Driver::updateLocation(const Location& newLocation) {
    location_ = newLocation;
}

const std::string& Driver::getName() const { return name_; }
const Location& Driver::getLocation() const { return location_; }
bool Driver::isAvailable() const { return isAvailable_; }
