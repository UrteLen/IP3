#ifndef PRICING_H
#define PRICING_H

#include "membership.h"

class Pricing {
public:
    virtual ~Pricing() = default;
    virtual double calculate(double price) const = 0;
};

//No discount
class StandardPricing : public Pricing {
public:
    double calculate(double price) const override;
};

//Student discount -20%
class StudentDiscount : public Pricing {
public:
    double calculate(double price) const override;
};

//Senior discount -50%
class SeniorDiscount : public Pricing {
public:
    double calculate(double price) const override;
};

#endif