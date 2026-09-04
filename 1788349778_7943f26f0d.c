#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE(type, instance) ((type *)instance)

typedef struct {
    int data;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return GET_INSTANCE(Singleton, instance);
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Random number stored in singleton: %d\n", singleton->data);

    return 0;
}