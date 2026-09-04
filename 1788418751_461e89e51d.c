#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    int index = rand() % MAX_INSTANCES;

    if (instance[index] == NULL) {
        instance[index] = (Singleton*)malloc(sizeof(Singleton));
        instance[index]->value = rand() % 100;
    }

    return instance[index];
}

// Strategy Design Pattern
typedef void (*Operation)(int);

void add(int x) {
    printf("Add: %d\n", x);
}

void subtract(int x) {
    printf("Subtract: %d\n", x);
}

void multiply(int x) {
    printf("Multiply: %d\n", x);
}

void operate(Operation op, int x) {
    op(x);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Operation ops[] = {add, subtract, multiply};
    int opIndex = rand() % 3;
    operate(ops[opIndex], singleton->value);

    return 0;
}