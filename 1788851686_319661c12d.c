#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getInstance)(int);
    void (*setData)(int);
} Singleton;

Singleton* instance = NULL;

int getInstance(int value) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->getInstance = getInstance;
        instance->setData = setData;
    }
    return instance->data;
}

void setData(int value) {
    if (instance != NULL) {
        instance->data = value;
    }
}

int main() {
    srand(time(NULL));

    int value = rand() % 100;
    printf("Initial value: %d\n", getInstance(value));

    value = rand() % 100;
    setData(value);
    printf("Updated value: %d\n", getInstance(value));

    return 0;
}