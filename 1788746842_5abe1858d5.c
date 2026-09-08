#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;
int created = 0;

Singleton* getInstance() {
    if(created < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        created++;
    }
    return instance;
}

void freeInstance() {
    if(created > 0) {
        free(instance);
        created--;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Random Number: %d\n", singletonInstance->value);
    freeInstance();
    return 0;
}