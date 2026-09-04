#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instances[MAX_INSTANCES] = { NULL };
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count++] = (Singleton*)malloc(sizeof(Singleton));
        instances[count - 1]->value = value;
    }

    return instances[0];
}

// Problem: Generate a random number and ensure it's unique across multiple calls
int generateUniqueRandom() {
    static int lastRandom = -1;
    int currentRandom;

    do {
        currentRandom = rand() % 100;
    } while (currentRandom == lastRandom);

    lastRandom = currentRandom;
    return currentRandom;
}

int main() {
    srand(time(0));

    // Create a singleton instance with a unique random number
    Singleton* singleton = getInstance(generateUniqueRandom());
    printf("Singleton Value: %d\n", singleton->value);

    // Ensure the next call to generateUniqueRandom returns a different number
    printf("Unique Random Number: %d\n", generateUniqueRandom());

    return 0;
}