#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Problem: Generate a random number and store it in a singleton instance
int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Random number stored in singleton instance: %d\n", singletonInstance->data);
    return 0;
}