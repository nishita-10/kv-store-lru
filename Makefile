CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
TARGET := kv_store

$(TARGET): main.cpp kv_store.hpp
	$(CXX) $(CXXFLAGS) -o $@ $<

test_kv: test_kv.cpp kv_store.hpp
	$(CXX) $(CXXFLAGS) -o $@ $<

test: test_kv
	./test_kv

benchmark: benchmark.cpp kv_store.hpp
	$(CXX) $(CXXFLAGS) -O2 -o $@ $<

bench: benchmark
	./benchmark

clean:
	rm -rf $(TARGET) main test_kv test_kv_asan test_kv_plain benchmark *.dSYM

.PHONY: test bench clean
