#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a Singleton class that generates a random number

// Singleton structure
typedef struct {
    int number;
} Singleton;

// Singleton instance
Singleton* instance = NULL;

// Function to get the Singleton instance
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->number = rand();
    }
    return instance;
}

// Function to get the random number
int getRandomNumber() {
    Singleton* singleton = getInstance();
    return singleton->number;
}

int main() {
    srand(time(NULL));
    printf("Random Number: %d\n", getRandomNumber());
    return 0;
}