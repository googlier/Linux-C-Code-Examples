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
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        initialized = 1;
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

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Initial Value: %d\n", instance->getValue());
    instance->setValue(42);
    printf("Updated Value: %d\n", instance->getValue());
    return 0;
}