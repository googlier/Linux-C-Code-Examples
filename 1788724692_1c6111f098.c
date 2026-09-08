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
        instance.value = rand();
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        initialized = 1;
    }

    return &instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int val) {
    getInstance()->value = val;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Initial value: %d\n", singleton->getValue());

    singleton->setValue(42);
    printf("Updated value: %d\n", singleton->getValue());

    return 0;
}