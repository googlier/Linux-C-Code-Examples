#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_INSTANCES 1

static int instanceCount = 0;
static int* instances[MAX_INSTANCES] = {NULL};

int* getInstance() {
    if (instanceCount >= MAX_INSTANCES) {
        printf("Cannot create more instances\n");
        return NULL;
    }
    instances[instanceCount++] = (int*)malloc(sizeof(int));
    *instances[instanceCount - 1] = rand() % 100;
    return instances[instanceCount - 1];
}

void freeAllInstances() {
    for (int i = 0; i < instanceCount; i++) {
        free(instances[i]);
    }
    instanceCount = 0;
}

int main() {
    srand(time(NULL));

    int* instance1 = getInstance();
    int* instance2 = getInstance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    freeAllInstances();

    return 0;
}