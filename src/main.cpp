#include "patient_tree.hpp"

#include <iostream>
#include <iomanip>

namespace {

void print_selection(const Selection& selection) {
    std::cout << "Size: " << selection.size() << '\n';

    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto patient = selection[i].lock()) {
            std::cout << *patient << '\n';
        } else {
            std::cout << "[expired]\n";
        }
    }
}

} // namespace

int main() {
    std::cout << std::setprecision(6);

    {
        PatientTree tree;

        tree.insert(Patient("Ivanov", 40, 150));
        tree.insert(Patient("Smirnov", 25, 155));
        tree.insert(Patient("Volkov", 35, 120));
        tree.insert(Patient("Sokolov", 55, 160));
        tree.insert(Patient("Petrov", 45, 140));
        tree.insert(Patient("Orlov", 65, 135));

        std::cout << "Tree size: " << tree.size() << '\n';
        std::cout << "Tree height: " << tree.height() << '\n';

        std::cout << "\nInorder traversal:\n";
        print_selection(tree.inorder());

        std::cout << "\nReverse inorder traversal:\n";
        print_selection(tree.reverse_inorder());

        AgePressureCriterion criterion(40, 140);

        Selection selected = tree.select(criterion);

        std::cout << "\nSelection: age >= 40 && pressure > 140\n";
        print_selection(selected);

        tree.remove(Patient(40));

        std::cout << "\nTree after removing patient aged 40:\n";
        print_selection(tree.inorder());

        std::cout << "\nPrevious selection after removal:\n";
        print_selection(selected);

        std::cout << "\nAlive patients: "
                  << Patient::alive_count() << '\n';
    }

    std::cout << "Alive patients after tree destruction: "
              << Patient::alive_count() << '\n';

    return 0;
}
