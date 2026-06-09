#ifndef MOD_H
#define MOD_H
#include <iostream>
#include <cstdint>
#include <cmath>
#include <locale>

bool isPrime(uint64_t modulo);
uint64_t mod(uint64_t base, uint64_t power, uint64_t modulo);
uint64_t binMod(uint64_t base, uint64_t power, uint64_t modulo);

#endif