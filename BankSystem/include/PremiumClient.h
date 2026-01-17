#pragma once
#include "Client.h"

class PremiumClient : public Client {
private:
    int premiumLevel_{1};       // например: 1..5
    double discountPercent_{0};  // например: 5.0

public:
    PremiumClient();
    PremiumClient(std::string firstName, std::string lastName, Address address, Date regDate,
                  int premiumLevel, double discountPercent);

    int getPremiumLevel() const;
    double getDiscountPercent() const;

    void setPremiumLevel(int v);
    void setDiscountPercent(double v);

    void printInfo() const override;
    std::string getTypeName() const override;
};