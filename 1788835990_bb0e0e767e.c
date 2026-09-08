#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern for creating random numbers
typedef struct {
    int (*createNumber)();
} RandomNumberFactory;

int createRandomNumber() {
    return rand() % 100;
}

RandomNumberFactory* createRandomNumberFactory() {
    RandomNumberFactory* factory = (RandomNumberFactory*)malloc(sizeof(RandomNumberFactory));
    factory->createNumber = createRandomNumber;
    return factory;
}

void destroyRandomNumberFactory(RandomNumberFactory* factory) {
    free(factory);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    RandomNumberFactory* factory = createRandomNumberFactory();
    int randomNumber = factory->createNumber();
    printf("Random Number: %d\n", randomNumber);

    destroyRandomNumberFactory(factory);
    return 0;
}