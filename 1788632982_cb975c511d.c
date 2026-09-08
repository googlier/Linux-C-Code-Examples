#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
    int* (*getInstance)();
    void (*addValue)(int);
    int (*getValue)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = 0;
        }
        instance->getInstance = getInstance;
        instance->addValue = addValue;
        instance->getValue = getValue;
    }
    return instance;
}

void addValue(int value) {
    if (instance->count < SIZE) {
        instance->data[instance->count++] = value;
    } else {
        printf("Buffer overflow!\n");
    }
}

int getValue(int index) {
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    } else {
        printf("Index out of bounds!\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();

    for (int i = 0; i < 15; i++) {
        singleton->addValue(rand() % 100);
    }

    printf("Values stored in the singleton:\n");
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->getValue(i));
    }
    printf("\n");

    return 0;
}