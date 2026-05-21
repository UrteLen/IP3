#ifndef MEMBERSHIPCONTAINER_H
#define MEMBERSHIPCONTAINER_H

#include <vector>
#include <functional>
#include <memory>
#include "membership.h"
#include "pricing.h"

class StrategyNotSetException : public std::runtime_error {
public:
    StrategyNotSetException(const std::string& msg);
};

struct MembershipImpl;

class MembershipContainer {
private:
    std::unique_ptr<MembershipImpl> impl;

public:
    MembershipContainer();
    ~MembershipContainer();

    MembershipContainer copy();

    MembershipContainer(const MembershipContainer& other) = delete;
    MembershipContainer& operator=(const MembershipContainer& other) = delete;

    MembershipContainer(MembershipContainer&& other);
    MembershipContainer& operator=(MembershipContainer&& other);

    void operator!();
    double getTotalPrice();
    void setStrategy(Pricing* strategy);
    void addMember(Membership* member);
    void printAllDescriptions();
    MembershipContainer& operator+=(Membership* other);
    bool operator>(Membership* other);

    class ForwardIterator {
        std::vector<Membership*>::iterator it;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = Membership*;
        using difference_type   = std::ptrdiff_t;
        using pointer           = Membership**;
        using reference         = Membership*&;

        ForwardIterator(std::vector<Membership*>::iterator iter);
        Membership*& operator*();
        ForwardIterator& operator++();
        ForwardIterator operator++(int);
        bool operator==(const ForwardIterator& other) const;
        bool operator!=(const ForwardIterator& other) const;
    };

    ForwardIterator begin();
    ForwardIterator end();
    void sort();
    std::vector<Membership*> filter(std::function<bool(Membership*)> callback);
};

#endif