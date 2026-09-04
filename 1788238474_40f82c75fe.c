#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        return instance;
    } else {
        return NULL;
    }
}

void freeInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Random number: %d\n", instance->data);
        freeInstance(instance);
    } else {
        printf("Failed to get instance\n");
    }
    return 0;
}