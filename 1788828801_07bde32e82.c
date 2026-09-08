#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getRandomValue)(int);
} RandomNumberGenerator;

RandomNumberGenerator* getInstance() {
    static RandomNumberGenerator instance;
    if (instance.value == 0) {
        srand(time(NULL));
        instance.value = rand() % 100;
        instance.getRandomValue = &getInstance->value;
    }
    return &instance;
}

int main() {
    RandomNumberGenerator* rng = getInstance();
    printf("Random Number: %d\n", rng->value);
    return 0;
}