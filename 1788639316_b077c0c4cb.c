#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;

    if (firstTime) {
        srand(time(NULL));
        instance.data = rand() % 100;
        instance.getValue = &getValue;
        firstTime = 0;
    }

    return &instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance.
//          Implement a function to retrieve the stored value.

int main() {
    printf("Random number from Singleton: %d\n", getInstance()->getValue());
    return 0;
}