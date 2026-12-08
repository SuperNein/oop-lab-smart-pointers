#pragma once

#include "patient.hpp"

class Criterion {
public:
    virtual ~Criterion() = default;

    virtual bool matches(const Patient& patient) const = 0;
};

class AgePressureCriterion : public Criterion {
public:
    AgePressureCriterion(int min_age, double max_pressure);

    bool matches(const Patient& patient) const override;

private:
    int min_age_{};
    double max_pressure_{};
};

class AllCriterion : public Criterion {
public:
    bool matches(const Patient& patient) const override;
};
