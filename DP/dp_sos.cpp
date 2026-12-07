// DP SOS
// O(N * 2^N)  N = cantidad de bits

// 1. Suma sobre SUBMASCARAS
// F[mask] acumula todos los A[sub] donde (sub & mask) == sub
for (int i = 0; i < (1 << N); i++) F[i] = A[i];
for (int i = 0; i < N; i++) {
    for (int mask = 0; mask < (1 << N); mask++) {
        if (mask & (1 << i)) {
            F[mask] += F[mask ^ (1 << i)];
        }
    }
}

// 2. Suma sobre SUPERMASCARAS
// F[mask] acumula todos los A[sup] donde (sup & mask) == mask
for (int i = 0; i < (1 << N); i++) F[i] = A[i];
for (int i = 0; i < N; i++) {
    for (int mask = 0; mask < (1 << N); mask++) {
        if (!(mask & (1 << i))) {
            F[mask] += F[mask ^ (1 << i)];
        }
    }
}
