#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.getValue = &getValue;
        initialized = 1;
    }
    return &instance;
}

int getValue() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random value from Singleton: %d\n", singleton->getValue());
    return 0;
}