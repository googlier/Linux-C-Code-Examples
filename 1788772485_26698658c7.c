#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Operation)(int, int);
struct Context {
    Operation operation;
    int operand1, operand2;
};

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

void executeOperation(struct Context *context) {
    context->operation(context->operand1, context->operand2);
}

int main() {
    srand(time(0));

    struct Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    struct Context context;
    context.operand1 = rand() % 100;
    context.operand2 = rand() % 100;

    Operation operations[] = {add, subtract};
    int operationIndex = rand() % 2;
    context.operation = operations[operationIndex];

    executeOperation(&context);

    return 0;
}