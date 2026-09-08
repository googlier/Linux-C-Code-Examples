#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        if (MAX_INSTANCES <= 1) {
            atexit(freeInstance);
        }
    }
    return instance;
}

void freeInstance() {
    free(getInstance());
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance 1 value: %d\n", instance1->value);
    printf("Instance 2 value: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Different instances\n");
    }

    return 0;
}