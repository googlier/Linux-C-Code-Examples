#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *instance[MAX_INSTANCE] = {NULL};

Singleton* getInstance() {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        if (instance[0] == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance[0]->data = rand() % 100;
    }
    return instance[0];
}

void freeInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random number: %d\n", singleton->data);
    freeInstance();
    return 0;
}