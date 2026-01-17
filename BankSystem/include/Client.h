#pragma once
#include <string>
#include "Address.h"
#include "Date.h"

class Client {
protected:
    int id_;
    std::string firstName_;
    std::string lastName_;
    Address address_;
    Date registrationDate_;

    static int clientCounter_;

public:
    Client();
    Client(std::string firstName, std::string lastName, Address address, Date regDate);
    virtual ~Client() = default;

    int getId() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    Address getAddress() const;
    Date getRegistrationDate() const;

    void setFirstName(const std::string& v);
    void setLastName(const std::string& v);
    void setAddress(const Address& v);

    virtual void printInfo() const;
    virtual std::string getTypeName() const;

    static int getClientCounter();
};