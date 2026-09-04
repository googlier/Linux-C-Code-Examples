#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, 0, 0};
    if (instance.value == 0) {
        srand(time(NULL));
        instance.value = rand() % 100;
    }
    return &instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

void setValue(int value) {
    Singleton* instance = getInstance();
    instance->value = value;
}

// Problem: Implement a function that returns a random number between 1 and 100
int getRandomNumber() {
    return getValue();
}

int main() {
    printf("Random Number: %d\n", getRandomNumber());
    setValue(50);
    printf("Updated Value: %d\n", getRandomNumber());
    return 0;
}