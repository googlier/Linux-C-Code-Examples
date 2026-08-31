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

// Problem: Implement a function to generate a random number and return it
// Solution using Singleton Design Pattern

int generateRandomNumber() {
    static Singleton* randomSingleton = getInstance(time(NULL));
    return randomSingleton->data % 100 + 1;
}

int main() {
    srand(time(NULL));
    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    destroyInstance();
    return 0;
}