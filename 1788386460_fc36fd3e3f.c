#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->value);
    return 0;
}