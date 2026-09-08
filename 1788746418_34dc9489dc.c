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
    srand(time(0));
    int randomValue = rand() % 100;
    getInstance()->value = randomValue;
    printf("Random value: %d\n", getInstance()->value);
    return 0;
}