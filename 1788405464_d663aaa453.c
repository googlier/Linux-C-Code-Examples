#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int val) {
    getInstance()->value = val;
}

// Problem: Generate a random number between 1 and 100 and store it in the singleton instance

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    setValue(randomValue);
    printf("Random value: %d\n", getValue());
    return 0;
}