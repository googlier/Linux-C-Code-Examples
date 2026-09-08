#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
    }
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);
    freeInstance(singleton);
    return 0;
}