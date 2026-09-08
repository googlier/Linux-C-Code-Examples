#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Singleton;

Singleton* singletonObjects[MAX_OBJECTS] = {NULL};
int objectCount = 0;

Singleton* getInstance(int value) {
    if (objectCount >= MAX_OBJECTS) {
        return NULL;
    }

    if (singletonObjects[objectCount] == NULL) {
        singletonObjects[objectCount] = (Singleton*)malloc(sizeof(Singleton));
        singletonObjects[objectCount]->data = value;
    }

    objectCount++;
    return singletonObjects[objectCount - 1];
}

void freeSingletons() {
    for (int i = 0; i < objectCount; i++) {
        free(singletonObjects[i]);
    }
    objectCount = 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        Singleton* instance = getInstance(rand() % 100);
        if (instance != NULL) {
            printf("Instance data: %d\n", instance->data);
        } else {
            printf("Failed to get instance\n");
        }
    }

    freeSingletons();

    return 0;
}