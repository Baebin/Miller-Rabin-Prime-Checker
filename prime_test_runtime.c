#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

typedef unsigned long long ull;

int main(int argc, char *args[]) {
	if (argc < 2) {
		printf("Usage: %s <num1> <num2> ...\n", args[0]);
		return 1;
	}

	void *handle = dlopen("./libprime_checker.so", RTLD_LAZY);
	if (!handle) {
		fprintf(stderr, "%s\n", dlerror());
		exit(1);
	}

	char* error;
	int (*is_prime)(ull) = dlsym(handle, "isPrime");
	if ((error = dlerror()) != NULL) {
		fprintf(stderr, "%s\n", error);
		exit(1);
	}

	for (int i = 1; i < argc; i++) {
		ull n = strtoull(args[i], NULL, 10);
		printf("%llu : %s\n", n, is_prime(n) ? "is Prime" : "is not Prime");
	}

	if (dlclose(handle) != 0) {
		fprintf(stderr, "%s\n", dlerror());
		exit(1);
	}

	return 0;
}
