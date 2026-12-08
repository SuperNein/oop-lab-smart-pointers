#include "selection.hpp"

#include <gtest/gtest.h>
#include <memory>
#include <utility>
#include <stdexcept>

TEST(SelectionTest, Empty) {
    Selection selection;

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0u);
    EXPECT_EQ(selection.capacity(), 0u);
}

TEST(SelectionTest, Growth) {
    Selection selection;
    auto owner = std::make_shared<const Patient>(40);

    for (int i = 0; i < 5; ++i) {
        selection.add(owner);
    }

    EXPECT_EQ(selection.size(), 5u);
    EXPECT_EQ(selection.capacity(), 8u);
    EXPECT_EQ(owner.use_count(), 1);

    for (std::size_t i = 0; i < selection.size(); ++i) {
        EXPECT_EQ(selection[i].lock(), owner);
    }
}

TEST(SelectionTest, ExpiredReference) {
    Selection selection;
    auto owner = std::make_shared<const Patient>(40);

    selection.add(owner);

    ASSERT_FALSE(selection[0].expired());

    owner.reset();

    EXPECT_EQ(selection.size(), 1u);
    EXPECT_TRUE(selection[0].expired());
    EXPECT_FALSE(selection[0].lock());
}

TEST(SelectionTest, CopyIndependence) {
    auto owner = std::make_shared<const Patient>(40);

    Selection a;
    a.add(owner);

    Selection b(a);
    b.add(owner);

    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(a[0].lock(), b[0].lock());
    EXPECT_EQ(owner.use_count(), 1);

    owner.reset();

    EXPECT_TRUE(a[0].expired());
    EXPECT_TRUE(b[0].expired());
}

TEST(SelectionTest, MoveConstructor) {
    auto owner = std::make_shared<const Patient>(40);

    Selection a;
    a.add(owner);

    Selection b(std::move(a));

    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.capacity(), 0u);

    ASSERT_EQ(b.size(), 1u);
    EXPECT_EQ(b[0].lock(), owner);

    a.add(owner);
    EXPECT_EQ(a.size(), 1u);
}

TEST(SelectionTest, CopyAssignment) {
    auto owner = std::make_shared<const Patient>(40);

    Selection a;
    a.add(owner);

    Selection b;
    b = a;
    b.add(owner);

    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(a[0].lock(), b[0].lock());
    EXPECT_EQ(owner.use_count(), 1);
}

TEST(SelectionTest, MoveAssignment) {
    auto first = std::make_shared<const Patient>(40);
    auto second = std::make_shared<const Patient>(60);

    Selection a;
    a.add(first);

    Selection b;
    b.add(second);

    b = std::move(a);

    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.capacity(), 0u);

    ASSERT_EQ(b.size(), 1u);
    EXPECT_EQ(b[0].lock(), first);

    EXPECT_EQ(first.use_count(), 1);
    EXPECT_EQ(second.use_count(), 1);
}

TEST(SelectionTest, OutOfRange) {
    Selection selection;

    EXPECT_THROW(selection[0], std::out_of_range);

    auto owner = std::make_shared<const Patient>(40);
    selection.add(owner);

    EXPECT_THROW(selection[1], std::out_of_range);
}
