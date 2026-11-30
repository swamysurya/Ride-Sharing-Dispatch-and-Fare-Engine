// pragma once is used to prevent the header file from being included more than once
#pragma once

#include <string>

class Rider {
private:
    std::string name_; // varible name have _ to differntiate from method name
    double walletBalance_;

public:
    Rider(const std::string& name, double initialBalance);

    void addFunds(double amount);
    bool payFare(double fare);

    // Left const (const std::string&): returns a read-only reference (no copy, caller cannot edit name_).
    // Right const (() const): read-only method—promises not to modify any member of Rider.
    const std::string& getName() const;

    // Returns double by value (a cheap copy), so left const is not needed.
    // Right const (() const): still keep this so const Rider& ("look, don't touch") callers can read the balance.
    double getWalletBalance() const;
};
