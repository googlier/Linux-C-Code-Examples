#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instanceCount++;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Both instances point to the same memory location\n");
    } else {
        printf("Different instances\n");
    }

    printf("Instance1 value: %d\n", instance1->value);
    printf("Instance2 value: %d\n", instance2->value);

    return 0;
}