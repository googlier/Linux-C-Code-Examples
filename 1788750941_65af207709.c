#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*generateValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.generateValue = &generateValue;
        initialized = 1;
    }
    return &instance;
}

int generateValue() {
    srand(time(0));
    return rand() % 100;
}

// Strategy Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// Context Pattern
typedef struct {
    Strategy* strategy;
    int a;
    int b;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int execute(Context* context) {
    return context->strategy->operation(context->a, context->b);
}

int main() {
    Context context;
    context.a = 10;
    context.b = 5;

    Strategy addStrategy = {&add};
    Strategy subtractStrategy = {&subtract};

    setStrategy(&context, &addStrategy);
    printf("Add: %d\n", execute(&context));

    setStrategy(&context, &subtractStrategy);
    printf("Subtract: %d\n", execute(&context));

    Singleton* singleton = getInstance();
    singleton->value = singleton->generateValue();
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}