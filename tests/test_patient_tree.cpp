#include "patient_tree.hpp"

#include <gtest/gtest.h>
#include <initializer_list>
#include <utility>

namespace {

void fill_tree(PatientTree& tree) {
    tree.insert(Patient("Ivanov", 40, 150));
    tree.insert(Patient("Smirnov", 20, 155));
    tree.insert(Patient("Sokolov", 60, 160));
    tree.insert(Patient("Volkov", 10, 120));
    tree.insert(Patient("Popov", 30, 130));
    tree.insert(Patient("Petrov", 50, 140));
    tree.insert(Patient("Orlov", 70, 135));
}

void expect_ages(
    const Selection& selection,
    std::initializer_list<int> ages
) {
    ASSERT_EQ(selection.size(), ages.size());

    std::size_t i = 0;

    for (int age : ages) {
        auto patient = selection[i++].lock();

        ASSERT_TRUE(patient);
        EXPECT_EQ(patient->age(), age);
    }
}

} // namespace

TEST(PatientTreeTest, InsertFindAndHeight) {
    PatientTree tree;

    EXPECT_TRUE(tree.empty());
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);

    EXPECT_TRUE(tree.insert(Patient("Ivanov", 40, 150)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);

    EXPECT_TRUE(tree.insert(Patient(20)));
    EXPECT_TRUE(tree.insert(Patient(60)));
    EXPECT_TRUE(tree.insert(Patient(10)));

    EXPECT_FALSE(tree.empty());
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_EQ(tree.height(), 3u);

    EXPECT_FALSE(tree.insert(Patient("Petrov", 40, 120)));
    EXPECT_EQ(tree.size(), 4u);

    auto patient = tree.find(Patient(40)).lock();

    ASSERT_TRUE(patient);
    EXPECT_EQ(patient->surname(), "Ivanov");
    EXPECT_EQ(patient->age(), 40);
    EXPECT_DOUBLE_EQ(patient->pressure(), 150.0);

    EXPECT_TRUE(tree.find(Patient(100)).expired());
}

TEST(PatientTreeTest, Traversals) {
    PatientTree tree;
    fill_tree(tree);

    expect_ages(tree.inorder(),
                {10, 20, 30, 40, 50, 60, 70});

    expect_ages(tree.reverse_inorder(),
                {70, 60, 50, 40, 30, 20, 10});
}

TEST(PatientTreeTest, RemoveLeafAndMissing) {
    PatientTree tree;
    fill_tree(tree);

    auto removed = tree.find(Patient(10));

    ASSERT_FALSE(removed.expired());
    ASSERT_TRUE(tree.remove(Patient(10)));

    EXPECT_EQ(tree.size(), 6u);
    EXPECT_TRUE(removed.expired());
    EXPECT_TRUE(tree.find(Patient(10)).expired());

    expect_ages(tree.inorder(),
                {20, 30, 40, 50, 60, 70});

    EXPECT_FALSE(tree.remove(Patient(10)));
    EXPECT_EQ(tree.size(), 6u);

    expect_ages(tree.inorder(),
                {20, 30, 40, 50, 60, 70});
}

TEST(PatientTreeTest, RemoveNodeWithOneChild) {
    PatientTree tree;

    tree.insert(Patient(40));
    tree.insert(Patient(20));
    tree.insert(Patient(60));
    tree.insert(Patient(10));
    tree.insert(Patient(70));

    ASSERT_TRUE(tree.remove(Patient(20)));

    EXPECT_EQ(tree.size(), 4u);
    EXPECT_TRUE(tree.find(Patient(20)).expired());
    expect_ages(tree.inorder(), {10, 40, 60, 70});

    ASSERT_TRUE(tree.remove(Patient(60)));

    EXPECT_EQ(tree.size(), 3u);
    EXPECT_TRUE(tree.find(Patient(60)).expired());
    expect_ages(tree.inorder(), {10, 40, 70});
}

TEST(PatientTreeTest, RemoveNodeWithTwoChildren) {
    PatientTree tree;
    fill_tree(tree);

    tree.insert(Patient(55));

    auto removed = tree.find(Patient(40));
    auto successor = tree.find(Patient(50));

    ASSERT_FALSE(removed.expired());
    ASSERT_FALSE(successor.expired());

    ASSERT_TRUE(tree.remove(Patient(40)));

    EXPECT_EQ(tree.size(), 7u);
    EXPECT_TRUE(removed.expired());
    EXPECT_TRUE(tree.find(Patient(40)).expired());

    ASSERT_FALSE(successor.expired());

    EXPECT_EQ(successor.lock(),
              tree.find(Patient(50)).lock());

    EXPECT_EQ(successor.use_count(), 1);

    expect_ages(tree.inorder(),
                {10, 20, 30, 50, 55, 60, 70});
}

