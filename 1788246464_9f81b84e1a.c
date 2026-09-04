#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->getValue = &getValue;
    }
    return instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->getValue());
    return 0;
}