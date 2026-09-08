#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }
    return instance;
}

// Problem: Generate a random number and print it using the Singleton design pattern

int main() {
    srand(time(NULL));
    Singleton* mySingleton = getInstance();
    printf("Random Number: %d\n", mySingleton->value);
    return 0;
}