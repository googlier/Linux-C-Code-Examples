#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Data from instance1: %d\n", instance1->data);
    printf("Data from instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Singleton pattern works!\n");
    } else {
        printf("Singleton pattern does not work!\n");
    }

    freeInstance(instance1);
    freeInstance(instance2);

    return 0;
}