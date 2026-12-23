#include "kv_store.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    // Test 1: Miss on empty store
    {
        KVStore kv(2);
        std::string val;
        [[maybe_unused]] bool found = kv.get("missing", val);
        assert(!found);
    }

    // Test 2: Basic put and get
    {
        KVStore kv(2);
        std::string val;
        kv.put("a", "1");
        [[maybe_unused]] bool found = kv.get("a", val);
        assert(found && val == "1");
    }

    // Test 3: Overwrite existing key updates value, avoids duplicates, and moves to front
    {
        KVStore kv(2);
        std::string val;
        kv.put("a", "1");
        kv.put("a", "99");
        assert(kv.size() == 1);
        [[maybe_unused]] bool found = kv.get("a", val);
        assert(found && val == "99");

        kv.put("b", "2");
        kv.put("a", "100");
        assert(kv.size() == 2);
        kv.put("c", "3");
        assert(kv.size() == 2);
        found = kv.get("a", val);
        assert(found && val == "100");
        found = kv.get("b", val);
        assert(!found);
        found = kv.get("c", val);
        assert(found && val == "3");
    }

    // Test 4: get() refreshes recency
    {
        KVStore kv(2);
        std::string val;
        kv.put("a", "1");
        kv.put("b", "2");
        [[maybe_unused]] bool found = kv.get("a", val);
        assert(found);
        kv.put("c", "3");
        found = kv.get("a", val);
        assert(found);
        found = kv.get("b", val);
        assert(!found);
        found = kv.get("c", val);
        assert(found);
        assert(kv.size() == 2);
    }

    // Test 5: Full store evicts least recently used entry
    {
        KVStore kv(2);
        std::string val;
        kv.put("first", "1");
        kv.put("second", "2");
        kv.put("third", "3");
        [[maybe_unused]] bool found = kv.get("first", val);
        assert(!found);
        found = kv.get("second", val);
        assert(found);
        found = kv.get("third", val);
        assert(found);
    }

    // Test 6: erase() and re-insert
    {
        KVStore kv(2);
        std::string val;
        kv.put("a", "1");
        [[maybe_unused]] bool erased = kv.erase("a");
        assert(erased);
        [[maybe_unused]] bool found = kv.get("a", val);
        assert(!found);
        assert(kv.size() == 0);
        kv.put("a", "2");
        found = kv.get("a", val);
        assert(found && val == "2");
        assert(kv.size() == 1);
    }

    // Test 7: stats() tracks hits, misses, and evictions; erase() does not increment evictions
    {
        KVStore kv(2);
        std::string val;
        kv.put("a", "1");
        kv.put("b", "2");

        [[maybe_unused]] bool found = kv.get("a", val);
        assert(found && val == "1");
        found = kv.get("missing", val);
        assert(!found);

        kv.put("c", "3");
        [[maybe_unused]] bool erased = kv.erase("a");
        assert(erased);
        erased = kv.erase("a");
        assert(!erased);
        found = kv.get("a", val);
        assert(!found);
        found = kv.get("c", val);
        assert(found && val == "3");

        [[maybe_unused]] Stats s = kv.stats();
        assert(s.hits == 2);
        assert(s.misses == 2);
        assert(s.evictions == 1);
        assert(kv.size() == 1);
    }

    std::cout << "All 7 tests passed.\n";
    return 0;
}
