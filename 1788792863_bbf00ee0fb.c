#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Problem: Generate a random number and print it using the Singleton pattern

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100; // Generate a random number between 0 and 99
    setData(randomNumber);
    printf("Random Number: %d\n", getData());
    return 0;
}