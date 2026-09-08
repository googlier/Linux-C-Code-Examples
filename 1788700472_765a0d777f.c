#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* singletonInstances[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        if (singletonInstances[instanceCount] == NULL) {
            singletonInstances[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
            singletonInstances[instanceCount]->value = rand() % 100;
        }
        instanceCount++;
    }
    return singletonInstances[instanceCount - 1];
}

void destroyInstance() {
    for (int i = 0; i < MAX_INSTANCES; i++) {
        if (singletonInstances[i] != NULL) {
            free(singletonInstances[i]);
            singletonInstances[i] = NULL;
        }
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value in instance 1: %d\n", instance1->value);
    printf("Value in instance 2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    destroyInstance();

    return 0;
}