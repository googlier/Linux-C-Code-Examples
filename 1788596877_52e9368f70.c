#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        instance.index = 0;
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

// Decorator Design Pattern
typedef struct {
    Singleton* singleton;
    int (*originalFunction)();
} Decorator;

int originalFunction() {
    Singleton* instance = getInstance();
    return instance->data[instance->index++];
}

Decorator* createDecorator() {
    Decorator* decorator = (Decorator*)malloc(sizeof(Decorator));
    decorator->singleton = getInstance();
    decorator->originalFunction = originalFunction;
    return decorator;
}

int decoratedFunction(Decorator* decorator) {
    return decorator->originalFunction();
}

int main() {
    Decorator* decorator = createDecorator();
    for (int i = 0; i < 5; i++) {
        printf("%d\n", decoratedFunction(decorator));
    }
    free(decorator->singleton->data);
    free(decorator->singleton);
    free(decorator);
    return 0;
}