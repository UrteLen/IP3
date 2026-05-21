#ifndef MEMBERSHIP_H
#define MEMBERSHIP_H

#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class NotImplementedException : public std::logic_error {
public:
    NotImplementedException(const std::string& msg);
};

class Membership {
protected:
    string ownerName;
    double price;
public:
    Membership(string name, double price);
    virtual ~Membership() = default;

    virtual Membership* clone() const = 0;
    virtual string getAccessDescription() const = 0;

    bool operator<(const Membership& other) const;
    bool operator>=(const Membership& other) const;

    string getOwnerName() const;
    double getPrice() const;
};

class PoolMembership : public Membership {
public:
    PoolMembership(string name, double price);
    Membership* clone() const override;
    string getAccessDescription() const override;
};

class GymMembership : public Membership {
public:
    GymMembership(string name, double price);
    Membership* clone() const override;
    string getAccessDescription() const override;
    string getTrainerName() const;
};

class VipMembership : public Membership {
public:
    VipMembership(string name, double price);
    Membership* clone() const override;
    string getAccessDescription() const override;
};

#endif