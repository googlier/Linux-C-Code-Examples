#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Problem: Generate a random number and store it in a singleton instance. 
// Then, create a function that returns the stored random number.

int getRandomNumber() {
    Singleton* singleton = getInstance();
    return singleton->data;
}

int main() {
    srand(time(0));
    printf("Random Number: %d\n", getRandomNumber());
    return 0;
}