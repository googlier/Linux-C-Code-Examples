#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(NULL));

    // Generate a random number
    int randomNumber = rand() % 100;

    // Use Singleton Design Pattern to store and retrieve the random number
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = randomNumber;

    printf("Random Number: %d\n", singletonInstance->value);

    return 0;
}