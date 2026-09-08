#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void freeInstance() {
    Singleton* instance = getInstance(0);
    free(instance);
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}