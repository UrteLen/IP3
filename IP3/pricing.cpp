#include "pricing.h"

double StandardPricing::calculate(double price) const {
    return price;
}

double StudentDiscount::calculate(double price) const {
    return price * 0.8;
}

double SeniorDiscount::calculate(double price) const {
    return price * 0.5;
}