#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int (*increment)(struct Singleton*);
    int (*decrement)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance.value = 0;
        instance.increment = &increment;
        instance.decrement = &decrement;
        count++;
    }
    return &instance;
}

int increment(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int decrement(Singleton* instance) {
    instance->value--;
    return instance->value;
}

// Problem: Implement a simple counter using Singleton Design Pattern that increments and decrements a value.

int main() {
    srand(time(NULL));
    int operations = rand() % 10 + 5;
    Singleton* counter = getInstance();

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            printf("Incremented: %d\n", counter->increment(counter));
        } else {
            printf("Decremented: %d\n", counter->decrement(counter));
        }
    }

    return 0;
}