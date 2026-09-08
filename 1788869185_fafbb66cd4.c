#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int *values;
    int count;
    int currentIndex;
} RandomNumberGenerator;

RandomNumberGenerator *createRandomNumberGenerator() {
    RandomNumberGenerator *rng = (RandomNumberGenerator *)malloc(sizeof(RandomNumberGenerator));
    rng->values = (int *)malloc(MAX_VALUE * sizeof(int));
    rng->count = 0;
    rng->currentIndex = 0;
    return rng;
}

void addValue(RandomNumberGenerator *rng, int value) {
    if (rng->count < MAX_VALUE) {
        rng->values[rng->count++] = value;
    }
}

int getNextValue(RandomNumberGenerator *rng) {
    if (rng->currentIndex >= rng->count) {
        rng->currentIndex = 0;
    }
    return rng->values[rng->currentIndex++];
}

void destroyRandomNumberGenerator(RandomNumberGenerator *rng) {
    free(rng->values);
    free(rng);
}

int main() {
    srand(time(NULL));
    RandomNumberGenerator *rng = createRandomNumberGenerator();

    for (int i = 0; i < 20; i++) {
        int value = rand() % MAX_VALUE;
        addValue(rng, value);
    }

    for (int i = 0; i < 20; i++) {
        printf("%d ", getNextValue(rng));
    }

    printf("\n");

    destroyRandomNumberGenerator(rng);
    return 0;
}