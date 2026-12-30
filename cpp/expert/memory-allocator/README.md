# First-fit memory allocator

The example manages 1,024 bytes. Each allocation takes the first free span that fits and splits off the unused suffix. Freeing a block joins it with any free neighbors, so a later request can use the combined space.

## Try the fragmentation case

Allocate 320, 384 and 320 bytes. Free the two outer blocks. There are now 640 bytes free, but the largest gap is only 320 bytes. A request for 512 bytes fails until the middle block is also released.

## Run locally

```sh
c++ -std=c++17 main.cpp -o main
./main
c++ -std=c++17 test.cc -o allocator-test
./allocator-test
```

The example allocates 100 bytes at offset 0 and 200 at offset 100. Releasing the first block lets a 50-byte allocation reuse offset 0. After the live blocks are released, a single allocation can take the entire arena.

## Browser build

The same header drives the native executable and the browser visualization. With Zig 0.13.0 available, run the following from this directory.

```sh
sh build-wasm.sh allocator.wasm
```

The WebAssembly interface exposes offsets and block metadata. A failed allocation returns −1. The module imports no host functions. Each fresh instance starts with an empty arena.

## Limits

The constructor accepts a size of 1 to 1,024 bytes. Invalid sizes leave the arena empty. The implementation reserves space for one metadata entry per possible byte, uses a linear search and offers byte alignment only. It is a single-threaded teaching example. A released pointer must never be reused, even when a new allocation happens to reuse the same address.
