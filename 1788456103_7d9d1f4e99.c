#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(struct Singleton*);
    void (*setValue)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = [](Singleton* s) -> int { return s->data; };
        instance.setValue = [](Singleton* s, int v) { s->data = v; };
    }
    return &instance;
}

// Factory Method Design Pattern
typedef Singleton* (*FactoryMethod)();

FactoryMethod factory = getInstance;

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* singleton = factory();
    singleton->setValue(singleton, value);
    printf("Singleton Value: %d\n", singleton->getValue(singleton));
    return 0;
}