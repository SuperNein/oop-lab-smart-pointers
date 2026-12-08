#include "criterion.hpp"

AgePressureCriterion::AgePressureCriterion(
    int min_age, double max_pressure
)
    : min_age_(min_age),
      max_pressure_(max_pressure) {}

bool AgePressureCriterion::matches(
    const Patient& patient
) const {
    return patient.age() >= min_age_
        && patient.pressure() > max_pressure_;
}

bool AllCriterion::matches(const Patient&) const {
    return true;
}
