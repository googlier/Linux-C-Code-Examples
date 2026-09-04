#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instanceCount++;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and ensure it's unique for each call
int generateUniqueRandom() {
    static int lastNumber = 0;
    int randomNumber;

    do {
        randomNumber = rand() % 100 + 1;
    } while (randomNumber == lastNumber);

    lastNumber = randomNumber;
    return randomNumber;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        printf("Unique Random Number %d: %d\n", i + 1, generateUniqueRandom());
    }

    destroyInstance();

    return 0;
}