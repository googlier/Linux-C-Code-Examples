#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Function to generate a random integer
int generateRandom(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

int main() {
    srand(time(NULL));

    // Generate a random number between 1 and 100
    int randomNum = generateRandom(1, 100);
    printf("Random number: %d\n", randomNum);

    // Use Singleton pattern to store and retrieve the random number
    Singleton *singletonInstance = getInstance(randomNum);
    printf("Singleton data: %d\n", singletonInstance->data);

    return 0;
}