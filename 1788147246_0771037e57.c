#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    static int count = 0;

    if (instance == NULL) {
        if (count < MAX_INSTANCES) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = value;
            count++;
        }
    }

    return instance;
}

void destroyInstance() {
    static Singleton* instance = getInstance(0);
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a program that generates a random number and ensures that only one instance of the number is created using the Singleton design pattern

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* instance = getInstance(randomValue);
    printf("Instance Data: %d\n", instance->data);

    destroyInstance();
    return 0;
}