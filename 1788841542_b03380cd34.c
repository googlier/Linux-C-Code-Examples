#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Problem: Generate a random number and print it
int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->value);
    return 0;
}