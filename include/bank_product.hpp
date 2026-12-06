#pragma once

#include <iosfwd>

class BankProduct {
public:
    virtual ~BankProduct() = default;

    virtual double metric() const = 0;
    explicit operator double() const;

    bool operator==(const BankProduct&) const;

    virtual BankProduct* clone() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const BankProduct& obj);
    friend std::istream& operator>>(std::istream& is, BankProduct& obj);

protected:
    BankProduct() = default;

    BankProduct(const BankProduct&) = default;
    BankProduct(BankProduct&&) noexcept = default;

    BankProduct& operator=(const BankProduct&) = default;
    BankProduct& operator=(BankProduct&&) noexcept = default;

    virtual std::ostream& print(std::ostream& os) const = 0;
    virtual std::istream& read(std::istream& is) = 0;
};
