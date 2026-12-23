CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
TARGET := kv_store

$(TARGET): main.cpp kv_store.hpp
	$(CXX) $(CXXFLAGS) -o $@ $<

test_list: test_list.cpp list.hpp
	$(CXX) $(CXXFLAGS) -o $@ $<

test_kv: test_kv.cpp kv_store.hpp
	$(CXX) $(CXXFLAGS) -o $@ $<

test: test_list test_kv
	./test_list
	./test_kv

benchmark: benchmark.cpp kv_store.hpp
	$(CXX) $(CXXFLAGS) -O2 -o $@ $<

bench: benchmark
	./benchmark

clean:
	rm -rf $(TARGET) main test_list test_kv test_kv_asan test_kv_plain benchmark *.dSYM

.PHONY: test bench clean
