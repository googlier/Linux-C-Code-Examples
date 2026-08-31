```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonInstance ((SingletonClassName*)0x12345678)
#define SingletonInstanceCheck ((SingletonClassName*)0x87654321)

typedef struct Singleton {
    int data;
    struct Singleton *instance;
    struct Singleton *nextInstance;
} Singleton;

void Singleton_Init(Singleton *self, int data) {
    self->data = data;
    self->instance = SingletonInstance;
    self->nextInstance = SingletonInstanceCheck;
}

Singleton *Singleton_GetInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        Singleton_Init(&instance, 42);
        initialized = 1;
    }
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}
```