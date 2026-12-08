#pragma once

#include "patient.hpp"
#include "criterion.hpp"
#include "selection.hpp"

#include <memory>
#include <cstddef>

class PatientTree {
public:
    PatientTree();
    ~PatientTree();

    PatientTree(const PatientTree&) = delete;
    PatientTree& operator=(const PatientTree&) = delete;

    PatientTree(PatientTree&& other) noexcept;
    PatientTree& operator=(PatientTree&& other) noexcept;

    bool insert(const Patient& patient);
    bool remove(const Patient& key);

    std::weak_ptr<const Patient> find(const Patient& key) const;

    std::size_t size() const noexcept;
    std::size_t height() const noexcept;
    bool empty() const noexcept;

    Selection inorder() const;
    Selection reverse_inorder() const;
    Selection select(const Criterion& criterion) const;

private:
    struct Node;

    std::unique_ptr<Node> root_;
    std::size_t size_{0};

    static bool insert_node(
        std::unique_ptr<Node>& node,
        const Patient& patient
    );

    static bool remove_node(
        std::unique_ptr<Node>& node,
        const Patient& key
    );

    static std::weak_ptr<const Patient> find_node(
        const std::unique_ptr<Node>& node,
        const Patient& key
    );

    static std::shared_ptr<const Patient> extract_min(
        std::unique_ptr<Node>& node
    ) noexcept;

    static std::size_t node_height(
        const std::unique_ptr<Node>& node
    ) noexcept;

    static void traverse(
        const std::unique_ptr<Node>& node,
        Selection& result,
        bool reverse
    );

    static void select_node(
        const std::unique_ptr<Node>& node,
        Selection& result,
        const Criterion& criterion
    );
};
