#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Design Pattern
struct Context {
    Strategy strategy;
};

void setStrategy(struct Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(struct Context* context) {
    if (context->strategy != NULL) {
        context->strategy();
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    struct Context context;
    setStrategy(&context, strategyA);
    executeStrategy(&context);

    setStrategy(&context, strategyB);
    executeStrategy(&context);

    return 0;
}