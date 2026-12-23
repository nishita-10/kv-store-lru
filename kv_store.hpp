#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_map>

struct Stats {
    std::size_t hits = 0;
    std::size_t misses = 0;
    std::size_t evictions = 0;
};

class KVStore {
private:
    struct Node {
        std::string key;
        std::string value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    std::size_t capacity_;
    std::unordered_map<std::string, Node*> map_;
    Node* head_;
    Node* tail_;
    std::size_t hits_ = 0;
    std::size_t misses_ = 0;
    std::size_t evictions_ = 0;

    void unlink(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void push_front(Node* node) {
        node->next = head_->next;
        node->prev = head_;
        head_->next->prev = node;
        head_->next = node;
    }

    void move_to_front(Node* node) {
        unlink(node);
        push_front(node);
    }

public:
    explicit KVStore(std::size_t capacity) : capacity_(capacity) {
        if (capacity_ == 0) {
            throw std::invalid_argument("Capacity must be greater than 0");
        }
        head_ = new Node{};
        tail_ = new Node{};
        head_->next = tail_;
        tail_->prev = head_;
    }

    bool get(const std::string& key, std::string& out_value) {
        auto it = map_.find(key);
        if (it == map_.end()) {
            ++misses_;
            return false;
        }
        Node* node = it->second;
        out_value = node->value;
        move_to_front(node);
        ++hits_;
        return true;
    }

    void put(const std::string& key, const std::string& value) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            Node* node = it->second;
            node->value = value;
            move_to_front(node);
            return;
        }

        if (map_.size() == capacity_) {
            Node* victim = tail_->prev;
            unlink(victim);
            map_.erase(victim->key);
            delete victim;
            ++evictions_;
        }

        Node* node = new Node{key, value, nullptr, nullptr};
        push_front(node);
        map_[key] = node;
    }

    bool erase(const std::string& key) {
        auto it = map_.find(key);
        if (it == map_.end()) {
            return false;
        }
        Node* node = it->second;
        unlink(node);
        map_.erase(it);
        delete node;
        return true;
    }

    std::size_t size() const {
        return map_.size();
    }

    Stats stats() const {
        return {hits_, misses_, evictions_};
    }
    
    KVStore(const KVStore&) = delete;
    KVStore& operator=(const KVStore&) = delete;

    void clear() {
        Node* curr = head_->next;
        while (curr != tail_) {
            Node* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
        head_->next = tail_;
        tail_->prev = head_;
        map_.clear();
    }

    ~KVStore() {
        clear();
        delete head_;
        delete tail_;
    }
};