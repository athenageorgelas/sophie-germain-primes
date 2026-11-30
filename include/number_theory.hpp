#pragma once

#include <limits>

constexpr int MAX_PRIME_LIMIT = (std::numeric_limits<int>::max() - 1) / 2;

struct PrimeStatistics {
    int prime_count = 0;
    int sg_prime_count = 0;
};

bool prime_or_not(int n);
bool is_sophie_germain_prime(int p);
PrimeStatistics count_primes(int nums);
int mod_power(int base, int exponent, int modulus);
