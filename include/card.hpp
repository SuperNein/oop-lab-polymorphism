
#pragma once

#include "bank_product.hpp"

class Card : public BankProduct {
public:
    Card() = default;
    Card(double spending, double rate);

    double metric() const override;
    bool hasCashback() const noexcept;

    BankProduct* clone() const override;

protected:
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;

private:
    double spending_ = 0.0;
    double rate_ = 0.0;
};
