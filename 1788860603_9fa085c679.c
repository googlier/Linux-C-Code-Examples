#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a Singleton class that generates a random number between 1 and 100

// Singleton structure
typedef struct {
    int randomNumber;
} Singleton;

// Initialize Singleton
Singleton* Singleton_init() {
    static Singleton instance;
    if (!instance.randomNumber) {
        srand(time(NULL));
        instance.randomNumber = rand() % 100 + 1;
    }
    return &instance;
}

// Get random number from Singleton
int Singleton_getRandomNumber() {
    Singleton* instance = Singleton_init();
    return instance->randomNumber;
}

int main() {
    printf("Random Number: %d\n", Singleton_getRandomNumber());
    return 0;
}