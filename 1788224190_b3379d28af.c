#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL && MAX_INSTANCES > 0) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
        MAX_INSTANCES--;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    getInstance();
    printf("Random number in singleton: %d\n", instance->data);
    free(instance);
    return 0;
}