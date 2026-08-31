#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value from instance1: %d\n", instance1->value);
    printf("Value from instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    return 0;
}