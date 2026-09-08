#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        Singleton::instance->value = 0;
    }
    return Singleton::instance;
}

void incrementValue() {
    getInstance()->value++;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % ARRAY_SIZE;

    incrementValue();

    printf("Random value: %d\n", randomValue);
    printf("Current Singleton Value: %d\n", getValue());

    return 0;
}