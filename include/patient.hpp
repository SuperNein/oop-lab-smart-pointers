#pragma once

#include <string>
#include <cstddef>
#include <iosfwd>

class Patient {
public:
    explicit Patient(int age);

    Patient(std::string surname, int age, double pressure);

    Patient(const Patient& other);
    Patient(Patient&& other) noexcept;

    Patient& operator=(const Patient&) = default;
    Patient& operator=(Patient&&) noexcept = default;

    ~Patient();

    const std::string& surname() const noexcept;
    int age() const noexcept;
    double pressure() const noexcept;

    bool operator<(const Patient& other) const noexcept;
    bool operator==(const Patient& other) const noexcept;

    static std::size_t alive_count() noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Patient& patient);

private:
    std::string surname_{};
    int age_{};
    double pressure_{};

    static std::size_t alive_count_;
};
