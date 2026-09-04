#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance
int main() {
    srand(time(NULL));
    getInstance()->value = rand() % 100 + 1;
    printf("Random Number: %d\n", getInstance()->value);
    return 0;
}