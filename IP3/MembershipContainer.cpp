#include "MembershipContainer.h"
#include <algorithm>

using namespace std;

struct MembershipImpl {
    vector<Membership*> members;
    Pricing* strategy = nullptr;
};

StrategyNotSetException::StrategyNotSetException(const std::string& msg)
    : std::runtime_error(msg) {}

MembershipContainer::MembershipContainer() : impl(make_unique<MembershipImpl>()) {}

MembershipContainer::~MembershipContainer() {
    if (impl) {
        for (auto n : impl->members) {
            delete n;
        }
    }
}

MembershipContainer MembershipContainer::copy() {
    MembershipContainer result;
    result.impl->strategy = impl->strategy;
    for (auto n : impl->members) {
        result.impl->members.push_back(n->clone());
    }
    return result;
}

MembershipContainer::MembershipContainer(MembershipContainer&& other) = default;
MembershipContainer& MembershipContainer::operator=(MembershipContainer&& other) = default;

void MembershipContainer::operator!() {
    for (auto n : impl->members) {
        delete n;
    }
    impl->members.clear();
}

double MembershipContainer::getTotalPrice() {
    if (!impl->strategy) throw StrategyNotSetException("Strategy is not set");
    double total = 0;
    for (auto n : impl->members) {
        total += impl->strategy->calculate(n->getPrice());
    }
    return total;
}

void MembershipContainer::setStrategy(Pricing* s) {
    impl->strategy = s;
}

void MembershipContainer::addMember(Membership* m) {
    impl->members.push_back(m);
}

MembershipContainer& MembershipContainer::operator+=(Membership* m) {
    addMember(m);
    return *this;
}

bool MembershipContainer::operator>(Membership* other) {
    return getTotalPrice() > other->getPrice();
}

void MembershipContainer::printAllDescriptions() {
    for (auto n : impl->members) {
        cout << n->getOwnerName() << ": " << n->getAccessDescription() << endl;
    }
}

MembershipContainer::ForwardIterator::ForwardIterator(vector<Membership*>::iterator iter)
    : it(iter) {}

Membership*& MembershipContainer::ForwardIterator::operator*() {
    return *it;
}

MembershipContainer::ForwardIterator& MembershipContainer::ForwardIterator::operator++() {
    ++it;
    return *this;
}

MembershipContainer::ForwardIterator MembershipContainer::ForwardIterator::operator++(int) {
    ForwardIterator tmp = *this;
    ++it;
    return tmp;
}

bool MembershipContainer::ForwardIterator::operator==(const ForwardIterator& other) const {
    return it == other.it;
}

bool MembershipContainer::ForwardIterator::operator!=(const ForwardIterator& other) const {
    return it != other.it;
}

MembershipContainer::ForwardIterator MembershipContainer::begin() {
    return ForwardIterator(impl->members.begin());
}

MembershipContainer::ForwardIterator MembershipContainer::end() {
    return ForwardIterator(impl->members.end());
}

void MembershipContainer::sort() {
    std::sort(impl->members.begin(), impl->members.end(),
              [](Membership* a, Membership* b) { return *a < *b; });
}

vector<Membership*> MembershipContainer::filter(function<bool(Membership*)> callback) {
    vector<Membership*> res;
    for (auto n : impl->members) {
        if (callback(n)) {
            res.push_back(n);
        }
    }
    return res;
}