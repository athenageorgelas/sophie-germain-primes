# Sophie Germain Primes

An interactive C++ exploration of Sophie Germain primes, their numerical distributions, modular arithmetic, and their connection to Fermat's Last Theorem.

## Overview

Developed as part of an undergraduate History of Mathematics project, this program connects Sophie Germain's work in number theory with computational experimentation. It explores the distribution of a special class of primes, visualizes their arrangement in two-dimensional grids, and uses modular exponentiation to investigate an argument underlying Germain's theorem.

The goal is educational: to make abstract number-theoretic reasoning accessible through an interactive computational demonstration.

## Features

- **Prime distribution:** identify and count primes and Sophie Germain primes up to a user-selected bound, and compare their proportions.
- **Rectangular visualization:** display primes, Sophie Germain primes, or both on a configurable terminal grid.
- **Spiral visualization:** arrange integers along a square spiral and highlight the two prime classes. This is an exploratory view, not a statistical test of geometric patterns.
- **Modular arithmetic:** compute all p-th power residues modulo the safe prime `q = 2p + 1` using exponentiation by squaring.
- **Interactive mathematical demonstration:** walk through the modular obstruction that is part of the argument behind Sophie Germain's theorem.

## Mathematical background

### Sophie Germain primes and safe primes

A prime $p$ is a Sophie Germain prime if $q=2p+1$ is also prime. The corresponding $q$ is called a safe prime.

For example, $p=11$ is a Sophie Germain prime because $2(11)+1=23$ is prime. The distribution module includes $p=2$; the Fermat demonstration uses only odd Sophie Germain primes.

### Modular arithmetic and Fermat's Last Theorem

Let $p$ be an odd Sophie Germain prime and let $q=2p+1$. By Fermat's Little Theorem, for any integer $a$ not divisible by $q$,

$$a^{q-1}\equiv 1\pmod q.$$

Since $q-1=2p$,

$$(a^p-1)(a^p+1)\equiv 0\pmod q.$$

Because $q$ is prime, $a^p\equiv 1$ or $-1\pmod q$. If $q\mid a$, the residue is zero. Thus the set of possible p-th power residues modulo $q$ is exactly $\{0,1,-1\}$ (all three occur at $a=0,1,-1$ because $p$ is odd).

Suppose positive integers $x,y,z$ satisfy

$$x^p+y^p=z^p.$$

If none is divisible by $q$, the two residues on the left are each $1$ or $-1$. Their sum is one of $-2,0,2$, whereas the right-hand residue is $1$ or $-1$. Since $q\ge 7$, these sets are disjoint modulo $q$. This is a contradiction, so

$$q\mid xyz.$$

**Scope of the demonstration:** Germain's theorem for an odd Sophie Germain prime gives the further conclusion $p\mid xyz$, thereby ruling out Case I (in which $p$ divides none of $x,y,z$). The program demonstrates the auxiliary-prime obstruction $q\mid xyz$, not the complete proof of $p\mid xyz$ or of Fermat's Last Theorem.

## Build and run

Requires a C++17 compiler. No third-party C++ libraries are required.

### Option 1: Compile directly (macOS/Linux)

From the repository root:

```bash
c++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp src/number_theory.cpp -o sophie_germain
./sophie_germain
```

### Option 2: CMake

Requires CMake 3.16 or later.

```bash
cmake -S . -B build
cmake --build build
./build/sophie_germain
```

For Windows multi-configuration builds, the executable may be in `build/Debug/` or `build/Release/`.

If your terminal does not support ANSI colors, run with `--no-color`, for example:

```bash
./build/sophie_germain --no-color
```

The grid also uses `*` and `+` markers to identify highlighted primes without color. In the combined view, `*` denotes a Sophie Germain prime and `+` denotes another prime.

## Example results

For a distribution bound of 100:

| Quantity | Result |
|---|---:|
| Number of primes | 25 |
| Number of Sophie Germain primes | 10 |
| Proportion of integers from 1 to 100 that are prime | 0.25 |
| Proportion that are Sophie Germain primes | 0.10 |
| Percentage of primes that are Sophie Germain primes | 40% |

For the modular demonstration with $p=5$ and $q=11$:

```text
  a     0  1   2  3  4  5   6   7   8  9  10
  a^5   0  1  10  1  1  1  10  10  10  1  10  (mod 11)

  DISTINCT RESIDUES FOUND: {0, 1, 10}
```

The residue `10` represents `-1 mod 11`, illustrating the predicted three-element residue set.

## Implementation

| Component | Method |
|---|---|
| Primality testing | Trial division up to the square root, skipping even divisors after checking 2 |
| Sophie Germain primality | Test both $p$ and $2p+1$ |
| Prime statistics | Iterate through integers from 1 to the selected upper bound |
| Modular exponentiation | Repeated squaring with modular reduction; logarithmic in the exponent |
| Spiral | Fill a square grid layer by layer with descending integers |

The current terminal interface limits grid and spiral bounds to 10,000 and the demonstration exponent to 1,000 to keep output manageable. Trial division is appropriate for these educational examples but is not intended for large-scale prime searches or production cryptography.

## Repository structure

```text
sophie-germain-primes/
├── README.md
├── CMakeLists.txt
├── .gitignore
├── include/
│   └── number_theory.hpp
├── src/
│   ├── main.cpp
│   └── number_theory.cpp
└── tests/
    └── test_number_theory.cpp
```

## Tests

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Tests cover primality, Sophie Germain prime identification, known prime counts, modular exponentiation, and the safe-prime residue property for several small examples. Finite computational checks illustrate the mathematical argument; they are not a general proof.

## Potential extensions

- Compare empirical Sophie Germain prime counts with conjectural asymptotic estimates over larger intervals.
- Export spiral visualizations as SVG images.
- Investigate the relationship between the power map on $(\mathbb{Z}/q\mathbb{Z})^\times$ and the group structure of nonzero residues.

## Author

Athena Georgelas — B.S. Mathematics, Virginia Tech.

**AI support was used in the latter half of this README to formalize computational instructions for users and throughout for formatting**
