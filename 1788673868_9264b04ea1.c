#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instanceCount = 0;

Singleton* getInstance(int data) {
    if (instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instanceCount++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instanceCount = 0;
    }
}

// Problem: Implement a program that generates a random number between 1 and 100 and ensures that the same number is not generated again until all numbers have been generated.

int main() {
    srand(time(NULL));
    int generatedNumbers[100] = {0};
    int randomNumbers[100];
    int count = 0;

    while (count < 100) {
        int randomNumber = rand() % 100 + 1;
        if (generatedNumbers[randomNumber - 1] == 0) {
            randomNumbers[count++] = randomNumber;
            generatedNumbers[randomNumber - 1] = 1;
        }
    }

    printf("Generated numbers:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", randomNumbers[i]);
    }
    printf("\n");

    return 0;
}