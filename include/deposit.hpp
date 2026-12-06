
#pragma once

#include "bank_product.hpp"

class Deposit : public BankProduct {
public:
    Deposit() = default;
    Deposit(double sum, double rate, int years, bool cumulative);

    double metric() const override;
    bool isCumulative() const noexcept;

    BankProduct* clone() const override;

protected:
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;

private:
    double sum_ = 0.0;
    double rate_ = 0.0;
    int years_ = 1;
    bool cumulative_ = false;
};
