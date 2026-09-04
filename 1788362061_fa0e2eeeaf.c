#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
static int instance = 0;

int getInstance() {
    if (instance >= MAX_INSTANCE) {
        printf("Instance limit reached\n");
        exit(1);
    }
    return ++instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int, int);

void add(int a, int b) {
    printf("Result: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Result: %d - %d = %d\n", a, b, a - b);
}

// Context Design Pattern
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void execute(Context *context, int a, int b) {
    if (context->strategy == NULL) {
        printf("No strategy set\n");
        return;
    }
    context->strategy(a, b);
}

int main() {
    srand(time(NULL));
    int a = rand() % 100, b = rand() % 100;

    Context context;
    int choice = getInstance() % 2;

    if (choice == 0) {
        setStrategy(&context, add);
    } else {
        setStrategy(&context, subtract);
    }

    execute(&context, a, b);

    return 0;
}