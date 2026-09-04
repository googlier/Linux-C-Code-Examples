#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(NULL));
    getInstance()->value = rand() % 100;
    printf("Random number: %d\n", getInstance()->value);
    return 0;
}