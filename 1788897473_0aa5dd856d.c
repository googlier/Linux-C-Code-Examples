#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        instance.value = rand() % 100;
        created = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef void (*Strategy)(int*);

void strategyA(int* data) {
    *data += 10;
}

void strategyB(int* data) {
    *data -= 5;
}

typedef struct {
    Strategy execute;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->execute = strategy;
}

// Factory Pattern
typedef Singleton* (*Factory)();

Singleton* createSingleton() {
    return getInstance();
}

Factory getFactory(const char* pattern) {
    if (strcmp(pattern, "Singleton") == 0) {
        return createSingleton;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Context context;
    setStrategy(&context, strategyA);

    int data = 0;
    context.execute(&data);
    printf("Data after strategyA: %d\n", data);

    Factory factory = getFactory("Singleton");
    if (factory) {
        Singleton* singleton = factory();
        printf("Singleton value: %d\n", singleton->value);
    } else {
        printf("Factory not found\n");
    }

    return 0;
}