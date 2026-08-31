#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(type) \
    ((type*)(((char*)type##_instance) + sizeof(type##_instance)))

typedef struct {
    int data;
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* Singleton_getInstance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        if (Singleton_instance == NULL) {
            exit(1);
        }
        Singleton_instance->data = 0;
    }
    return Singleton_instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

typedef struct Context {
    Strategy* strategy;
    int value1;
    int value2;
} Context;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void Context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int Context_execute(Context* context) {
    return context->strategy->execute(context->value1, context->value2);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singleton = Singleton_getInstance();
    singleton->data = rand() % 100;

    // Create Strategy and Context
    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};

    Context context;
    context.value1 = rand() % 100;
    context.value2 = rand() % 100;

    // Change strategy dynamically
    Context_setStrategy(&context, &addStrategy);
    printf("Addition: %d + %d = %d\n", context.value1, context.value2, Context_execute(&context));

    Context_setStrategy(&context, &subtractStrategy);
    printf("Subtraction: %d - %d = %d\n", context.value1, context.value2, Context_execute(&context));

    // Free memory
    free(singleton);

    return 0;
}