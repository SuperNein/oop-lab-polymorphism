#include "bank_product.hpp"

#include <cmath>

BankProduct::operator double() const {
    return metric();
}

bool BankProduct::operator==(const BankProduct& other) const {
    constexpr double eps = 1e-6;

    return std::abs(metric() - other.metric()) < eps;
}

std::ostream& operator<<(std::ostream& os, const BankProduct& obj) {
    return obj.print(os);
}

std::istream& operator>>(std::istream& is, BankProduct& obj) {
    return obj.read(is);
}
