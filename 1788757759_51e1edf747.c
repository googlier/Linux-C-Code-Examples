#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getInstance)(void);
} Singleton;

Singleton* instance = NULL;

int getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance->data;
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(NULL));
    getInstance();
    printf("Random Number: %d\n", getInstance());
    return 0;
}