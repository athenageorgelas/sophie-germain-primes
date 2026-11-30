#include "number_theory.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// ANSI terminal styling; --no-color disables escape sequences.
const char* BLUE = "\033[44;30m";
const char* MAGENTA = "\033[45;30m";
const char* WHITE = "\033[47;30m";
const char* PURPLE = "\033[38;2;180;140;255m";
const char* BOLD = "\033[1m";
const char* RESET = "\033[0m";

// Practical limits on terminal output, not mathematical limits.
constexpr int MAX_GRID_LIMIT = 10000;
constexpr int MAX_RESIDUE_PRIME = 1000;

void disable_color() {
    BLUE = MAGENTA = WHITE = PURPLE = BOLD = RESET = "";
}

int read_integer(const string& prompt, int minimum, int maximum) {
    string line;
    while (true) {
        cout << prompt << " [" << minimum << "-" << maximum << "]: " << flush;
        if (!getline(cin, line)) throw runtime_error("Input ended.");
        istringstream input(line);
        int value;
        char extra;
        if (input >> value && !(input >> extra) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Please enter a valid integer in the displayed range.\n";
    }
}

void pause_for_enter(const string& prompt) {
    cout << '\n' << prompt << flush;
    string line;
    if (!getline(cin, line)) throw runtime_error("Input ended.");
}

void form_spiral(int size){
    // Round up to the nearest square grid; pad unused outer cells with zero.

    int n = sqrt(size);

    while (n*n < size){
        n++;
    }

    int count = n*n - size;

    // Initialize the grid.

    vector<vector<int>> spiral(n, vector<int>(n, 0));

    //Starting on the outer edge, we will fill in starting with size.
    int l = 0; // Current outer layer
    while (size >= 1){

        for (int i = l; i < n-l; i++){ //first row
            if (count != 0){
                spiral[l][i] = 0;
                count--;
            }
            else{
                spiral[l][i] = size--;
            }

        }
        for (int j = l+1; j < n-l; j++){ //last col
            if (count != 0){
                spiral[j][n-l-1] = 0;
                count--;
            }
            else{
               spiral[j][n-l-1] = size--;
            }

        }
        for (int i = n-l-2; i >= l; i--){ //last row
            if (count != 0){
                spiral[n-1-l][i] = 0;
                count--;
            }
            else{
                spiral[n-1-l][i] = size--;
            }
        }
        for (int i = n-l-2; i > l; i--){
            if (count != 0){
                spiral[i][l] = 0;
                count--;
            }
            else{
                spiral[i][l] = size--;
            }
        }
        l++;
    }
    // Render the completed grid according to primality.
    vector<vector<string>> printer(n, vector<string>(n, " "));
    for (int i = 0; i < n; i++) /*This loop will print the array in matrix format*/
    {
        for (int j = 0; j < n; j++) {
            const char* face = WHITE;
            bool is_prime = prime_or_not(spiral[i][j]);
            bool is_sg = is_sophie_germain_prime(spiral[i][j]);
            if (spiral[i][j] == 0){
                face = RESET;
            }
            else if (is_sg){
                printer[i][j] = "*";
                face = MAGENTA;
            }
            else if (is_prime){
                printer[i][j] = "+";
                face = BLUE;
            }
            else{
                printer[i][j] = " ";
            }
            cout << face << setw(3) << printer[i][j] << RESET;
        }
        cout << endl;
    }

}

void form_visual(int limit, int width, int display_mode) {

    string names[] = {
        "primes",
        "Sophie Germain primes",
        "other primes (+, blue) and Sophie Germain primes (*, purple)"
    };

    cout << endl << BOLD << PURPLE
         << "Here is the distribution of "
         << names[display_mode - 1]
         << RESET << endl << endl;

    int count = 1;

    while (count <= limit) {

        for (int j = 0; j < width && count <= limit; j++) {

            // Reset color for EVERY tile
            const char* face = WHITE;

            bool is_prime = prime_or_not(count);
            bool is_sg = is_sophie_germain_prime(count);

            if (display_mode != 1 && is_sg) {
                face = MAGENTA;
            }
            else if (display_mode != 2 && is_prime) {
                face = BLUE;
            }

            char marker = ' ';
            if (display_mode != 1 && is_sg) marker = '*';
            else if (display_mode != 2 && is_prime) marker = '+';
            cout << face << marker << setw(5) << count << ' ' << RESET;

            count++;
        }

        // Move to the next row
        cout << '\n';
    }

    // Separate the diagram from statistics
    cout << '\n';
}

void print_stats(int limit, PrimeStatistics stats, int display_mode) {

    double prime_dist =
        static_cast<double>(stats.prime_count) / limit;

    double sg_prime_dist =
        static_cast<double>(stats.sg_prime_count) / limit;

    if (display_mode == 1 || display_mode == 3) {

        cout << "Number of primes: " << stats.prime_count << '\n';
        cout << "The proportion of primes is "
             << prime_dist << endl;
    }

    if (display_mode == 2 || display_mode == 3) {

        cout << "Number of Sophie Germain primes: " << stats.sg_prime_count << '\n';
        cout << "The proportion of Sophie Germain primes is "
             << sg_prime_dist << endl;

        if (stats.prime_count > 0) {

            double sg_percentage =
                100.0 * stats.sg_prime_count / stats.prime_count;

            cout << "Percentage of primes that are SG primes: "
                 << sg_percentage << "%" << endl;
        }
    }
}

void display_menu(){

    cout <<"Display only primes (1)" << endl
    <<"Display only Sophie Germain primes (2)" << endl
    <<"Display both (3)" << endl
    <<"I want to show all three versions (4)" << endl;

}

void print_sophie_germains_theorem() {

    cout << PURPLE << BOLD;
    cout << "══════════════════════════════════════\n";
    cout << "       SOPHIE GERMAIN'S THEOREM\n";
    cout << "══════════════════════════════════════\n";
    cout << RESET;

    cout << "\nLet p be an odd Sophie Germain prime and x, y, z positive integers.\n";
    cout << "Then:\n\n";

    cout << "    x^p + y^p = z^p  =>  p divides at least one of x, y, or z\n\n";

}

void display_residues(int p, int q) {

    set<int> residues;

    cout << "\n" << PURPLE << BOLD;
    cout << "========================================\n";
    cout << "       EXPLORING MODULAR RESIDUES\n";
    cout << "========================================\n";
    cout << RESET << "\n";

    cout << "Let's calculate a^" << p << " (mod " << q << ")\n";
    cout << "for every integer a from 0 to " << q - 1 << ".\n\n";

    // Display four calculations per row
    for (int a = 0; a < q; a++) {

        int remainder = mod_power(a, p, q);

        // Store each distinct residue
        residues.insert(remainder);

        cout << "  " << setw(3) << a
             << " -> " << setw(3) << remainder;

        if ((a + 1) % 4 == 0) {
            cout << '\n';
        }
    }

    if (q % 4 != 0) {
        cout << '\n';
    }

    cout << "\n" << PURPLE << BOLD;
    cout << "DISTINCT RESIDUES FOUND: {";

    bool first = true;

    for (int r : residues) {
        if (!first) cout << ", ";
        cout << r;
        first = false;
    }

    cout << "}\n" << RESET;

    cout << "\nWe found " << residues.size()
         << " distinct residues out of "
         << q << " possible values.\n";

    if (residues.size() == 3 &&
        residues.count(0) &&
        residues.count(1) &&
        residues.count(q - 1)) {

        cout << PURPLE << BOLD;
        cout << "\nExactly as predicted by Fermat's\n";
        cout << "Little Theorem: {0, 1, -1} (mod "
             << q << ")!\n";
        cout << RESET;
    }
}




void explore_germain_theorem(int p) {

    // Verify that p is an odd Sophie Germain prime.
    if (p <= 2 || !is_sophie_germain_prime(p)) {
        cout << "Please enter an odd Sophie Germain prime.\n";
        return;
    }

    int q = 2 * p + 1;

    cout << "\n" << BOLD << PURPLE;
    cout << "============================================\n";
    cout << "   SOPHIE GERMAIN & FERMAT'S LAST THEOREM\n";
    cout << "============================================\n";
    cout << RESET << "\n";

    cout << BOLD << "[1] OUR PRIMES" << RESET << "\n\n";

    cout << "  Sophie Germain prime: p = " << p << "\n";
    cout << "  Associated safe prime: q = 2p + 1 = " << q << "\n\n";

    cout << BOLD << "[2] FERMAT'S EQUATION" << RESET << "\n\n";

    cout << "  Suppose positive integers x, y, z satisfy:\n";
    cout << "     x^" << p << " + y^" << p
         << " = z^" << p << "\n\n";

    cout << "  We investigate this equation modulo " << q << ".\n\n";

    cout << BOLD << "[3] FERMAT'S LITTLE THEOREM" << RESET << "\n\n";

    cout << "  For prime q, if q does not divide a:\n";
    cout << "     a^(q-1) = 1 (mod q)\n\n";

    cout << "  Since q - 1 = 2p = " << 2*p << ":\n";
    cout << "     (a^" << p << ")^2 = 1 (mod " << q << ")\n\n";

    cout << "  Factoring the difference of squares:\n";
    cout << "     (a^" << p << " - 1)(a^" << p
         << " + 1) = 0 (mod " << q << ")\n\n";

    cout << "  Because q is prime, this implies:\n";
    cout << "     a^" << p << " = +1 or -1 (mod " << q << ")\n\n";

    cout << "  If q divides a, then a^" << p
         << " = 0 (mod " << q << ").\n\n";

    cout << PURPLE << BOLD;
    cout << "  Therefore, the only possible p-th power residues\n";
    cout << "  modulo " << q << " are {0, 1, " << q-1 << "}.\n";
    cout << RESET << "\n";

    // Computational demonstration: calculate every p-th power residue mod q.
    pause_for_enter("Press Enter to check this prediction computationally...");
    display_residues(p, q);

    pause_for_enter("Press Enter to see why this matters for Fermat's equation...");
    cout << "\n" << BOLD << "[4] TESTING FERMAT'S EQUATION" << RESET << "\n\n";

    cout << "  Assume q divides NONE of x, y, z.\n";
    cout << "  Then each p-th power is +1 or -1 (mod q).\n\n";

    cout << "  Possible sums for x^p + y^p:\n";
    cout << "     (+1) + (+1) = +2\n";
    cout << "     (+1) + (-1) =  0\n";
    cout << "     (-1) + (+1) =  0\n";
    cout << "     (-1) + (-1) = -2\n\n";

    cout << "  But z^" << p << " must be +1 or -1 (mod q).\n";
    cout << "  None of these sums is +1 or -1 (mod " << q << ")!\n\n";

    cout << BOLD << PURPLE;
    cout << "  CONTRADICTION!\n";
    cout << RESET << "\n";

    cout << BOLD << "[5] CONCLUSION" << RESET << "\n\n";

    cout << "  If a solution to Fermat's equation exists,\n";
    cout << "  at least one of x, y, z must be divisible by "
         << q << ".\n\n";

    cout << PURPLE << BOLD;
    cout << "  We have shown that q divides xyz.\n";
    cout << RESET << "\n";

    cout << "  But remember: Sophie Germain's theorem says\n";
    cout << "  that p must divide xyz!\n\n";

    cout << "  This modular argument is one part of her proof.\n";
    cout << "  Additional number-theoretic reasoning is needed to prove\n";
    cout << "  divisibility by p. This demonstration does not establish\n";
    cout << "  the full theorem.\n\n";

}

int main(int argc, char* argv[]) {
    if (argc == 2 && string(argv[1]) == "--no-color") {
        disable_color();
    } else if (argc != 1) {
        cerr << "Usage: " << argv[0] << " [--no-color]\n";
        return 1;
    }

    try {
        cout << BOLD << PURPLE << "Sophie Germain Primes" << RESET << "\n";
        cout << "An interactive exploration of computational number theory.\n";
        cout << "Legend: * Sophie Germain prime; + displayed prime.\n\n";
        print_sophie_germains_theorem();

        while (true) {
            cout << "\n1. Prime distribution grid and statistics\n"
                 << "2. Prime spiral\n"
                 << "3. Modular arithmetic and Fermat's Last Theorem\n"
                 << "4. Exit\n";
            int choice = read_integer("Choose an exploration", 1, 4);
            if (choice == 4) break;
            if (choice == 1) {
                int limit = read_integer("Upper bound", 1, MAX_GRID_LIMIT);
                int width = read_integer("Grid width", 1, 100);
                display_menu();
                int mode = read_integer("Display mode", 1, 4);
                PrimeStatistics stats = count_primes(limit);
                if (mode == 4) {
                    for (int m = 1; m <= 3; ++m) {
                        form_visual(limit, width, m);
                        print_stats(limit, stats, m);
                    }
                } else {
                    form_visual(limit, width, mode);
                    print_stats(limit, stats, mode);
                }
            } else if (choice == 2) {
                int limit = read_integer("Spiral upper bound", 1, MAX_GRID_LIMIT);
                cout << "* Sophie Germain prime; + other prime; blank: composite, 1 or padding.\n";
                form_spiral(limit);
            } else {
                int p;
                do {
                    p = read_integer("Enter an odd Sophie Germain prime", 3, MAX_RESIDUE_PRIME);
                    if (!is_sophie_germain_prime(p)) cout << "Try 3, 5, 11, or 23.\n";
                } while (!is_sophie_germain_prime(p));
                explore_germain_theorem(p);
            }
        }
    } catch (const exception& error) {
        cerr << "\n" << error.what() << "\n";
        return 1;
    }
    return 0;
}
