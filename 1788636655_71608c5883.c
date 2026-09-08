#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
    int *data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->instanceCount = 0;
        instance->data = (int *)malloc(10 * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < 10; i++) {
            instance->data[i] = rand() % 100;
        }
        instance->instanceCount++;
    } else {
        instance->instanceCount++;
    }
    return instance;
}

void printData(Singleton *instance) {
    printf("Instance Count: %d\n", instance->instanceCount);
    printf("Data: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton *instance = getInstance();
    printData(instance);
    return 0;
}