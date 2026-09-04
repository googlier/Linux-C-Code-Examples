#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClassName Singleton
#define SingletonClassNamePtr Singleton*

typedef struct SingletonClass {
    int data;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int Add(int a, int b) {
    return a + b;
}

int Subtract(int a, int b) {
    return a - b;
}

int Multiply(int a, int b) {
    return a * b;
}

int Divide(int a, int b) {
    if (b == 0) {
        return 0;
    }
    return a / b;
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
    int a;
    int b;
} Context;

int ContextExecute(Context* context) {
    if (context->strategy == NULL) {
        return -1;
    }
    return context->strategy->execute(context->a, context->b);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = SingletonGetInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Strategy Pattern Usage
    Strategy* strategies[4] = {Add, Subtract, Multiply, Divide};
    Context context;
    context.a = rand() % 100;
    context.b = rand() % 100;

    int index = rand() % 4;
    context.strategy = strategies[index];

    printf("Using strategy %d\n", index);
    printf("Result: %d\n", ContextExecute(&context));

    return 0;
}