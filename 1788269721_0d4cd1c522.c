#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
    int* data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    Singleton* instance = getInstance();
    free(instance->data);
    free(instance);
    instance = NULL;
}

// Problem: Generate an array of random numbers, find and print the maximum number
int main() {
    srand(time(0));
    Singleton* singleton = getInstance();

    int max = singleton->data[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (singleton->data[i] > max) {
            max = singleton->data[i];
        }
    }

    printf("Maximum number: %d\n", max);

    freeInstance();
    return 0;
}