TEST(PatientTreeTest, SelectionByCriteria) {
    PatientTree tree;
    fill_tree(tree);

    const PatientTree& view = tree;

    auto before = view.inorder();
    auto size = view.size();
    auto height = view.height();

    AgePressureCriterion criterion(40, 140);
    AgePressureCriterion impossible(100, 200);
    AllCriterion all;

    auto selected = view.select(criterion);

    expect_ages(selected, {40, 60});

    ASSERT_EQ(selected.size(), 2u);

    auto first = selected[0].lock();
    auto second = selected[1].lock();

    ASSERT_TRUE(first);
    ASSERT_TRUE(second);

    EXPECT_EQ(first->surname(), "Ivanov");
    EXPECT_DOUBLE_EQ(first->pressure(), 150.0);

    EXPECT_EQ(second->surname(), "Sokolov");
    EXPECT_DOUBLE_EQ(second->pressure(), 160.0);

    EXPECT_TRUE(view.select(impossible).empty());

    expect_ages(view.select(all),
                {10, 20, 30, 40, 50, 60, 70});

    EXPECT_EQ(view.size(), size);
    EXPECT_EQ(view.height(), height);

    auto after = view.inorder();

    ASSERT_EQ(before.size(), after.size());

    for (std::size_t i = 0; i < before.size(); ++i) {
        EXPECT_EQ(before[i].lock(), after[i].lock());
    }
}

TEST(PatientTreeTest, LifetimeAndSelectionCopy) {
    EXPECT_EQ(Patient::alive_count(), 0u);

    Selection selected;
    Selection copy;

    {
        PatientTree tree;
        fill_tree(tree);

        EXPECT_EQ(Patient::alive_count(), 7u);

        AgePressureCriterion criterion(40, 140);

        selected = tree.select(criterion);
        copy = selected;

        ASSERT_EQ(selected.size(), 2u);
        ASSERT_EQ(copy.size(), 2u);

        EXPECT_EQ(Patient::alive_count(), 7u);
        EXPECT_EQ(selected[0].use_count(), 1);

        ASSERT_TRUE(tree.remove(Patient(40)));

        EXPECT_EQ(Patient::alive_count(), 6u);

        EXPECT_EQ(selected.size(), 2u);
        EXPECT_EQ(copy.size(), 2u);

        EXPECT_TRUE(selected[0].expired());
        EXPECT_TRUE(copy[0].expired());

        EXPECT_FALSE(selected[0].lock());
        EXPECT_FALSE(copy[0].lock());

        ASSERT_FALSE(selected[1].expired());
        ASSERT_FALSE(copy[1].expired());

        EXPECT_EQ(selected[1].lock(), copy[1].lock());
    }

    EXPECT_EQ(Patient::alive_count(), 0u);

    ASSERT_EQ(selected.size(), 2u);
    ASSERT_EQ(copy.size(), 2u);

    EXPECT_TRUE(selected[1].expired());
    EXPECT_TRUE(copy[1].expired());
}

TEST(PatientTreeTest, MoveOperations) {
    PatientTree a;
    fill_tree(a);

    auto original = a.find(Patient(40));

    PatientTree b(std::move(a));

    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.height(), 0u);
    EXPECT_EQ(b.size(), 7u);

    ASSERT_FALSE(original.expired());
    EXPECT_EQ(original.lock(), b.find(Patient(40)).lock());

    PatientTree c;
    c.insert(Patient(100));

    auto old = c.find(Patient(100));

    c = std::move(b);

    EXPECT_TRUE(b.empty());
    EXPECT_EQ(b.height(), 0u);
    EXPECT_EQ(c.size(), 7u);

    EXPECT_TRUE(old.expired());

    ASSERT_FALSE(original.expired());
    EXPECT_EQ(original.lock(), c.find(Patient(40)).lock());

    expect_ages(c.inorder(),
                {10, 20, 30, 40, 50, 60, 70});

    EXPECT_TRUE(a.insert(Patient(100)));
    EXPECT_TRUE(b.insert(Patient(200)));
}
