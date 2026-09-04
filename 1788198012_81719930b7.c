#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
static int *shared_resource = NULL;

int* getInstance() {
    if (shared_resource == NULL) {
        shared_resource = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            shared_resource[i] = rand() % 100;
        }
    }
    return shared_resource;
}

void freeInstance() {
    if (shared_resource != NULL) {
        free(shared_resource);
        shared_resource = NULL;
    }
}

// Factory Design Pattern
typedef int (*Operation)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Operation getOperation(char op) {
    switch (op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int *resource = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");

    // Factory Pattern Usage
    char op = (rand() % 2 == 0) ? '+' : '-';
    Operation opFunc = getOperation(op);
    int a = rand() % 100;
    int b = rand() % 100;
    printf("%d %c %d = %d\n", a, op, b, opFunc(a, b));

    // Cleanup
    freeInstance();

    return 0;
}