#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instanceCount = 0;
static int* instance = NULL;

int* getInstance() {
    if (instanceCount < MAX_INSTANCES) {
        instance = (int*)malloc(sizeof(int));
        if (instance != NULL) {
            *instance = rand() % 100;
            instanceCount++;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instanceCount = 0;
    }
}

int main() {
    srand(time(NULL));

    int* singletonInstance = getInstance();
    printf("Singleton instance value: %d\n", *singletonInstance);

    // Simulate some operations
    *singletonInstance += 10;
    printf("Updated singleton instance value: %d\n", *singletonInstance);

    freeInstance();

    return 0;
}