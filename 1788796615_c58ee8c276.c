#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works: Both instances point to the same memory location\n");
    } else {
        printf("Singleton pattern fails: Instances point to different memory locations\n");
    }

    printf("Value: %d\n", instance1->value);

    return 0;
}