#include "membership.h"

NotImplementedException::NotImplementedException(const std::string& msg) 
    : std::logic_error(msg) {}

Membership::Membership(string name, double price) : ownerName(name), price(price) {}

string Membership::getOwnerName() const { 
    return ownerName; 
}

double Membership::getPrice() const { 
    return price; 
}

bool Membership::operator<(const Membership& other) const {
    return this->ownerName < other.ownerName;
}

bool Membership::operator>=(const Membership& other) const {
    return this->price >= other.price;
}

PoolMembership::PoolMembership(string name, double price) : Membership(name, price) {}

GymMembership::GymMembership(string name, double price) : Membership(name, price) {}

VipMembership::VipMembership(string name, double price) : Membership(name, price) {}

Membership* VipMembership::clone() const {
    return new VipMembership(*this);
}

string VipMembership::getAccessDescription() const {
    throw NotImplementedException("VIP access description not implemented yet");
}