#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(void);
    int (*decrement)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = 0;
        instance.increment = (int (*)()) (void*) &increment;
        instance.decrement = (int (*)()) (void*) &decrement;
        initialized = 1;
    }

    return &instance;
}

int increment() {
    Singleton* instance = getInstance();
    instance->value++;
    return instance->value;
}

int decrement() {
    Singleton* instance = getInstance();
    instance->value--;
    return instance->value;
}

// Problem: Implement a function that generates a random number between 1 and 100 and uses a Singleton to track the count of how many times this function is called.

void randomFunction() {
    static int count = 0;
    int randomNumber = rand() % 100 + 1;
    count = increment();
    printf("Random Number: %d\n", randomNumber);
    printf("Function called %d times\n", count);
}

int main() {
    srand(time(NULL));

    // Call the randomFunction multiple times to see the count
    for (int i = 0; i < 5; i++) {
        randomFunction();
    }

    return 0;
}