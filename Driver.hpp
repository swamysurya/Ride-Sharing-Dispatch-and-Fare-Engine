#pragma once

#include <string>

#include "Location.hpp"

class Driver {
private:
    std::string name_;
    Location location_;
    bool isAvailable_;

public:
    Driver(const std::string& name, const Location& startLocation);

    void setAvailable(bool available);
    void updateLocation(const Location& newLocation);

    const std::string& getName() const;
    const Location& getLocation() const;
    bool isAvailable() const;
};
