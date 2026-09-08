#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
typedef struct {
    int value;
    int (*generateRandom)();
} RandomGenerator;

RandomGenerator* getInstance() {
    static RandomGenerator instance;
    if (instance.generateRandom == NULL) {
        srand(time(NULL));
        instance.value = rand() % MAX_NUM;
        instance.generateRandom = &getInstance->value;
    }
    return &instance;
}

void printRandom() {
    RandomGenerator* generator = getInstance();
    printf("Random number: %d\n", *generator->generateRandom);
}

int main() {
    printRandom();
    printRandom();
    return 0;
}