#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE getInstance()

// Singleton Class
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Function to generate random number
int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0)); // Seed for random number generation

    // Using Singleton Pattern to ensure only one instance
    Singleton* instance = SINGLETON_INSTANCE;
    instance->data = generateRandomNumber(1, 100);

    printf("Random Number: %d\n", instance->data);

    return 0;
}