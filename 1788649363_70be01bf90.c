#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void);
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    static int initialized = 0;
    if (!initialized) {
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        initialized = 1;
    }
    return &instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->data;
}

void setValue(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance. Print the value.

int main() {
    srand(time(NULL));
    setValue(rand() % 100 + 1);
    printf("Random number: %d\n", getValue());
    return 0;
}