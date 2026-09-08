#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int value) {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Implement a function to generate a random number between a given range
int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(0));

    int min = 10;
    int max = 100;

    Singleton* singleton = getInstance(generateRandomNumber(min, max));
    printf("Generated random number: %d\n", singleton->value);

    freeInstance();
    return 0;
}