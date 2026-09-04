#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Strategy Design Pattern
typedef int (*Strategy)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) return a / b;
    return -1;
}

// Context Design Pattern
typedef struct {
    Strategy strategy;
} Context;

void execute(Context* context, int a, int b) {
    printf("%d\n", context->strategy(a, b));
}

int main() {
    srand(time(NULL));
    int* singletonInstance = getInstance();
    printf("Singleton Instance: %d\n", *singletonInstance);
    freeInstance();

    Context context;
    context.strategy = add;
    execute(&context, 5, 3);

    context.strategy = subtract;
    execute(&context, 5, 3);

    context.strategy = multiply;
    execute(&context, 5, 3);

    context.strategy = divide;
    execute(&context, 5, 3);

    return 0;
}