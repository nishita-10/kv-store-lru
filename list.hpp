#pragma once
#include <iostream>
#include <string>

struct Node {
    std::string key;
    std::string value;
    Node* prev = nullptr;
    Node* next = nullptr;
};

class RecencyList {
public:
    Node* head;
    Node* tail;

    RecencyList() {
        head = new Node{};
        tail = new Node{};
        head->next = tail;
        tail->prev = head;
    }

    ~RecencyList() {
        Node* curr = head->next;
        while (curr != tail) {
            Node* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
        delete head;
        delete tail;
    }

    void push_front(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void unlink(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void move_to_front(Node* node) {
        unlink(node);
        push_front(node);
    }

    Node* back() const {
        return (tail->prev == head) ? nullptr : tail->prev;
    }

    void print_order() const {
        Node* curr = head->next;
        while (curr != tail) {
            std::cout << curr->key << (curr->next != tail ? " " : "");
            curr = curr->next;
        }
        std::cout << "\n";
    }
};