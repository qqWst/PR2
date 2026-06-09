#ifndef CONFRACTION_H
#define CONFRACTION_H
#include <iostream>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <locale>

std::vector<uint64_t> getContinuedFraction(uint64_t A, uint64_t B);

bool solveDiophantine(uint64_t A, uint64_t B, uint64_t D, int64_t& a, int64_t& b);

#endif