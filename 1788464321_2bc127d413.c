#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 10

typedef struct {
    int value;
    int (*getValue)(struct Singleton*);
} Singleton;

int getSingletonValue(Singleton* s) {
    return s->value;
}

Singleton* getInstance() {
    static Singleton instance = {0, getSingletonValue};
    return &instance;
}

// Problem: Generate a list of prime numbers up to a given limit using the Singleton pattern

void findPrimes(int limit, int* primes, int* count) {
    int i, j;
    for (i = 2; i <= limit; i++) {
        int isPrime = 1;
        for (j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                isPrime = 0;
                break;
            }
        }
        if (isPrime) {
            primes[(*count)++] = i;
        }
    }
}

int main() {
    int limit = 100;
    int* primes = (int*)malloc(limit * sizeof(int));
    int count = 0;

    getInstance()->value = limit;
    findPrimes(limit, primes, &count);

    printf("Prime numbers up to %d: ", limit);
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    free(primes);
    return 0;
}