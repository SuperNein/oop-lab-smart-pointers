
#include "patient.hpp"
#include "criterion.hpp"

#include <gtest/gtest.h>
#include <utility>
#include <stdexcept>

TEST(PatientTest, CompareByAge) {
    Patient a("Ivanov", 40, 150);
    Patient b("Petrov", 40, 120);
    Patient c("Sokolov", 50, 130);

    EXPECT_EQ(a, b);
    EXPECT_FALSE(a < b);
    EXPECT_FALSE(b < a);
    EXPECT_TRUE(a < c);
}

TEST(PatientTest, KeyReference) {
    Patient key(40);

    EXPECT_EQ(key.age(), 40);
    EXPECT_TRUE(key.surname().empty());
    EXPECT_DOUBLE_EQ(key.pressure(), 0.0);

    EXPECT_EQ(key, Patient("Ivanov", 40, 150));
}

TEST(PatientTest, InvalidData) {
    EXPECT_THROW(Patient(-1), std::invalid_argument);
    EXPECT_THROW(Patient("Ivanov", 40, -1.0),
                 std::invalid_argument);
}

TEST(PatientTest, AliveCount) {
    EXPECT_EQ(Patient::alive_count(), 0u);

    {
        Patient a("Ivanov", 40, 150);
        EXPECT_EQ(Patient::alive_count(), 1u);

        Patient b(a);
        EXPECT_EQ(Patient::alive_count(), 2u);

        Patient c(std::move(b));
        EXPECT_EQ(Patient::alive_count(), 3u);

        a = c;
        EXPECT_EQ(Patient::alive_count(), 3u);

        a = std::move(c);
        EXPECT_EQ(Patient::alive_count(), 3u);
    }

    EXPECT_EQ(Patient::alive_count(), 0u);
}

TEST(CriterionTest, AgePressure) {
    AgePressureCriterion criterion(40, 140.0);

    EXPECT_TRUE(criterion.matches(Patient("A", 40, 150)));
    EXPECT_FALSE(criterion.matches(Patient("B", 39, 150)));
    EXPECT_FALSE(criterion.matches(Patient("C", 40, 140)));
    EXPECT_FALSE(criterion.matches(Patient("D", 50, 130)));
}

TEST(CriterionTest, All) {
    AllCriterion criterion;

    EXPECT_TRUE(criterion.matches(Patient("A", 20, 100)));
    EXPECT_TRUE(criterion.matches(Patient("B", 60, 160)));
}
