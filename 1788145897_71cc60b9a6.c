#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
    int data;
} Singleton;

Singleton* instance = NULL;
int created_instances = 0;

Singleton* getInstance() {
    if (created_instances < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = rand() % 100;
        instance->data = rand() % 1000;
        created_instances++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        created_instances = 0;
    }
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->data);
    freeInstance();
    return 0;
}