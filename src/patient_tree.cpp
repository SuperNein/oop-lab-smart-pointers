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
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }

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
    const Node* current = root_.get();

    while (current) {
        if (key < *current->data_) {
            current = current->left_.get();
        } else if (*current->data_ < key) {
            current = current->right_.get();
        } else {
            return current->data_;
        }
    }

    return {};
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
    return node_height(root_.get());
}

std::size_t PatientTree::node_height(
    const Node* node
) noexcept {
    if (!node) {
        return 0;
    }

    return 1 + std::max(
        node_height(node->left_.get()),
        node_height(node->right_.get())
    );
}

void PatientTree::traverse(
    const Node* node,
    Selection& result,
    const Criterion* criterion,
    bool reverse
) {
    if (!node) {
        return;
    }

    const Node* first = reverse
        ? node->right_.get()
        : node->left_.get();

    const Node* second = reverse
        ? node->left_.get()
        : node->right_.get();

    traverse(first, result, criterion, reverse);

    if (!criterion || criterion->matches(*node->data_)) {
        result.add(node->data_);
    }

    traverse(second, result, criterion, reverse);
}

Selection PatientTree::inorder() const {
    Selection result;

    traverse(root_.get(), result, nullptr, false);

    return result;
}

Selection PatientTree::reverse_inorder() const {
    Selection result;

    traverse(root_.get(), result, nullptr, true);

    return result;
}

Selection PatientTree::select(
    const Criterion& criterion
) const {
    Selection result;

    traverse(root_.get(), result, &criterion, false);

    return result;
}
