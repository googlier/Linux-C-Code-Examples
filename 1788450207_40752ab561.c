#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instanceCount = 0;
    }
    return instance;
}

void incrementInstance() {
    getInstance()->instanceCount++;
}

void resetInstance() {
    getInstance()->instanceCount = 0;
}

int getValue() {
    return getInstance()->value;
}

int getInstanceCount() {
    return getInstance()->instanceCount;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_INSTANCE; i++) {
        incrementInstance();
        printf("Instance %d: Value = %d, Count = %d\n", i, getValue(), getInstanceCount());
    }
    resetInstance();
    printf("After reset: Count = %d\n", getInstanceCount());
    return 0;
}