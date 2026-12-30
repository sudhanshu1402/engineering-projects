#include "allocator.hpp"
#include <iostream>

int main() {
    SimpleAllocator allocator(1024);
    auto reserve = [&](unsigned size) {
        char* ptr = static_cast<char*>(allocator.allocate(size));
        if (ptr) std::cout << "Allocated " << size << " bytes at offset "
                           << ptr - allocator.data() << '\n';
        else std::cout << "Allocation failed\n";
        return ptr;
    };

    auto first = reserve(100);
    auto second = reserve(200);
    allocator.deallocate(first);
    auto third = reserve(50);
    allocator.deallocate(second);
    allocator.deallocate(third);
    return reserve(1024) ? 0 : 1;
}
