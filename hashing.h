#ifndef HASHING_H
#define HASHING_H

#include <string>

// Convert a three-letter country code (all uppercase) into a numeric value using base-26.
unsigned int computeW(const std::string &code);

// Primary hash function: returns H1(W) = W mod 512.
int H1(unsigned int W);

// Secondary hash function: returns H2(W) = (floor(W / 512) mod 512).
// If H2(W) is even, add 1 so that the value is odd.
int H2(unsigned int W);

#endif
