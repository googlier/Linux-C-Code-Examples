#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandom)(int, int);
} RandomNumberGenerator;

RandomNumberGenerator* getSingletonInstance() {
    static RandomNumberGenerator instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand();
        instance.generateRandom = &rand;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(0));

    RandomNumberGenerator* generator = getSingletonInstance();
    int min = 1, max = 100;

    for (int i = 0; i < 10; i++) {
        printf("%d ", generator->generateRandom(min, max));
    }

    return 0;
}