#include "Location.hpp"

#include <cmath>

Location::Location(double x, double y) : x_(x), y_(y) {}

double Location::distanceTo(const Location& other) const {
    double dx = x_ - other.x_;
    double dy = y_ - other.y_;
    return std::sqrt(dx * dx + dy * dy);
}

double Location::getX() const { return x_; }
double Location::getY() const { return y_; }
