#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = data;
            instance->instance = instance;
            count++;
        }
    }

    return instance;
}

void setInstanceData(Singleton* instance, int data) {
    instance->data = data;
}

int getInstanceData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and print it only once using Singleton Design Pattern

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance(0);
    setInstanceData(instance, rand() % 100 + 1);
    printf("Random Number: %d\n", getInstanceData(instance));
    return 0;
}