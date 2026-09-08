#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value in instance1: %d\n", instance1->value);
    printf("Value in instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    return 0;
}