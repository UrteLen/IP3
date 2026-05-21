#include "membership.h"

Membership* PoolMembership::clone() const {
    return new PoolMembership(*this);
}

string PoolMembership::getAccessDescription() const {
    return "Pool Membership: Access granted to pool area.";
}