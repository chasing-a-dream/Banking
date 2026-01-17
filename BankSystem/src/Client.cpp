#include "Client.h"
#include <iostream>

int Client::clientCounter_ = 0;

Client::Client()
    : id_(++clientCounter_), firstName_(""), lastName_("") {}

Client::Client(std::string firstName, std::string lastName, Address address, Date regDate)
    : id_(++clientCounter_), firstName_(std::move(firstName)), lastName_(std::move(lastName)),
      address_(std::move(address)), registrationDate_(regDate) {}

int Client::getId() const { return id_; }
std::string Client::getFirstName() const { return firstName_; }
std::string Client::getLastName() const { return lastName_; }
Address Client::getAddress() const { return address_; }
Date Client::getRegistrationDate() const { return registrationDate_; }

void Client::setFirstName(const std::string& v) { firstName_ = v; }
void Client::setLastName(const std::string& v) { lastName_ = v; }
void Client::setAddress(const Address& v) { address_ = v; }

void Client::printInfo() const {
    std::cout << "Client #" << id_ << " (" << getTypeName() << ")\n";
    std::cout << "  Name: " << firstName_ << " " << lastName_ << "\n";
    std::cout << "  Address: " << address_.streetHouse << ", " << address_.city
              << ", " << address_.postalCode << ", " << address_.country << "\n";
    std::cout << "  Registered: " << registrationDate_.toString() << "\n";
}

std::string Client::getTypeName() const {
    return "Regular";
}

int Client::getClientCounter() {
    return clientCounter_;
}