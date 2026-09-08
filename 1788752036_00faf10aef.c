#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = 0;
    }
    return instance;
}

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

// Problem: Implement a simple program that generates a random number and uses a Singleton to store and retrieve it

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setValue(randomValue);
    printf("Random Value: %d\n", getValue());
    return 0;
}