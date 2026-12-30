#include "allocator.hpp"
#include <cassert>
#include <random>
#include <vector>

static void checkLayout(const SimpleAllocator& arena) {
    unsigned end = 0;
    bool previousFree = false;
    for (unsigned i = 0; i < arena.blockCount(); ++i) {
        auto b = arena.block(i);
        assert(b && b->size > 0 && b->offset == end);
        assert(!(b->free && previousFree));
        previousFree = b->free;
        end += b->size;
    }
    assert(end == 1024 && !arena.block(arena.blockCount()));
}
int main() {
    SimpleAllocator a(1024);
    assert(!a.allocate(0) && !a.allocate(1025));
    assert(!a.deallocate(nullptr) && !a.deallocate(&a));
    auto p = a.allocate(100);
    auto q = a.allocate(200);
    assert(p == a.data() && q == a.data() + 100);
    assert(!a.deallocate(a.data() + 1));
    assert(a.deallocate(p) && !a.deallocate(p));
    assert(a.allocate(50) == p);
    assert(a.deallocate(q));
    assert(a.deallocate(p));
    assert(a.blockCount() == 1);
    auto left = a.allocate(320);
    auto middle = a.allocate(384);
    auto right = a.allocate(320);
    assert(left && middle && right);
    assert(a.deallocate(left) && a.deallocate(right));
    assert(!a.allocate(512));
    assert(a.deallocate(middle) && a.blockCount() == 1);
    assert(a.allocate(1024) == a.data() && !a.allocate(1));
    assert(a.deallocate(a.data()));
    for (unsigned i = 0; i < 1024; ++i) assert(a.allocate(1) == a.data() + i);
    for (unsigned i = 0; i < 1024; ++i) assert(a.deallocate(a.data() + i));
    std::mt19937 random(42);
    std::vector<void*> used;
    for (int i = 0; i < 5000; ++i) {
        if (!used.empty() && random() % 2) {
            auto idx = random() % used.size();
            assert(a.deallocate(used[idx]));
            used.erase(used.begin() + idx);
        } else if (auto ptr = a.allocate(1 + random() % 128)) {
            used.push_back(ptr);
        }
        checkLayout(a);
    }
    for (auto ptr : used) assert(a.deallocate(ptr));
    assert(a.blockCount() == 1 && a.block(0)->size == 1024);
}
