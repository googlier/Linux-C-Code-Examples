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
        srand(time(0));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value in instance1: %d\n", instance1->value);
    printf("Value in instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    return 0;
}