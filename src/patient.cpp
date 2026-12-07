#include "patient.hpp"

#include <ostream>
#include <utility>
#include <stdexcept>
#include <cmath>

std::size_t Patient::alive_count_ = 0;

Patient::Patient(int age)
    : Patient("", age, 0.0) {}

Patient::Patient(std::string surname, int age, double pressure)
    : surname_(std::move(surname)),
      age_(age),
      pressure_(pressure) {
    if (age_ < 0) {
        throw std::invalid_argument("Age must be non-negative");
    }

    if (!std::isfinite(pressure_) || pressure_ < 0) {
        throw std::invalid_argument("Invalid pressure");
    }

    ++alive_count_;
}

Patient::Patient(const Patient& other)
    : surname_(other.surname_),
      age_(other.age_),
      pressure_(other.pressure_) {
    ++alive_count_;
}

Patient::Patient(Patient&& other) noexcept
    : surname_(std::move(other.surname_)),
      age_(other.age_),
      pressure_(other.pressure_) {
    ++alive_count_;
}

Patient::~Patient() {
    --alive_count_;
}

const std::string& Patient::surname() const noexcept {
    return surname_;
}

int Patient::age() const noexcept {
    return age_;
}

double Patient::pressure() const noexcept {
    return pressure_;
}

bool Patient::operator<(const Patient& other) const noexcept {
    return age_ < other.age_;
}

bool Patient::operator==(const Patient& other) const noexcept {
    return age_ == other.age_;
}

std::size_t Patient::alive_count() noexcept {
    return alive_count_;
}

std::ostream& operator<<(std::ostream& os, const Patient& patient) {
    return os << patient.surname_ << ' '
              << patient.age_ << ' '
              << patient.pressure_;
}
