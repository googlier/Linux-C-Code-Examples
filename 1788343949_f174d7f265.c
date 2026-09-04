#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instances[MAX_OBJECTS] = {NULL};
    static int count = 0;

    if (value < 0 || value >= MAX_OBJECTS) return NULL;

    if (instances[value] == NULL) {
        instances[value] = (Singleton*)malloc(sizeof(Singleton));
        instances[value]->data = value;
        count++;
    }

    return instances[value];
}

void freeInstance(int value) {
    if (value < 0 || value >= MAX_OBJECTS) return;

    if (instances[value] != NULL) {
        free(instances[value]);
        instances[value] = NULL;
        count--;
    }
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % MAX_OBJECTS;

    Singleton* instance = getInstance(randomValue);
    if (instance != NULL) {
        printf("Data in Singleton instance: %d\n", instance->data);
    } else {
        printf("Failed to get Singleton instance\n");
    }

    freeInstance(randomValue);

    return 0;
}