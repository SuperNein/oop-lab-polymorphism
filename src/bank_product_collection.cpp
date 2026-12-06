#include "bank_product_collection.hpp"

#include <utility>
#include <stdexcept>

BankProductCollection::~BankProductCollection() {
    clear();
    delete[] data_;
}

BankProductCollection::BankProductCollection(
    const BankProductCollection& other
) {
    BankProductCollection tmp;
    tmp.reserve(other.capacity_);

    for (std::size_t i = 0; i < other.size_; ++i) {
        tmp.add(*other.data_[i]);
    }

    swap(*this, tmp);
}

BankProductCollection::BankProductCollection(
    BankProductCollection&& other
) noexcept {
    swap(*this, other);
}

BankProductCollection& BankProductCollection::operator=(
    const BankProductCollection& other
) {
    if (this != &other) {
        BankProductCollection tmp(other);
        swap(*this, tmp);
    }

    return *this;
}

BankProductCollection& BankProductCollection::operator=(
    BankProductCollection&& other
) noexcept {
    if (this != &other) {
        BankProductCollection tmp(std::move(other));
        swap(*this, tmp);
    }

    return *this;
}

void BankProductCollection::clear() noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
        data_[i] = nullptr;
    }

    size_ = 0;
}

void BankProductCollection::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }

    BankProduct** tmp = new BankProduct*[new_capacity]{};
    
    for (std::size_t i = 0; i < size_; ++i) {
        tmp[i] = data_[i];
    }

    delete[] data_;
    data_ = tmp;
    capacity_ = new_capacity;
}

void swap(BankProductCollection& obj1, 
          BankProductCollection& obj2) noexcept {
    using std::swap;

    swap(obj1.data_, obj2.data_);
    swap(obj1.size_, obj2.size_);
    swap(obj1.capacity_, obj2.capacity_);
}

void BankProductCollection::add(const BankProduct& item) {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 4 : capacity_ * 2);
    }

    data_[size_] = item.clone();
    ++size_;
}

void BankProductCollection::remove(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    delete data_[index];

    for (std::size_t i = index + 1; i < size_; ++i) {
        data_[i - 1] = data_[i];
    }

    --size_;
    data_[size_] = nullptr;
}

std::size_t BankProductCollection::size() const noexcept {
    return size_;
}

bool BankProductCollection::empty() const noexcept {
    return (size_ == 0);
}

double BankProductCollection::sum() const {
    double res{0.0};

    for (std::size_t i = 0; i < size_; ++i) {
        res += data_[i]->metric();
    }

    return res;
}

BankProduct& BankProductCollection::operator[](
    std::size_t index
) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    return *(data_[index]);
}

const BankProduct& BankProductCollection::operator[](
    std::size_t index
) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    return *(data_[index]);
}
