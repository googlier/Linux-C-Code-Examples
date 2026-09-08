#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
#define NOT_INITIALIZE -1

typedef struct Singleton {
    int value;
} Singleton;

int instance_count = NOT_INITIALIZE;

Singleton* getSingletonInstance() {
    if (instance_count == NOT_INITIALIZE) {
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance->value = 0;
        instance_count = 0;
        return instance;
    } else if (instance_count >= MAX_INSTANCE) {
        printf("Instance limit reached\n");
        return NULL;
    } else {
        instance_count++;
        return (Singleton*)realloc(getSingletonInstance(), (instance_count + 1) * sizeof(Singleton));
    }
}

// Function to increment the value of the singleton instance
void incrementValue() {
    Singleton* instance = getSingletonInstance();
    if (instance != NULL) {
        instance->value++;
        printf("Value incremented to: %d\n", instance->value);
    } else {
        printf("Failed to increment value\n");
    }
}

int main() {
    incrementValue();
    incrementValue();
    incrementValue();
    return 0;
}