#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
} *singletonInstance = NULL;

struct Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singletonInstance->value = rand() % 100;
    }
    return singletonInstance;
}

void freeInstance() {
    if (singletonInstance != NULL) {
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

int main() {
    srand(time(0));

    struct Singleton* instance1 = getInstance();
    struct Singleton* instance2 = getInstance();

    printf("Value from instance1: %d\n", instance1->value);
    printf("Value from instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    freeInstance();

    return 0;
}