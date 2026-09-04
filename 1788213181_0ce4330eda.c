#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int (*getValue)(void);
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        instance_count++;
        srand(time(NULL));
        instance.data = rand() % 100;
    }

    return &instance;
}

int getValue() {
    Singleton *instance = getInstance();
    return instance->data;
}

void setValue(int value) {
    Singleton *instance = getInstance();
    instance->data = value;
}

int main() {
    Singleton *instance = getInstance();
    printf("Initial value: %d\n", instance->getValue());

    instance->setValue(42);
    printf("Updated value: %d\n", instance->getValue());

    return 0;
}