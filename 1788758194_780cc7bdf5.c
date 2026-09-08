#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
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
    srand(time(0));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    printf("Value from instance1: %d\n", instance1->value);
    printf("Value from instance2: %d\n", instance2->value);
    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }
    freeInstance();
    return 0;
}