# kv-store-lru

## What it is

A C++17 in-memory key-value store with LRU eviction (`KVStore` in `kv_store.hpp`) and an interactive line-based CLI (`main.cpp`). `list.hpp` contains the standalone `RecencyList` exercised by `test_list.cpp`.

## Build

```sh
make
```

Builds `kv_store` using `clang++ -std=c++17 -Wall -Wextra -Wpedantic`. Use `make clean` to remove compiled binaries and `*.dSYM/` directories.

## Run

```sh
./kv_store <capacity>
```

`<capacity>` must be a positive integer. Commands read from `stdin`:

- `put <key> <value>` — inserts or updates a key (`ok`)
- `get <key>` — prints the stored value or `not found`
- `del <key>` — deletes a key (`ok` or `not found`)
- `size` — prints the current number of stored keys
- `stats` — prints `hits=<n> misses=<n> evictions=<n>`
- `exit` — exits the program

## Design

`KVStore` pairs two data structures kept strictly in sync:

- **Hash map (`std::unordered_map<std::string, Node*>`)** — maps each key directly to its list node pointer for average `O(1)` lookup.
- **Hand-written doubly linked list with dummy `head_` and `tail_` sentinels** — tracks recency from most recently used (`head_->next`) to least recently used (`tail_->prev`). Because the sentinels never store keys, every real node always has non-null neighbors on both sides, removing empty/single-node special cases from `unlink` and `push_front`.

### Invariants

1. Every key in `map_` has exactly one `Node` in the list, and that node's key is in `map_`.
2. `head_->next` is the most recently used key; `tail_->prev` is the least recently used key.
3. `size()` equals `map_.size()` at every moment.
4. A store at capacity evicts `tail_->prev` before inserting a new key.

### Why reordering and eviction are `O(1)`

- **Reordering (`get` and update `put`):** The map lookup returns `Node*` directly, so `move_to_front(node)` detaches (`unlink`, 2 pointer writes) and re-inserts at the front (`push_front`, 4 pointer writes) in `O(1)` with zero heap allocations.
- **Eviction:** The victim is always `tail_->prev` (one dereference, no list scan). Each `Node` stores its `key` alongside its `value`, so `map_.erase(victim->key)` removes it in average `O(1)` without searching the map.
- **Ownership:** Copy construction and copy assignment are deleted (`= delete`) to prevent double-frees on owned raw pointers. `clear()` deletes all data nodes and relinks the sentinels; `~KVStore()` calls `clear()` and then frees `head_` and `tail_`.

## Complexity

| Operation | Average Time | Space |
| --- | --- | --- |
| `get` | O(1) | O(1) |
| `put` | O(1) | O(1) |
| `erase` | O(1) | O(1) |
| `size` | O(1) | O(1) |
| `stats` | O(1) | O(1) |

Total memory usage is O(capacity). Hash table operations are O(n) in the worst case on collisions.

## Tests

```sh
make test
```

Builds and runs `test_list` and `test_kv`.

Memory error check (macOS `clang++`):

```sh
clang++ -std=c++17 -g -O1 -Wall -Wextra -Wpedantic -fsanitize=address,undefined -fno-omit-frame-pointer -o test_kv_asan test_kv.cpp
./test_kv_asan
```

Leak check (separate non-ASan binary):

```sh
clang++ -std=c++17 -g -O0 -Wall -Wextra -Wpedantic -o test_kv_plain test_kv.cpp
leaks --atExit -- ./test_kv_plain
```

## Benchmark

Measured on an Apple Silicon MacBook Air (macOS, `clang++ -std=c++17 -O2`) via `make bench`:

- **Workload:** 1,000,000 pre-generated operations (`std::mt19937`, seed `42`), 70% `get` / 30% `put`, 80/20 hot-cold split across 2,000 keys (800 hot, 1,200 cold) at capacity `1,000`
- **Elapsed time:** `27.16 ms` (`0.0272 s`, timed strictly over the operation loop with `std::chrono::steady_clock`)
- **Throughput:** `36,819,812 ops/s` (~36.8M ops/sec)
- **Hit rate:** `78.48%` (`549,286` hits, `150,611` misses)
- **Evictions:** `63,821`

Reproduce locally:

```sh
make bench
```

## Limits

- **Single-process and single-threaded:** Not thread-safe; concurrent access would race on `map_` and list pointers (making it thread-safe would require a mutex or key-hash sharding).
- **In-memory only:** No disk persistence; all entries are lost when the process exits (persistence would require shutdown snapshots, an append-only log, or a Bitcask-style log).
- **No TTL expiration:** Entries stay in the cache until explicitly removed with `del` or evicted by LRU capacity.
- **Fixed capacity:** Capacity is fixed at construction (`> 0`) and cannot be resized at runtime.
