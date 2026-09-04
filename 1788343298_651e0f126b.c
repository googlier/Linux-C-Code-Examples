#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100
static int object_count = 0;
static void* objects[MAX_OBJECTS];

void* SingletonGetInstance() {
    if (object_count == MAX_OBJECTS) {
        return NULL;
    }
    void* instance = malloc(sizeof(void*));
    objects[object_count++] = instance;
    return instance;
}

void SingletonFreeAll() {
    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }
    object_count = 0;
}

// Problem: Implement a simple counter that can only be incremented once

int main() {
    srand(time(NULL));

    void* counter_instance = SingletonGetInstance();
    if (counter_instance == NULL) {
        printf("Failed to create counter instance\n");
        return 1;
    }

    int* counter = (int*)counter_instance;
    *counter = 0;

    int increment = rand() % 10 + 1;
    *counter += increment;

    printf("Counter incremented by %d, new value: %d\n", increment, *counter);

    SingletonFreeAll();

    return 0;
}