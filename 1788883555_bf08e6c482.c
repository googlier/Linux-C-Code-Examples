#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->getValue = &getValue;
    }
    return instance;
}

int getValue(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random value: %d\n", instance->getValue(instance));
    return 0;
}