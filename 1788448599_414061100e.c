#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100, and print the result.

int main() {
    srand(time(NULL));
    int randomNumber = (rand() % 100) + 1;
    Singleton* singleton = getInstance(randomNumber);
    setData(singleton, randomNumber);
    printf("Random Number: %d\n", getData(singleton));
    return 0;
}