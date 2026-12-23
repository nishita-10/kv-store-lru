#include "kv_store.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    std::string val;

    {
        KVStore kv(2);
        assert(!kv.get("missing", val));
    }

    {
        KVStore kv(2);
        kv.put("a", "1");
        assert(kv.get("a", val) && val == "1");
    }

    {
        KVStore kv(2);
        kv.put("a", "1");
        kv.put("a", "99");
        assert(kv.size() == 1);
        assert(kv.get("a", val) && val == "99");
    }

    {
        KVStore kv(2);
        kv.put("a", "1");
        kv.put("b", "2");
        assert(kv.get("a", val));
        kv.put("c", "3");
        assert(kv.get("a", val));
        assert(!kv.get("b", val));
        assert(kv.get("c", val));
        assert(kv.size() == 2);
    }

    {
        KVStore kv(2);
        kv.put("first", "1");
        kv.put("second", "2");
        kv.put("third", "3");
        assert(!kv.get("first", val));
        assert(kv.get("second", val));
        assert(kv.get("third", val));
    }

    {
        KVStore kv(2);
        kv.put("a", "1");
        assert(kv.erase("a"));
        assert(!kv.get("a", val));
        assert(kv.size() == 0);
        kv.put("a", "2");
        assert(kv.get("a", val) && val == "2");
        assert(kv.size() == 1);
    }

    std::cout << "All 6 tests passed.\n";
    return 0;
}