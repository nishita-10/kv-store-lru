#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "list.hpp"

static std::vector<std::string> forward_keys(const RecencyList& list) {
    std::vector<std::string> keys;
    for (Node* curr = list.head->next; curr != list.tail; curr = curr->next) {
        keys.push_back(curr->key);
    }
    return keys;
}

static std::vector<std::string> backward_keys(const RecencyList& list) {
    std::vector<std::string> keys;
    for (Node* curr = list.tail->prev; curr != list.head; curr = curr->prev) {
        keys.push_back(curr->key);
    }
    return keys;
}

int main() {
    RecencyList list;

    Node* a = new Node{"a", "1"};
    Node* b = new Node{"b", "2"};
    Node* c = new Node{"c", "3"};

    // Step 1: push_front a, b, c -> expect c b a
    list.push_front(a);
    list.push_front(b);
    list.push_front(c);
    std::cout << "After push a, b, c: ";
    list.print_order();
    assert((forward_keys(list) == std::vector<std::string>{"c", "b", "a"}));
    assert((backward_keys(list) == std::vector<std::string>{"a", "b", "c"}));
    assert(list.back() == a);

    // Step 2: unlink b -> expect c a
    list.unlink(b);
    std::cout << "After unlink b: ";
    list.print_order();
    assert((forward_keys(list) == std::vector<std::string>{"c", "a"}));
    assert((backward_keys(list) == std::vector<std::string>{"a", "c"}));
    assert(list.back() == a);

    // Step 3: move_to_front(a) -> expect a c
    list.move_to_front(a);
    std::cout << "After move_to_front(a): ";
    list.print_order();
    assert((forward_keys(list) == std::vector<std::string>{"a", "c"}));
    assert((backward_keys(list) == std::vector<std::string>{"c", "a"}));
    assert(list.back() == c);

    // RecencyList::~RecencyList deletes linked nodes (a, c); free unlinked node (b).
    delete b;

    std::cout << "All assertions passed.\n";
    return 0;
}
