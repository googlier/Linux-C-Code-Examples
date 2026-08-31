#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
    int (*getRandomValue)();
} RandomNumberGenerator;

RandomNumberGenerator* instance = NULL;

RandomNumberGenerator* getRandomNumberGeneratorInstance() {
    if (instance == NULL) {
        instance = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        instance->getRandomValue = getRandomValue;
        srand(time(NULL));
    }
    return instance;
}

int getRandomValue() {
    return (rand() % MAX_VALUE) + 1;
}

int main() {
    RandomNumberGenerator* rng = getRandomNumberGeneratorInstance();
    int value = rng->getRandomValue();
    printf("Random Value: %d\n", value);
    free(rng);
    return 0;
}