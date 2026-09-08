#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    static int count = 0;
    if (count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = rand() % 100;
        }
        count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function to generate a random number between 1 and 100 and store it in the Singleton instance

void generateRandomNumber() {
    getInstance()->data = rand() % 100 + 1;
}

// Main function to demonstrate the Singleton and random number generation
int main() {
    srand(time(NULL));
    generateRandomNumber();
    printf("Random Number: %d\n", getInstance()->data);
    freeInstance();
    return 0;
}