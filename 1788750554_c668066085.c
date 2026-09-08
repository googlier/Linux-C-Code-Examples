#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandomNumber)();
} RandomNumberGenerator;

RandomNumberGenerator* instance = NULL;

RandomNumberGenerator* getInstance() {
    if (instance == NULL) {
        instance = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        instance->value = 0;
        instance->generateRandomNumber = &generateRandomNumber;
    }
    return instance;
}

int generateRandomNumber() {
    srand(time(NULL));
    return rand() % 100;
}

int main() {
    RandomNumberGenerator* rng = getInstance();
    printf("Random Number: %d\n", rng->generateRandomNumber());
    return 0;
}