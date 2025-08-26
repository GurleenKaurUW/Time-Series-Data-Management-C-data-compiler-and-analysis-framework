#include "hashing.h"

// Computes a hash key (W) from the given code string using a base-26 system.
// Each character is treated as a value between 0 and 25 (A = 0, B = 1, ..., Z = 25).
unsigned int computeW(const std::string &code) {
    unsigned int W = 0;
    for (char c : code) {
        W = W * 26 + (c - 'A'); // Convert character to value and update W.
    }
    return W;
}

// Primary hash function (H1) using modulo operation.
// Returns an index in the range [0, 511] for a table size of 512.
int H1(unsigned int W) {
    return W % 512;  // m = 512 as per project specification.
}

// Secondary hash function (H2) for double hashing to resolve collisions.
// Ensures the value is odd to avoid clustering issues.
int H2(unsigned int W) {
    int h = (W / 512) % 512;
    // Ensure the secondary hash value is odd.
    if (h % 2 == 0) {
        h++;
    }
    return h;
}
