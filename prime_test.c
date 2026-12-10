#include <stdio.h>
#include <stdlib.h>
#include "prime_checker.h"

typedef unsigned long long ull;

int main(int argc, char *args[]) {
	if (argc < 2) {
		printf("Usage: %s <num1> <num2> ...\n", args[0]);
		return 1;
	}

	for (int i = 1; i < argc; i++) {
		ull n = strtoull(args[i], NULL, 10);
		printf("%llu : %s\n", n, isPrime(n) ? "is Prime" : "is not Prime");
	}

	return 0;
}
