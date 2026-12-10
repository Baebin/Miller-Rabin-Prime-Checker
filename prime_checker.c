#include <stddef.h>
#include "prime_checker.h"

#define mul(X, Y, M) (((unsigned __int128)(X) * (Y)) % (M))

static const ull prime_bases[] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };

ull fastPower(ull x, ull y, ull m) {
	ull power = 1;
	while (y) {
		if (y % 2) {
			power = mul(x, power, m);
		}
		x = mul(x, x, m);
		y >>= 1;
	}
	return power;
}

int checkPrime(ull n, ull base) {
	if (base % n == 0) return 1;

	ull k = n - 1;
	while (1) {
		ull power = fastPower(base, k, n);

		if (k % 2) return (power == 1 || power == n - 1);
		if (power == n - 1) break;
		
		k >>= 1;
	}
	return 1;
}

int isPrime(ull n) {
	if (n < 2) return 0;
	for (size_t i = 0; i < sizeof(prime_bases) / sizeof(prime_bases[0]); i++) {
		if (!checkPrime(n, prime_bases[i])) {
			return 0;
		}
	}
	return 1;
}
