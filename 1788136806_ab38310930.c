```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassNameInit SingletonInit
#define SingletonClassNameInstance SingletonInstance

typedef struct {
    int value;
} Singleton;

void SingletonInit(Singleton* instance, int value) {
    instance->value = value;
}

Singleton* SingletonInstance() {
    static Singleton instance;
    return &instance;
}

// Problem: Generate and print a random number between 1 and 100 every second

int main() {
    srand(time(NULL));
    while (1) {
        int random_number = (rand() % 100) + 1;
        printf("Random Number: %d\n", random_number);
        sleep(1);
    }
    return 0;
}
```