#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory design pattern
typedef struct {
    void (*generateRandomNumber)(int*);
} NumberGenerator;

void generateRandomNumberUsingTime(int* number) {
    *number = rand() % 100;
}

NumberGenerator* createNumberGenerator() {
    static NumberGenerator generator;
    generator.generateRandomNumber = generateRandomNumberUsingTime;
    return &generator;
}

int main() {
    srand(time(NULL));

    // Using Singleton pattern
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Using Factory pattern
    NumberGenerator* numberGenerator = createNumberGenerator();
    int randomNumber;
    numberGenerator->generateRandomNumber(&randomNumber);
    printf("Random Number: %d\n", randomNumber);

    return 0;
}