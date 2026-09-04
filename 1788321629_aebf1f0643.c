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

void freeInstance() {
    Singleton* instance = getInstance();
    free(instance);
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value in instance1: %d\n", instance1->value);
    printf("Value in instance2: %d\n", instance2->value);

    freeInstance();

    return 0;
}