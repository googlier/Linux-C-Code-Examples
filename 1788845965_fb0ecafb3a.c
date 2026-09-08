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
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    printf("Instance 1 Value: %d\n", instance1->value);

    Singleton* instance2 = getInstance();
    printf("Instance 2 Value: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Both instances are different.\n");
    }

    freeInstance(instance1);
    freeInstance(instance2);

    return 0;
}