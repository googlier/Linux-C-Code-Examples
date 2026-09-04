#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Decorator Design Pattern
typedef struct {
    void (*originalFunction)();
    void (*additionalFunction)();
} Decorator;

void additionalFunction() {
    printf("Additional functionality\n");
}

void decorateFunction(Decorator* decorator) {
    decorator->originalFunction = getInstance()->data > 50 ? additionalFunction : NULL;
    decorator->additionalFunction = additionalFunction;
}

void callDecoratedFunction(Decorator* decorator) {
    if (decorator->originalFunction != NULL) {
        decorator->originalFunction();
    }
    decorator->additionalFunction();
}

int main() {
    srand(time(NULL));
    Decorator decorator;
    decorateFunction(&decorator);
    callDecoratedFunction(&decorator);
    return 0;
}