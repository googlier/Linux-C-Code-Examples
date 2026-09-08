#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Function to generate a random number
int generateRandomNumber(int range) {
    return rand() % range;
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* singleton = getInstance();
    singleton->data = generateRandomNumber(100);

    printf("Random number: %d\n", singleton->data);

    return 0;
}