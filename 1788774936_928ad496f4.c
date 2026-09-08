#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Function to generate random number between min and max
int generateRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(0));
    int randomValue = generateRandom(1, 100);
    Singleton *singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}