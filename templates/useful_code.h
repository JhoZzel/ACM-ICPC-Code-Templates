// Useful Competitive Programming Code
// Random utilities, numeric constants, and common helper functions
using ll = long long;

mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());

ll random(ll L, ll R) {
    return uniform_int_distribution<ll>(L, R)(rnd);
}

// Max y min 

int max_int = numeric_limits<int>::max();
int min_int = numeric_limits<int>::min();

long long max_ll = numeric_limits<long long>::max();
long long min_ll = numeric_limits<long long>::min();

// Unsigned integers (the minimum is always 0).
unsigned int max_uint = numeric_limits<unsigned int>::max();
unsigned long long max_ull = numeric_limits<unsigned long long>::max();

// Flotantes
double max_double = numeric_limits<double>::max();
double min_positivo_double = numeric_limits<double>::min(); // Smallest value greater than 0.
double min_real_double = numeric_limits<double>::lowest();  // Most negative value.



import sys
sys.set_int_max_str_digits(0) // quitar el limite de digitos
sys.setrecursionlimit(200000) // limite de recursion
		
// Fast IO
input = sys.stdin.readline
input = io.BytesIO(os.read(0,os.fstat(0).st_size)).readline

// Modular exponentiation: (a^b) % MOD.
res = pow(a, b, MOD)

// Inverso modular: (a^-1) % MOD
// IMPORTANTE: Solo funciona en Python 3.8+ usando el -1. 
// a y MOD deben ser coprimos (math.gcd(a, MOD) == 1)
inv = pow(a, -1, MOD)

// Base conversion trick for big integers.
numero_binario = "1101010101010101010101010"
decimal = int(numero_binario, 2)

numero_hex = "F3A2B1C9"
decimal_hex = int(numero_hex, 16)



# Python fast IO multiple testcases
import sys
input = lambda: sys.stdin.readline().rstrip()
restest = []
for  in range(int(input())):
    res_test.append(solve646())
sys.stdout.write("\n".join(map(str, res_test))) #output all test


# PRAGMAS
#pragma GCC target ("avx2")
#pragma GCC optimize ("O3")
#pragma GCC optimize ("unroll-loops")

# macro @c 
:!g++ b.cpp -Wpedantic -Wall -Wextra -std=c++20 -o a && ./a < in                           


# MAKEFILE
CXX = g++
CXXFLAGS = -std=c++20 -lm -O2 -static -pipe -Wall -Wextra -Wpedantic

%: %.cpp
    @$(CXX) $(CXXFLAGS) $@.cpp -o $@

debug-%: %.cpp
    @$(CXX) -std=c++17 -g -fsanitize=address,undefined -Wall -Wextra $< -o $*
    @if [ -f in ]; then ./$* < in; else ./$*; fi