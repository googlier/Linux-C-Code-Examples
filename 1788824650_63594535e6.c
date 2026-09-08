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
    static Singleton instance;
    static int init = 0;
    if (!init) {
        instance.value = 0;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        init = 1;
    }
    return &instance;
}

int getValue(Singleton* instance) {
    return instance->value;
}

void setValue(Singleton* instance, int val) {
    instance->value = val;
}

// Problem: Implement a program that uses the Singleton design pattern to generate a random number between 1 and 100 every second and display it.

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    while (1) {
        int randomNum = (rand() % 100) + 1;
        setValue(singleton, randomNum);
        printf("Random Number: %d\n", getValue(singleton));
        sleep(1);
    }
    return 0;
}