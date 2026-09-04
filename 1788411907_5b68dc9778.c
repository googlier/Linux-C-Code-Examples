#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instances[MAX_OBJECTS] = {NULL};
static int count = 0;

Singleton* getSingleton(int value) {
    if (count < MAX_OBJECTS) {
        instances[count] = (Singleton*)malloc(sizeof(Singleton));
        instances[count]->value = value;
        count++;
    }
    return instances[0];
}

void printSingletonValue() {
    Singleton* instance = getSingleton(42);
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    getSingleton(randomValue);
    printSingletonValue();
    return 0;
}