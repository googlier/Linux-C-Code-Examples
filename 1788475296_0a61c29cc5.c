#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* singletonInstances[MAX_INSTANCES] = {NULL};
int instanceCount = 0;

Singleton* getInstance(int data) {
    if (instanceCount >= MAX_INSTANCES) {
        printf("Cannot create more than %d instances\n", MAX_INSTANCES);
        return NULL;
    }
    if (singletonInstances[instanceCount] == NULL) {
        singletonInstances[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
        singletonInstances[instanceCount]->data = data;
    }
    instanceCount++;
    return singletonInstances[0];
}

void releaseInstance() {
    for (int i = 0; i < instanceCount; i++) {
        free(singletonInstances[i]);
    }
    instanceCount = 0;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* instance = getInstance(randomData);
    if (instance != NULL) {
        printf("Singleton data: %d\n", instance->data);
    }

    releaseInstance();

    return 0;
}