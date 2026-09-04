#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instanceCount = MAX_INSTANCE;
    }
    return instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(0));
    int data = rand() % 100;

    Singleton* instance1 = getInstance(data);
    setData(instance1, data + 10);
    printf("Data in instance1: %d\n", getData(instance1));

    Singleton* instance2 = getInstance(data);
    printf("Data in instance2: %d\n", getData(instance2));

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    freeInstance(instance1);

    return 0;
}