#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;

    if (firstTime) {
        instance.value = rand() % 100;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        firstTime = 0;
    }

    return &instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int value) {
    getInstance()->value = value;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Initial value: %d\n", instance->getValue());

    instance->setValue(42);
    printf("Updated value: %d\n", instance->getValue());

    return 0;
}