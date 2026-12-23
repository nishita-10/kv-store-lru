#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "kv_store.hpp"

int main() {
    constexpr std::size_t kCapacity = 1000;
    constexpr std::size_t kOps = 1'000'000;
    constexpr std::size_t kKeySpace = 2000;
    constexpr std::size_t kHotKeys = 800; // 80% of ops target 40% of keys (fits in capacity)
    constexpr std::uint32_t kSeed = 42;

    struct Op {
        std::uint16_t key_idx;
        bool is_put;
    };

    std::vector<std::string> keys;
    std::vector<std::string> values;
    keys.reserve(kKeySpace);
    values.reserve(kKeySpace);
    for (std::size_t i = 0; i < kKeySpace; ++i) {
        keys.push_back("key_" + std::to_string(i));
        values.push_back("val_" + std::to_string(i));
    }

    std::mt19937 rng(kSeed);
    std::uniform_int_distribution<int> pct_dist(0, 99);
    std::uniform_int_distribution<std::size_t> hot_dist(0, kHotKeys - 1);
    std::uniform_int_distribution<std::size_t> cold_dist(kHotKeys, kKeySpace - 1);

    std::vector<Op> ops;
    ops.reserve(kOps);
    for (std::size_t i = 0; i < kOps; ++i) {
        bool is_put = pct_dist(rng) < 30; // 30% put, 70% get
        std::size_t key_idx = (pct_dist(rng) < 80) ? hot_dist(rng) : cold_dist(rng);
        ops.push_back({static_cast<std::uint16_t>(key_idx), is_put});
    }

    KVStore store(kCapacity);
    std::string out_value;
    std::size_t sink = 0;

    auto start = std::chrono::steady_clock::now();
    for (const Op& op : ops) {
        if (op.is_put) {
            store.put(keys[op.key_idx], values[op.key_idx]);
        } else if (store.get(keys[op.key_idx], out_value)) {
            sink += out_value.size();
            if (!out_value.empty()) {
                sink ^= static_cast<unsigned char>(out_value[0]);
            }
        }
    }
    auto end = std::chrono::steady_clock::now();

    volatile std::size_t keep_alive = sink;
    std::chrono::duration<double> elapsed = end - start;
    double elapsed_sec = elapsed.count();
    double ops_per_sec = elapsed_sec > 0.0 ? static_cast<double>(kOps) / elapsed_sec : 0.0;

    Stats s = store.stats();
    std::size_t total_gets = s.hits + s.misses;
    double hit_rate = total_gets > 0
        ? (100.0 * static_cast<double>(s.hits) / static_cast<double>(total_gets))
        : 0.0;

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "operations: " << kOps << " (capacity=" << kCapacity << ", seed=" << kSeed << ")\n";
    std::cout << "elapsed:    " << elapsed_sec << " s (" << std::setprecision(2)
              << (elapsed_sec * 1000.0) << " ms)\n";
    std::cout << "throughput: " << std::setprecision(0) << ops_per_sec << " ops/s\n";
    std::cout << "hit rate:   " << std::setprecision(2) << hit_rate << "% ("
              << s.hits << " hits, " << s.misses << " misses)\n";
    std::cout << "evictions:  " << s.evictions << "\n";
    std::cout << "checksum:   " << keep_alive << "\n";

    return 0;
}
