#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int value;
    int initialized;
} Singleton;

Singleton *singletonObjects[MAX_OBJECTS];
int currentIndex = 0;

Singleton* getInstance(int value) {
    if (currentIndex >= MAX_OBJECTS) {
        return NULL;
    }
    if (singletonObjects[currentIndex] == NULL) {
        singletonObjects[currentIndex] = (Singleton*)malloc(sizeof(Singleton));
        singletonObjects[currentIndex]->value = value;
        singletonObjects[currentIndex]->initialized = 1;
    } else if (!singletonObjects[currentIndex]->initialized) {
        singletonObjects[currentIndex]->value = value;
        singletonObjects[currentIndex]->initialized = 1;
    }
    return singletonObjects[currentIndex];
}

// Problem: Generate a random number and store it in a singleton object
int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton *singleton = getInstance(randomValue);
    if (singleton != NULL) {
        printf("Random Value stored in Singleton: %d\n", singleton->value);
    } else {
        printf("Failed to store value in Singleton\n");
    }
    return 0;
}