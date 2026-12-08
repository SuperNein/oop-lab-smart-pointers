#pragma once

#include "patient.hpp"

#include <memory>
#include <cstddef>

class Selection {
public:
    Selection() = default;
    ~Selection() = default;

    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;

    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;

    friend void swap(Selection& a, Selection& b) noexcept;

    void add(std::weak_ptr<const Patient> item);

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    std::weak_ptr<const Patient> operator[](
        std::size_t index
    ) const;

private:
    std::unique_ptr<std::weak_ptr<const Patient>[]> data_;
    std::size_t size_{0};
    std::size_t capacity_{0};

    void reserve(std::size_t new_capacity);
};
