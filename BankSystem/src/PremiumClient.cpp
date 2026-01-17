#include "PremiumClient.h"
#include <iostream>
#include <utility>

PremiumClient::PremiumClient() : Client() {}

PremiumClient::PremiumClient(std::string firstName, std::string lastName, Address address, Date regDate,
                             int premiumLevel, double discountPercent)
    : Client(std::move(firstName), std::move(lastName), std::move(address), regDate),
      premiumLevel_(premiumLevel), discountPercent_(discountPercent) {}

int PremiumClient::getPremiumLevel() const { return premiumLevel_; }
double PremiumClient::getDiscountPercent() const { return discountPercent_; }

void PremiumClient::setPremiumLevel(int v) { premiumLevel_ = v; }
void PremiumClient::setDiscountPercent(double v) { discountPercent_ = v; }

void PremiumClient::printInfo() const {
    Client::printInfo();
    std::cout << "  Premium level: " << premiumLevel_ << "\n";
    std::cout << "  Discount: " << discountPercent_ << "%\n";
}

std::string PremiumClient::getTypeName() const {
    return "Premium";
}