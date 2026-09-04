#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_VALUE 100

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_VALUE;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    printf("Instance 1 value: %d\n", instance1->value);
    printf("Instance 2 value: %d\n", instance2->value);
    if (instance1 == instance2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    free(instance1);
    free(instance2);
    return 0;
}