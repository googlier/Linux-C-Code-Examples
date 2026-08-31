#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*getValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == 0) {
        srand(time(NULL));
        instance.data = rand() % 100;
        instance.getValue = &getValue;
    }
    return &instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->data;
}

int main() {
    printf("Random number: %d\n", getInstance()->getValue());
    return 0;
}