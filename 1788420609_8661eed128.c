#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instanceCount = 0;

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        return (Singleton*)malloc(sizeof(Singleton));
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

// Problem: Generate a random number and print it using the Singleton pattern

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        singleton->data = rand() % 100;
        printf("Random number: %d\n", singleton->data);
    }
    free(singleton);
    return 0;
}