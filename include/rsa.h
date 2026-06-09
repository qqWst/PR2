#ifndef RSA_H
#define RSA_H
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>
#include <locale>

uint64_t gcd(uint64_t a, uint64_t b);

std::vector<uint64_t> encrypt(std::string text, uint64_t e, uint64_t n);
std::string decrypt(std::vector<uint64_t> text, uint64_t d, uint64_t n);

#endif