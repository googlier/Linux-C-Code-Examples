#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingleton() {
    if (instance_count >= MAX_INSTANCES) {
        return NULL; // Limit reached
    }
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL; // Memory allocation failed
        }
        instance->value = 0;
        instance_count++;
    }
    return instance;
}

void freeSingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number and print it

int main() {
    Singleton* singleton = getSingleton();
    if (singleton == NULL) {
        printf("Failed to create singleton instance\n");
        return 1;
    }
    singleton->value = rand();
    printf("Random Number: %d\n", singleton->value);
    freeSingleton();
    return 0;
}