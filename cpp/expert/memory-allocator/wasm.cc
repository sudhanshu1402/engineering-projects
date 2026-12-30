#include "allocator.hpp"

static SimpleAllocator arena(SimpleAllocator::capacity);

extern "C" {
int reserve(unsigned bytes) {
    auto ptr = static_cast<char*>(arena.allocate(bytes));
    return ptr ? static_cast<int>(ptr - arena.data()) : -1;
}
int release(unsigned offset) {
    return offset < arena.capacity && arena.deallocate(arena.data() + offset);
}
unsigned blockCount() { return arena.blockCount(); }
unsigned blockSize(unsigned i) {
    const auto* b = arena.block(i);
    return b ? b->size : 0;
}
int isFree(unsigned i) {
    const auto* b = arena.block(i);
    return b && b->free;
}
}
