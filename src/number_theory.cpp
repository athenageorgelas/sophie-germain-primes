#include "number_theory.hpp"

#include <stdexcept>

bool prime_or_not(int n) {

    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (int d = 3; d <= n / d; d += 2) {
        if (n % d == 0) return false;
    }

    return true;
}

bool is_sophie_germain_prime(int p) {
    return p <= MAX_PRIME_LIMIT && prime_or_not(p) && prime_or_not(2 * p + 1);
}

PrimeStatistics count_primes(int nums){

    if (nums < 1 || nums > MAX_PRIME_LIMIT) {
        throw std::invalid_argument("Limit outside supported range");
    }
    PrimeStatistics stats;

    for (int n = 1; n <= nums; n++){
        bool is_prime = prime_or_not(n);

        if (is_prime){
            stats.prime_count++;
            if (is_sophie_germain_prime(n)){
                stats.sg_prime_count++;
            }
        }
    }
    return stats;
}

int mod_power(int base, int exponent, int modulus) {

    if (modulus <= 0 || exponent < 0) {
        throw std::invalid_argument("Invalid modulus or exponent");
    }

    long long result = 1 % modulus;
    long long b = (static_cast<long long>(base) % modulus + modulus) % modulus;

    while (exponent > 0) {

        // If the exponent is odd, multiply into the result
        if (exponent % 2 == 1) {
            result = (result * b) % modulus;
        }

        // Square the base, reducing modulo modulus
        b = (b * b) % modulus;

        // Integer division by 2
        exponent /= 2;
    }

    return static_cast<int>(result);
}
