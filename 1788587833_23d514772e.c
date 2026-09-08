#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

// Problem: Generate a random number between 0 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random value: %d\n", singleton->value);
    freeInstance(singleton);
    return 0;
}