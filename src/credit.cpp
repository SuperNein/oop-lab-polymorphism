#include "credit.hpp"

#include <cmath>
#include <stdexcept>
#include <istream>
#include <ostream>

Credit::Credit(double sum, double rate, int years, bool annuity)
    : sum_(sum), rate_(rate), years_(years), annuity_(annuity)
{
    if (!std::isfinite(sum_) || sum_ < 0 ||
        !std::isfinite(rate_) || rate_ < 0 ||
        years_ <= 0) {
        throw std::invalid_argument("Invalid credit parameters");
    }
}

double Credit::metric() const {
    if (!annuity_) {
        return sum_ * rate_;
    }

    const double r = rate_ / 12.0;
    const double n = years_ * 12.0;

    if (r == 0.0) {
        return sum_ / years_;
    }

    const double A = sum_ * r / (1.0 - std::pow(1.0 + r, -n));

    return 12.0 * A;
}

bool Credit::isAnnuity() const noexcept {
    return annuity_;
}

BankProduct* Credit::clone() const {
    return new Credit(*this);
}

std::ostream& Credit::print(std::ostream& os) const {
    os << "Credit:"
       << " sum=" << sum_
       << " rate=" << rate_
       << " years=" << years_
       << " annuity=" << static_cast<int>(annuity_)
       << " metric=" << metric();

    return os;
}

std::istream& Credit::read(std::istream& is) {
    double sum;
    double rate;
    int years;
    int annuity;

    if (!(is >> sum >> rate >> years >> annuity)) {
        return is;
    }

    if (annuity != 0 && annuity != 1) {
        is.setstate(std::ios::failbit);
        return is;
    }

    try {
        *this = Credit(sum, rate, years, static_cast<bool>(annuity));
    } catch (const std::invalid_argument&) {
        is.setstate(std::ios::failbit);
    }

    return is;
}
