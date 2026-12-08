#include "patient_tree.hpp"

#include <utility>
#include <algorithm>

struct PatientTree::Node {
    std::shared_ptr<const Patient> data_;
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;

    explicit Node(const Patient& patient)
        : data_(std::make_shared<const Patient>(patient)) {}
};

PatientTree::PatientTree() = default;

PatientTree::~PatientTree() = default;

PatientTree::PatientTree(PatientTree&& other) noexcept
    : root_(std::move(other.root_)),
      size_(std::exchange(other.size_, 0)) {}

PatientTree& PatientTree::operator=(
    PatientTree&& other
) noexcept {
    PatientTree tmp(std::move(other));

    root_.swap(tmp.root_);
    std::swap(size_, tmp.size_);

    return *this;
}

bool PatientTree::insert(const Patient& patient) {
    if (!insert_node(root_, patient)) {
        return false;
    }

    ++size_;
    return true;
}

bool PatientTree::insert_node(
    std::unique_ptr<Node>& node,
    const Patient& patient
) {
    if (!node) {
        node = std::make_unique<Node>(patient);
        return true;
    }

    if (patient < *node->data_) {
        return insert_node(node->left_, patient);
    }

    if (*node->data_ < patient) {
        return insert_node(node->right_, patient);
    }

    return false;
}

std::weak_ptr<const Patient> PatientTree::find(
    const Patient& key
) const {
    return find_node(root_, key);
}

std::weak_ptr<const Patient> PatientTree::find_node(
    const std::unique_ptr<Node>& node,
    const Patient& key
) {
    if (!node) {
        return {};
    }

    if (key < *node->data_) {
        return find_node(node->left_, key);
    }

    if (*node->data_ < key) {
        return find_node(node->right_, key);
    }

    return node->data_;
}

bool PatientTree::remove(const Patient& key) {
    if (!remove_node(root_, key)) {
        return false;
    }

    --size_;
    return true;
}

bool PatientTree::remove_node(
    std::unique_ptr<Node>& node,
    const Patient& key
) {
    if (!node) {
        return false;
    }

    if (key < *node->data_) {
        return remove_node(node->left_, key);
    }

    if (*node->data_ < key) {
        return remove_node(node->right_, key);
    }

    // no children
    if (!node->left_ && !node->right_) {
        node.reset();
        return true;
    }

    // 1 child
    if (!node->left_) {
        auto old = std::move(node);
        node = std::move(old->right_);
        return true;
    }

    if (!node->right_) {
        auto old = std::move(node);
        node = std::move(old->left_);
        return true;
    }

    // 2 children
    node->data_ = extract_min(node->right_);

    return true;
}

std::shared_ptr<const Patient> PatientTree::extract_min(
    std::unique_ptr<Node>& node
) noexcept {
    if (node->left_) {
        return extract_min(node->left_);
    }

    auto old = std::move(node);

    node = std::move(old->right_);

    return std::move(old->data_);
}

std::size_t PatientTree::size() const noexcept {
    return size_;
}

bool PatientTree::empty() const noexcept {
    return size_ == 0;
}

std::size_t PatientTree::height() const noexcept {
    return node_height(root_);
}

std::size_t PatientTree::node_height(
    const std::unique_ptr<Node>& node
) noexcept {
    if (!node) {
        return 0;
    }

    return 1 + std::max(
        node_height(node->left_),
        node_height(node->right_)
    );
}

void PatientTree::traverse(
    const std::unique_ptr<Node>& node,
    Selection& result,
    bool reverse
) {
    if (!node) {
        return;
    }

    const auto& first = reverse
        ? node->right_
        : node->left_;

    const auto& second = reverse
        ? node->left_
        : node->right_;

    traverse(first, result, reverse);

    result.add(node->data_);

    traverse(second, result, reverse);
}

void PatientTree::select_node(
    const std::unique_ptr<Node>& node,
    Selection& result,
    const Criterion& criterion
) {
    if (!node) {
        return;
    }

    select_node(node->left_, result, criterion);

    if (criterion.matches(*node->data_)) {
        result.add(node->data_);
    }

    select_node(node->right_, result, criterion);
}

Selection PatientTree::inorder() const {
    Selection result;

    traverse(root_, result, false);

    return result;
}

Selection PatientTree::reverse_inorder() const {
    Selection result;

    traverse(root_, result, true);

    return result;
}

Selection PatientTree::select(
    const Criterion& criterion
) const {
    Selection result;

    select_node(root_, result, criterion);

    return result;
}
