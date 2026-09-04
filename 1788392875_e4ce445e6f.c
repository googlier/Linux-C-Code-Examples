#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_RANDOM_NUMBER 100

typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    instance.value = rand() % (MAX_RANDOM_NUMBER + 1);
    return &instance;
}

void printRandomNumber() {
    Singleton* instance = getSingletonInstance();
    printf("Random Number: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    printRandomNumber();
    return 0;
}