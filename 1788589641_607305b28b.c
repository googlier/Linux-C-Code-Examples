#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int* (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->getValue = getValue;
        instance->setValue = setValue;
    }
    return instance;
}

int getValue() {
    return instance->value;
}

void setValue(int value) {
    instance->value = value;
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    getInstance()->setValue(num);
    printf("Random number: %d\n", getInstance()->getValue());
    return 0;
}