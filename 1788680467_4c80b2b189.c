#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
    int* data;
    int count;
} Singleton;

Singleton* singletonInstances[MAX_OBJECTS] = {NULL};
int instanceCount = 0;

Singleton* getInstance(int value) {
    if (value < 0 || value >= MAX_OBJECTS) {
        return NULL;
    }
    if (singletonInstances[value] == NULL) {
        if (instanceCount >= MAX_OBJECTS) {
            return NULL;
        }
        singletonInstances[value] = (Singleton*)malloc(sizeof(Singleton));
        singletonInstances[value]->value = value;
        singletonInstances[value]->data = (int*)malloc(10 * sizeof(int));
        singletonInstances[value]->count = 0;
        instanceCount++;
    }
    return singletonInstances[value];
}

void freeSingleton(int value) {
    if (value < 0 || value >= MAX_OBJECTS) {
        return;
    }
    if (singletonInstances[value] != NULL) {
        free(singletonInstances[value]->data);
        free(singletonInstances[value]);
        singletonInstances[value] = NULL;
        instanceCount--;
    }
}

// Problem: Implement a function to generate a random number and store it in a singleton instance
int main() {
    srand(time(NULL));
    int randomValue = rand() % MAX_OBJECTS;
    Singleton* instance = getInstance(randomValue);
    if (instance != NULL) {
        instance->data[instance->count++] = randomValue;
        printf("Random number %d stored in singleton instance %d\n", randomValue, randomValue);
        freeSingleton(randomValue);
    } else {
        printf("Failed to get singleton instance\n");
    }
    return 0;
}