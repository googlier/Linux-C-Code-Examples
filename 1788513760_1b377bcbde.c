#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;
int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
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

// Problem: Implement a program that generates a random number and ensures that the same number is not generated twice in a row.

int main() {
    srand(time(NULL));
    int lastNumber = -1;
    int currentNumber;

    for (int i = 0; i < 10; i++) {
        do {
            currentNumber = rand() % 10;
        } while (currentNumber == lastNumber);
        lastNumber = currentNumber;
        printf("%d ", currentNumber);
    }
    printf("\n");

    return 0;
}