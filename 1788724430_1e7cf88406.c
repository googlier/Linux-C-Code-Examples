#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design pattern: Singleton
// Problem: Implement a Singleton pattern to manage a counter that increments each time a function is called.

#define MAX_COUNT 100

typedef struct {
    int count;
    int (*increment)(void);
} Counter;

Counter* getCounter(void) {
    static Counter instance = {0, NULL};
    if (instance.increment == NULL) {
        instance.increment = &incrementCounter;
    }
    return &instance;
}

int incrementCounter(void) {
    Counter* counter = getCounter();
    if (counter->count < MAX_COUNT) {
        return ++counter->count;
    }
    return -1; // Error: Counter reached maximum limit
}

int main(void) {
    srand(time(NULL)); // Seed for random number generation

    for (int i = 0; i < 120; i++) {
        int result = incrementCounter();
        if (result == -1) {
            printf("Counter reached maximum limit\n");
            break;
        }
        printf("Counter value: %d\n", result);
    }

    return 0;
}