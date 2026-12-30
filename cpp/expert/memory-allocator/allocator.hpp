#pragma once

class SimpleAllocator {
public:
    static constexpr unsigned capacity = 1024;

    struct Block {
        unsigned offset;
        unsigned size;
        bool free;
    };

    explicit constexpr SimpleAllocator(unsigned bytes)
        : memory{}, blocks{}, count(0) {
        if (bytes && bytes <= capacity) {
            blocks[count++] = {0, bytes, true};
        }
    }

    SimpleAllocator(const SimpleAllocator&) = delete;
    SimpleAllocator& operator=(const SimpleAllocator&) = delete;

    unsigned blockCount() const { return count; }

    const Block* block(unsigned i) const {
        return i < count ? &blocks[i] : nullptr;
    }

    char* data() { return memory; }

    void* allocate(unsigned bytes) {
        if (!bytes) return nullptr;
        for (unsigned i = 0; i < count; ++i) {
            Block& b = blocks[i];
            if (!b.free || b.size < bytes) continue;
            if (b.size > bytes) {
                // Every block owns at least one byte, so a split always fits.
                for (unsigned j = count; j > i + 1; --j) blocks[j] = blocks[j - 1];
                blocks[i + 1] = {b.offset + bytes, b.size - bytes, true};
                ++count;
                b.size = bytes;
            }
            b.free = false;
            return memory + b.offset;
        }
        return nullptr;
    }

    bool deallocate(void* ptr) {
        for (unsigned i = 0; i < count; ++i) {
            if (memory + blocks[i].offset != ptr || blocks[i].free) continue;
            blocks[i].free = true;
            if (i + 1 < count && blocks[i + 1].free) mergeNext(i);
            if (i && blocks[i - 1].free) mergeNext(i - 1);
            return true;
        }
        return false;
    }

private:
    char memory[capacity];
    Block blocks[capacity];
    unsigned count;

    void mergeNext(unsigned i) {
        blocks[i].size += blocks[i + 1].size;
        for (unsigned j = i + 1; j + 1 < count; ++j) blocks[j] = blocks[j + 1];
        --count;
    }
};
