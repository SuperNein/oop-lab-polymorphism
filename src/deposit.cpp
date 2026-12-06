#include "deposit.hpp"

#include <cmath>
#include <stdexcept>
#include <istream>
#include <ostream>

Deposit::Deposit(double sum, double rate, int years, bool cumulative)
    : sum_(sum), rate_(rate), years_(years), cumulative_(cumulative)
{
    if (!std::isfinite(sum_) || sum_ < 0 ||
        !std::isfinite(rate_) || rate_ < 0 ||
        years_ <= 0) {
        throw std::invalid_argument("Invalid deposit parameters");
    }
}

double Deposit::metric() const {
    if (!cumulative_) {
        return sum_ * rate_;
    }

    return sum_ * (std::pow(1.0 + rate_, years_) - 1.0) / years_;
}

bool Deposit::isCumulative() const noexcept {
    return cumulative_;
}

BankProduct* Deposit::clone() const {
    return new Deposit(*this);
}

std::ostream& Deposit::print(std::ostream& os) const {
    os << "Deposit:"
       << " sum=" << sum_
       << " rate=" << rate_
       << " years=" << years_
       << " cumulative=" << static_cast<int>(cumulative_)
       << " metric=" << metric();

    return os;
}

std::istream& Deposit::read(std::istream& is) {
    double sum;
    double rate;
    int years;
    int cumulative;

    if (!(is >> sum >> rate >> years >> cumulative)) {
        return is;
    }

    if (cumulative != 0 && cumulative != 1) {
        is.setstate(std::ios::failbit);
        return is;
    }

    try {
        *this = Deposit(sum, rate, years, static_cast<bool>(cumulative));
    } catch (const std::invalid_argument&) {
        is.setstate(std::ios::failbit);
    }

    return is;
}
