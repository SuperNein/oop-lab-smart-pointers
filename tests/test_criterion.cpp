#include "criterion.hpp"

#include <gtest/gtest.h>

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
