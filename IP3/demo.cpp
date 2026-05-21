#include <iostream>
#include <algorithm>
#include "MembershipContainer.h"

using namespace std;

int main() {
    MembershipContainer container;

    container += new GymMembership("Tomas",   80.0);
    container += new PoolMembership("Anna",   50.0);
    container += new GymMembership("Lukas",   80.0);
    container += new PoolMembership("Marta",  50.0);
    container += new GymMembership("Brigita", 80.0);

    cout << "Access descriptions" << endl;
    // polymorphism
    container.printAllDescriptions();
    cout << endl;

    cout << "Trainer info (dynamic_cast)" << endl;
    for (auto it = container.begin(); it != container.end(); ++it) {
        //dynamic cast
        GymMembership* gym = dynamic_cast<GymMembership*>(*it);
        if (gym) {
            cout << gym->getOwnerName() << " - " << gym->getTrainerName() << endl;
        }
    }
    cout << endl;

    StudentDiscount studentPricing;
    // strategy
    container.setStrategy(&studentPricing);
    cout << "Total price with student discount" << endl;
    cout << "Total: " << container.getTotalPrice() << " EUR" << endl << endl;

    StandardPricing standardPricing;
    container.setStrategy(&standardPricing);
    cout << "Total price with standard pricing" << endl;
    cout << "Total: " << container.getTotalPrice() << " EUR" << endl << endl;

    SeniorDiscount seniorPricing;
    container.setStrategy(&seniorPricing);
    cout << "Total price with senior discount " << endl;
    cout << "Total: " << container.getTotalPrice() << " EUR" << endl << endl;
    // deep copy
    MembershipContainer containerCopy = container.copy();
    !container;  
    cout << "After deleting original, copy still works" << endl;
    containerCopy.printAllDescriptions();
    cout << endl;

    cout << "Iterator " << endl;
    // iterator
    for_each(containerCopy.begin(), containerCopy.end(), [](Membership* m) {
        cout << m->getOwnerName() << " (" << m->getPrice() << " EUR)" << endl;
    });
    cout << endl;

    // Sort alphabetically using the iterator-based sort()
    containerCopy.sort();
    cout << "Sorted alphabetically" << endl;
    for (auto it = containerCopy.begin(); it != containerCopy.end(); ++it) {
        cout << (*it)->getOwnerName() << endl;
    }
    cout << endl;


    // callback: find all gym members
    auto gymMembers = containerCopy.filter([](Membership* m) {
        return dynamic_cast<GymMembership*>(m) != nullptr;
    });
    cout << "Callback: gym members only" << endl;
    for (auto m : gymMembers) {
        cout << m->getOwnerName() << endl;
    }
    cout << endl;

    // callback: find members whose price > 60
    auto expensiveMembers = containerCopy.filter([](Membership* m) {
        return m->getPrice() > 60.0;
    });
    cout << "Callback: members with price > 60 EUR " << endl;
    for (auto m : expensiveMembers) {
        cout << m->getOwnerName() << " - " << m->getPrice() << " EUR" << endl;
    }
    cout << endl;

    GymMembership* singleMember = new GymMembership("Test", 100.0);
    containerCopy.setStrategy(&standardPricing);
    cout << "operator> " << endl;
    cout << "Container total > single 100 EUR membership? " << (containerCopy > singleMember ? "yes" : "no") << endl;
    delete singleMember;

    !containerCopy;

    return 0;
}