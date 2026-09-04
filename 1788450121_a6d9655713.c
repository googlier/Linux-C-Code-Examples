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

void setSingletonValue(int value) {
    getInstance()->value = value;
}

int getSingletonValue() {
    return getInstance()->value;
}

// Problem: Generate a random number between 1 and 100, set it as a singleton value, and then print it.

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    setSingletonValue(randomNumber);
    printf("Random Number: %d\n", getSingletonValue());
    return 0;
}