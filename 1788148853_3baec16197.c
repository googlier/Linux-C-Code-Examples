#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instanceCount = 0;

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        return instance;
    } else {
        return NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    Singleton* instance = getInstance(randomNumber);
    if (instance) {
        printf("Random Number: %d\n", instance->data);
        free(instance);
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}