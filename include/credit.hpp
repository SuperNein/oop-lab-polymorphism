#pragma once

#include "bank_product.hpp"

class Credit : public BankProduct {
public:
    Credit() = default;
    Credit(double sum, double rate, int years, bool annuity);

    double metric() const override;
    bool isAnnuity() const noexcept;

    BankProduct* clone() const override;

protected:
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;

private:
    double sum_ = 0.0;
    double rate_ = 0.0;
    int years_ = 1;
    bool annuity_ = false;
};
