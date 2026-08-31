#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

void printData(Singleton* instance) {
    if (instance == getInstance(instance->data)) {
        printf("Data: %d\n", instance->data);
    } else {
        printf("Invalid instance\n");
    }
}

int main() {
    srand(time(0));
    int randomValue = rand() % ARRAY_SIZE;

    Singleton *singletonInstance = getInstance(randomValue);
    printData(singletonInstance);

    return 0;
}