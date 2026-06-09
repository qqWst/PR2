#include "include/modAndBinMod.h"

bool isPrime(uint64_t modulo) {
    for (int divisor = 2; divisor <= sqrt(modulo); divisor++) {
        if (!(modulo % divisor)) return false;
    }
    return true;
}

uint64_t mod(uint64_t base, uint64_t power, uint64_t modulo) {
    base %= modulo;
    power %= modulo - 1;
    uint64_t result = 1;

    for (int i = 0; i < power; ++i) {
        result *= base;
        result %= modulo;
    }
    return result;
}

uint64_t binMod(uint64_t base, uint64_t power, uint64_t modulo) {
    base %= modulo;
    power %= modulo - 1;
    uint64_t result = 1;

    while (power > 0) {
        if (power & 1) {result = (result * base) % modulo;}

        base = (base * base) % modulo;
        power >>= 1;
    }
    return result;
}