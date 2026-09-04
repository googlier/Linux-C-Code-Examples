#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int instanceCount;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    if (size > 100) return NULL; // Limit data size for demonstration

    int i;
    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance[i] == NULL || instance[i]->instanceCount != size) {
            break;
        }
    }

    if (i == MAX_INSTANCES) return NULL; // No available instance

    if (instance[i] == NULL) {
        instance[i] = (Singleton*)malloc(sizeof(Singleton));
        instance[i]->data = (int*)malloc(size * sizeof(int));
        instance[i]->size = size;
        instance[i]->instanceCount = size;
    }

    return instance[i];
}

void freeInstance(Singleton *instance) {
    int i;
    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance[i] == instance) {
            free(instance[i]->data);
            free(instance);
            instance[i] = NULL;
            break;
        }
    }
}

// Problem: Generate and print random numbers in a Singleton instance

int main() {
    srand(time(0));
    int size = rand() % 100 + 1;
    Singleton *singleton = getInstance(size);
    if (singleton == NULL) {
        printf("Failed to create Singleton instance\n");
        return 1;
    }

    printf("Random numbers in Singleton instance:\n");
    for (int i = 0; i < size; i++) {
        singleton->data[i] = rand() % 100;
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    freeInstance(singleton);

    return 0;
}