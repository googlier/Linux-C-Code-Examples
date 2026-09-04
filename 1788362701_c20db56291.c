#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance
int main() {
    srand(time(0));
    int randomNum = rand() % 100 + 1;
    Singleton* singleton = getInstance();
    setValue(singleton, randomNum);
    printf("Random Number: %d\n", getValue(singleton));
    return 0;
}