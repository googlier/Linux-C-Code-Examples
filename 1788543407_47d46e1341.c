#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE;
    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance1 = getInstance();
    Singleton* singletonInstance2 = getInstance();

    printf("Value in singletonInstance1: %d\n", singletonInstance1->value);
    printf("Value in singletonInstance2: %d\n", singletonInstance2->value);

    if (singletonInstance1 == singletonInstance2) {
        printf("Both instances point to the same memory location.\n");
    } else {
        printf("Instances point to different memory locations.\n");
    }

    return 0;
}