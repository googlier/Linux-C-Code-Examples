#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void*);
} Singleton;

Singleton* getInstance(void) {
    static Singleton instance = {0, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = (int (*)(void*))rand;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)(void);
} Factory;

Factory* getFactory(int type) {
    static Factory factories[2] = {{getInstance}};
    return &factories[type % 2];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeStrategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void executeStrategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategies[] = {executeStrategyA, executeStrategyB};

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int type) {
    context->strategy = &strategies[type % 2];
}

void executeContext(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));
    Factory* factory = getFactory(rand() % 2);
    Singleton* instance = factory->createInstance();
    Context context;
    setStrategy(&context, rand() % 2);
    executeContext(&context, instance->getValue(instance));
    return 0;
}