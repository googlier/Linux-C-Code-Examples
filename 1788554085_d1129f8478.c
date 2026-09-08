#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

void printSingletonData() {
    Singleton* instance = getInstance(42);
    printf("Singleton data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    int randomArray[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        randomArray[i] = rand() % 100;
    }

    int max = randomArray[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (randomArray[i] > max) {
            max = randomArray[i];
        }
    }

    printf("Max value in array: %d\n", max);
    printSingletonData();

    return 0;
}