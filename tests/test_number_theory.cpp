#include "number_theory.hpp"

#include <iostream>
#include <set>
#include <stdexcept>

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    check(!prime_or_not(-7) && !prime_or_not(0) && !prime_or_not(1), "Nonprime boundary cases");
    check(prime_or_not(2) && prime_or_not(97) && !prime_or_not(49), "Primality");
    check(is_sophie_germain_prime(2) && is_sophie_germain_prime(3) && is_sophie_germain_prime(23), "Known SG primes");
    check(!is_sophie_germain_prime(7) && !is_sophie_germain_prime(9), "Non-SG inputs");
    check(!is_sophie_germain_prime(MAX_PRIME_LIMIT + 1), "Overflow guard");
    auto stats = count_primes(100);
    check(stats.prime_count == 25 && stats.sg_prime_count == 10, "Counts through 100");
    check(count_primes(1).prime_count == 0, "Count through 1");
    check(mod_power(2, 10, 17) == 4, "Modular exponentiation");
    check(mod_power(-2, 3, 7) == 6 && mod_power(5, 0, 1) == 0, "Modular edge cases");
    for (int p : {3, 5, 11, 23, 29, 41, 53, 83, 89}) {
        int q = 2 * p + 1;
        std::set<int> residues;
        for (int a = 0; a < q; ++a) residues.insert(mod_power(a, p, q));
        check(residues == std::set<int>{0, 1, q - 1}, "Safe-prime residue property");
        for (int x : {1, q - 1}) {
            for (int y : {1, q - 1}) {
                int sum = (x + y) % q;
                check(sum != 1 && sum != q - 1, "Nonzero-residue obstruction");
            }
        }
    }
    std::cout << "All number theory tests passed.\n";
}
