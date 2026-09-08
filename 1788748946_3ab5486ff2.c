#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int* (*getInstance)();
} Singleton;

Singleton* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return &(instance->data);
}

// Problem: Generate a random number and increment it every time the getInstance function is called
int main() {
    srand(time(NULL));
    int* numPtr = getInstance();
    *numPtr = rand() % 100;
    printf("Initial number: %d\n", *numPtr);
    for (int i = 0; i < 5; i++) {
        *numPtr = rand() % 100;
        printf("New number: %d\n", *numPtr);
    }
    free(instance);
    return 0;
}