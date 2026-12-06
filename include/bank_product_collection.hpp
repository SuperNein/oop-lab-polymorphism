#pragma once

#include "bank_product.hpp"

#include <cstddef>

class BankProductCollection {
public:
    BankProductCollection() = default;
    ~BankProductCollection();

    BankProductCollection(const BankProductCollection&);
    BankProductCollection(BankProductCollection&&) noexcept;

    BankProductCollection& operator=(const BankProductCollection&);
    BankProductCollection& operator=(BankProductCollection&&) noexcept;

    void clear() noexcept;
    friend void swap(BankProductCollection& obj1, BankProductCollection& obj2) noexcept;

    void add(const BankProduct& item);
    void remove(std::size_t index);

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    double sum() const;

    BankProduct& operator[](std::size_t index);
    const BankProduct& operator[](std::size_t index) const;

private:
    BankProduct** data_{nullptr};
    std::size_t size_{0};
    std::size_t capacity_{0};

    void reserve(std::size_t new_capacity);
};
