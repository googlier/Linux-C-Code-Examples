#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
    int* (*get_number)();
} RandomNumberGenerator;

RandomNumberGenerator* rng;

int get_random_number() {
    if (rng->count >= MAX_NUMBERS) {
        rng->count = 0;
        for (int i = 0; i < MAX_NUMBERS; i++) {
            rng->numbers[i] = rand() % 100;
        }
    }
    return rng->numbers[rng->count++];
}

void init_rng() {
    rng = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
    rng->count = 0;
    rng->get_number = get_random_number;
    srand(time(0));
}

void cleanup_rng() {
    free(rng);
}

int main() {
    init_rng();
    for (int i = 0; i < 15; i++) {
        printf("Random Number %d: %d\n", i + 1, rng->get_number());
    }
    cleanup_rng();
    return 0;
}