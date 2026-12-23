#include <cctype>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

#include "kv_store.hpp"

static bool parse_capacity(const char* arg, std::size_t& out) {
    std::string s(arg);
    if (s.empty()) {
        return false;
    }
    for (char ch : s) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    try {
        unsigned long long parsed = std::stoull(s);
        if (parsed == 0 || parsed > std::numeric_limits<std::size_t>::max()) {
            return false;
        }
        out = static_cast<std::size_t>(parsed);
        return true;
    } catch (const std::out_of_range&) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <capacity>\n";
        return 1;
    }

    std::size_t capacity = 0;
    if (!parse_capacity(argv[1], capacity)) {
        std::cerr << "error: capacity must be a positive integer\n";
        return 1;
    }

    KVStore store(capacity);
    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) continue;

        if (cmd == "put") {
            std::string key, value;
            if (iss >> key >> value) {
                store.put(key, value);
                std::cout << "ok\n";
            } else {
                std::cout << "usage: put <key> <value>\n";
            }
        } else if (cmd == "get") {
            std::string key, value;
            if (iss >> key) {
                if (store.get(key, value)) std::cout << value << "\n";
                else std::cout << "not found\n";
            }
        } else if (cmd == "del") {
            std::string key;
            if (iss >> key) {
                std::cout << (store.erase(key) ? "ok\n" : "not found\n");
            }
        } else if (cmd == "size") {
            std::cout << store.size() << "\n";
        } else if (cmd == "stats") {
            Stats s = store.stats();
            std::cout << "hits=" << s.hits
                      << " misses=" << s.misses
                      << " evictions=" << s.evictions << "\n";
        } else if (cmd == "exit") {
            break;
        } else {
            std::cout << "unknown command\n";
        }
    }
    return 0;
}