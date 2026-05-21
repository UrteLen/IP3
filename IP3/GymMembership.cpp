#include "membership.h"

Membership* GymMembership::clone() const {
    return new GymMembership(*this);
}

string GymMembership::getAccessDescription() const {
    return "Gym Membership: Access granted to gym area.";
}

string GymMembership::getTrainerName() const {
    return "Personal Trainer: Arnold";
}