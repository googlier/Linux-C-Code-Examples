#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Random value between 0 and 99
    return &instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Both instances point to the same memory location\n");
    } else {
        printf("Both instances point to different memory locations\n");
    }

    printf("Value: %d\n", instance1->value);

    return 0;
}