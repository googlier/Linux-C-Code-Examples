#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instanceCount = 0;

Singleton* getInstance(int data) {
    if (instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instanceCount++;
    }
    return instance;
}

void freeInstance() {
    if (instance) {
        free(instance);
        instance = NULL;
        instanceCount = 0;
    }
}

// Factory Pattern
typedef struct {
    void (*createInstance)(int);
} Factory;

void createSingletonInstance(int data) {
    getInstance(data);
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    factory.createInstance(data);
    printf("Singleton data: %d\n", getInstance(data)->data);

    freeInstance();

    return 0;
}