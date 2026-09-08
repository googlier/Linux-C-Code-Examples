#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getRandomNumber)();
} RandomNumberGenerator;

RandomNumberGenerator* instance = NULL;

RandomNumberGenerator* getInstance() {
    if (instance == NULL) {
        instance = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        instance->getRandomNumber = &getRandomNumber;
        srand(time(NULL));
    }
    return instance;
}

int getRandomNumber() {
    return rand();
}

int main() {
    RandomNumberGenerator* rng = getInstance();
    printf("Random Number: %d\n", rng->getRandomNumber());
    return 0;
}