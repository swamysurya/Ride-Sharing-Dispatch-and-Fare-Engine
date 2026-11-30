#include "Rider.hpp"

Rider::Rider(const std::string& name, double initialBalance)
    : name_(name), walletBalance_(initialBalance >= 0.0 ? initialBalance : 0.0) {}

void Rider::addFunds(double amount) {
    if (amount <= 0.0) return;
    walletBalance_ += amount;
}

bool Rider::payFare(double fare) {
    if (fare <= 0.0 || fare > walletBalance_) {
        return false;
    }
    walletBalance_ -= fare;
    return true;
}

const std::string& Rider::getName() const { return name_; }
double Rider::getWalletBalance() const { return walletBalance_; }
