# Sophie Germain Primes

An interactive C++ exploration of Sophie Germain primes, their distribution, modular arithmetic, and their connection to Fermat's Last Theorem.

Developed as part of an undergraduate History of Mathematics project at Virginia Tech, this program combines historical mathematical research with computational experimentation.

## Features

- Identify and compare the distributions of primes and Sophie Germain primes.
- Visualize primes on rectangular grids and square spirals.
- Compute modular power residues using repeated squaring.
- Explore the modular arithmetic underlying Sophie Germain's theorem through an interactive demonstration.

## Mathematical Background

A prime $p$ is a Sophie Germain prime if $q=2p+1$ is also prime. The corresponding $q$ is called a safe prime.

For an odd Sophie Germain prime $p$, Fermat's Little Theorem gives

$$a^{2p}\equiv 1\pmod q$$

for any integer $a$ not divisible by $q$. Consequently,

$$(a^p-1)(a^p+1)\equiv 0\pmod q.$$

Since $q$ is prime, the possible $p$-th power residues modulo $q$ are exactly $0$, $1$, and $-1$.

Suppose positive integers $x,y,z$ satisfy

$$x^p+y^p=z^p.$$

If none is divisible by $q$, the sum of two nonzero $p$-th power residues cannot equal another nonzero $p$-th power residue modulo $q$. Therefore,

$$q\mid xyz.$$

The program demonstrates this auxiliary-prime obstruction underlying Sophie Germain's theorem, rather than the complete proof of the theorem or Fermat's Last Theorem.

## Build and Run

Requires a C++17 compiler. No external libraries are required.

Compile directly:

```bash
c++ -std=c++17 -O2 -Iinclude src/main.cpp src/number_theory.cpp -o sophie_germain
./sophie_germain
```

Alternatively, using CMake:

```bash
cmake -S . -B build
cmake --build build
./build/sophie_germain
```

Run tests after building with CMake:

```bash
ctest --test-dir build --output-on-failure
```

Use the `--no-color` flag to disable terminal colors.

## Author

Athena Georgelas — B.S. Mathematics, Virginia Tech.

AI assistance was used to edit and format this README and document build and usage instructions.
