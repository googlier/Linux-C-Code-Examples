#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void printSingletonValue() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int max = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Max Value: %d\n", max);

    printSingletonValue();

    return 0;
}