#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    getInstance()->value = rand() % 100 + 1;
    printf("Random Number: %d\n", getInstance()->value);
    return 0;
}