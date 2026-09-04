#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int value) {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = value;
    }
    return instance[0];
}

void destroyInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

// Problem: Implement a function to generate a random number between two integers using a Singleton pattern

int getRandomNumber(int min, int max) {
    static Singleton* singleton = getInstance(time(NULL));
    return min + (rand() % (max - min + 1));
}

int main() {
    srand(time(NULL));
    int min = 1, max = 100;
    for (int i = 0; i < 10; i++) {
        printf("Random number between %d and %d: %d\n", min, max, getRandomNumber(min, max));
    }
    destroyInstance();
    return 0;
}