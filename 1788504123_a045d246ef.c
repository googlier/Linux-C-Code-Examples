#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        if(instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(0));
    getInstance()->data = rand() % 1000;
    printf("Random number stored in Singleton instance: %d\n", getInstance()->data);
    freeInstance();
    return 0;
}