#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        initialized = 1;
    }
    return &instance;
}

int getValue() {
    return getInstance()->data;
}

void setValue(int value) {
    getInstance()->data = value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    getInstance()->setValue(randomValue);
    printf("Random Value: %d\n", getInstance()->getValue());
    return 0;
}