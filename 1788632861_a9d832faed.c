#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_VALUE;
    }
    return instance;
}

// Problem: Generate a random number between 0 and 99 and print it

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    free(singleton);
    return 0;
}