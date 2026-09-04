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
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void showData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

// Problem: Implement a program that generates a random number between 1 and 100
// and displays it using the Singleton design pattern.

int main() {
    srand(time(NULL));
    showData();
    return 0;
}