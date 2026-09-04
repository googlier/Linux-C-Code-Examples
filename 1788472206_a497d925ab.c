#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
    struct Singleton *instance;
} *instance = NULL;

struct Singleton* getSingletonInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    struct Singleton *singletonInstance = getSingletonInstance(randomValue);
    printf("Random Number: %d\n", singletonInstance->value);
    return 0;
}