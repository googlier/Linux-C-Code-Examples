#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Singleton pattern enforced!\n");
    } else {
        printf("Singleton pattern violated!\n");
    }

    return 0;
}