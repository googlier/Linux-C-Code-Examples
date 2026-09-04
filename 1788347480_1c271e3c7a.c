#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int getData() {
    Singleton *instance = getInstance();
    return instance->data;
}

void setData(int value) {
    Singleton *instance = getInstance();
    instance->data = value;
}

// Problem: Implement a function that generates a random number between 1 and 100, 
// sets it as the data in the singleton instance, and returns the data.

int main() {
    srand(time(NULL));
    setData(getRandomNumber());
    printf("Data in Singleton: %d\n", getData());
    return 0;
}