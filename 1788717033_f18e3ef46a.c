#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance
int main() {
    srand(time(NULL));
    getInstance()->data = rand() % 100 + 1;
    printf("Random number: %d\n", getInstance()->data);
    return 0;
}