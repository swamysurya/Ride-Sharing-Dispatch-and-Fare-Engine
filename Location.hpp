#pragma once

class Location {
private:
    double x_;
    double y_;

public:
    Location(double x = 0.0, double y = 0.0);

    double distanceTo(const Location& other) const;

    double getX() const;
    double getY() const;
};
