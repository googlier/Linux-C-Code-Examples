#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.increment = (int (*)(struct Singleton*))increment;
        initialized = 1;
    }
    return &instance;
}

int increment(Singleton* s) {
    s->data++;
    return s->data;
}

// Problem: Implement a function to generate a random number between 1 and 100 and increment it using a Singleton design pattern.

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", randomNumber);
    printf("Incremented Number: %d\n", instance->increment(instance));
    return 0;
}