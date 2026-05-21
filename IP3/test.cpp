#include <iostream>
#include <cassert>
#include <stdexcept>
#include <functional>
#include "MembershipContainer.h"

using namespace std;

static int testsPassed = 0;
static int testsFailed = 0;


void check(bool condition, const string& label) {
    if (condition) {
        cout << "PASS: " << label << endl;
        ++testsPassed;
    } else {
        cout << "FAIL: " << label << endl;
        ++testsFailed;
    }
}

void check_throws(const string& label, function<void()> expr) {
    bool caught = false;
    try {
        expr(); 
    } catch (const StrategyNotSetException& e) {
        caught = true;
    } catch (...) {
    }
    check(caught, label);
}

void testPoolMembership() {
    cout << "\nPool membership" << endl;
    PoolMembership p("Anna", 50.0);
    check(p.getOwnerName() == "Anna", "Owner name should be Anna");
    check(p.getPrice() == 50.0, "Price should be 50.0");
    check(!p.getAccessDescription().empty(), "Access description should not be empty");
}

void testGymMembership() {
    cout << "\nGym membership" << endl;
    GymMembership g("Tomas", 80.0);
    check(g.getOwnerName() == "Tomas", "Owner name should be Tomas");
    check(g.getTrainerName() == "Personal Trainer: Arnold", "Trainer name check");
}
void testVipMembership() {
    cout << "\nVIP membership (Future expectations)" << endl;
    /*
    VipMembership* v = new VipMembership("Rimas", 500.0);
    check(v->getOwnerName() == "Rimas", "VIP owner check");
    
    check_throws("Should throw NotImplementedException for VIP description", [&]() {
        v->getAccessDescription();
    });
    delete v;
    */
    cout << "SKIP: VipMembership tests (Class not yet implemented)" << endl;
}

void testContainerStrategy() {
    cout << "\nMembership container" << endl;
    MembershipContainer c;
    c += new GymMembership("Lukas", 100.0);

    check_throws("Throws StrategyNotSetException if there's no strategy", [&]() {
        c.getTotalPrice();
    });

    StandardPricing sp;
    c.setStrategy(&sp);
    check(c.getTotalPrice() == 100.0, "Total price with StandardPricing");

    StudentDiscount sd;
    c.setStrategy(&sd);
    check(c.getTotalPrice() == 80.0, "Total price with StudentDiscount(20%)");

    SeniorDiscount ss;
    c.setStrategy(&ss);
    check(c.getTotalPrice() == 50.0, "Total price with SeniorDiscount(50%)");
    
    !c;
}

void testDeepCopy() {
    cout << "\nDeep Copy" << endl;
    MembershipContainer c1;
    c1 += new PoolMembership("Marta", 60.0);
    
    MembershipContainer c2 = c1.copy(); 
    
    StandardPricing sp;
    c2.setStrategy(&sp);
    
    check(c2.getTotalPrice() == 60.0, "Copied container has correct price");
    
    !c1; 
    check(c2.getTotalPrice() == 60.0, "Copied container works after original is cleared");
    !c2;
}

void testIterator() {
    cout << "\nIterator" << endl;
    MembershipContainer c;
    c += new GymMembership("A", 10.0);
    c += new GymMembership("B", 20.0);

    int count = 0;
    for (auto it = c.begin(); it != c.end(); ++it) {
        ++count;
    }
    check(count == 2, "Iterator should visit 2 members");
    !c;
}

int main() {
    testPoolMembership();
    testGymMembership();
    testVipMembership();
    testContainerStrategy();
    testDeepCopy();
    testIterator();

    cout << "\nRESULTS:" << endl;
    cout << "Passed: " << testsPassed << endl;
    cout << "Failed: " << testsFailed << endl;

}