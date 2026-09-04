#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void destroyInstance() {
    static Singleton* instance = NULL;
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate and print a random number between 1 and 100
int main() {
    srand(time(NULL));
    int random_number = (rand() % 100) + 1;
    printf("Random Number: %d\n", random_number);
    return 0;
}