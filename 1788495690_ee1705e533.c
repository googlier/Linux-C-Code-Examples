#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = { NULL };

Singleton* getSingletonInstance() {
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
        instances[instanceCount]->data = rand() % 100;
        instanceCount++;
    }
    return instances[0];
}

void freeSingletonInstance() {
    if (instances[0] != NULL) {
        free(instances[0]);
        instances[0] = NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = getSingletonInstance();
    printf("Singleton Data: %d\n", instance->data);
    freeSingletonInstance();
    return 0;
}