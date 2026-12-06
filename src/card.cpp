#include "card.hpp"

#include <cmath>
#include <stdexcept>
#include <istream>
#include <ostream>

Card::Card(double spending, double rate)
    : spending_(spending), rate_(rate)
{
    if (!std::isfinite(spending_) || spending_ < 0 ||
        !std::isfinite(rate_) || rate_ < 0) {
        throw std::invalid_argument("Invalid card parameters");
    }
}

double Card::metric() const {
    return spending_ * rate_;
}

bool Card::hasCashback() const noexcept {
    return rate_ > 0.0;
}

BankProduct* Card::clone() const {
    return new Card(*this);
}

std::ostream& Card::print(std::ostream& os) const {
    os << "Card:"
       << " spending=" << spending_
       << " rate=" << rate_
       << " metric=" << metric();

    return os;
}

std::istream& Card::read(std::istream& is) {
    double spending;
    double rate;

    if (!(is >> spending >> rate)) {
        return is;
    }

    try {
        *this = Card(spending, rate);
    } catch (const std::invalid_argument&) {
        is.setstate(std::ios::failbit);
    }

    return is;
}
