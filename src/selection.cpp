
#include "selection.hpp"

#include <utility>
#include <stdexcept>
#include <limits>

Selection::Selection(const Selection& other) {
    reserve(other.capacity_);

    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }

    size_ = other.size_;
}

Selection::Selection(Selection&& other) noexcept
    : data_(std::move(other.data_)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection tmp(other);
        swap(*this, tmp);
    }

    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }

    return *this;
}

void swap(Selection& a, Selection& b) noexcept {
    using std::swap;

    swap(a.data_, b.data_);
    swap(a.size_, b.size_);
    swap(a.capacity_, b.capacity_);
}

void Selection::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }

    auto tmp =
        std::make_unique<std::weak_ptr<const Patient>[]>(new_capacity);

    for (std::size_t i = 0; i < size_; ++i) {
        tmp[i] = data_[i];
    }

    data_ = std::move(tmp);
    capacity_ = new_capacity;
}

void Selection::add(std::weak_ptr<const Patient> item) {
    if (size_ == capacity_) {
        if (capacity_ >
            std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Selection is too large");
        }

        reserve(capacity_ == 0 ? 4 : capacity_ * 2);
    }

    data_[size_] = std::move(item);
    ++size_;
}

std::size_t Selection::size() const noexcept {
    return size_;
}

std::size_t Selection::capacity() const noexcept {
    return capacity_;
}

bool Selection::empty() const noexcept {
    return size_ == 0;
}

std::weak_ptr<const Patient> Selection::operator[](
    std::size_t index
) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    return data_[index];
}
