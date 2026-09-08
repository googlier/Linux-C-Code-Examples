#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef int (*Operation)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void performOperation(int a, int b, Operation op) {
    printf("Result: %d\n", op(a, b));
}

int main() {
    srand(time(0));
    int* randomNumber = getInstance();
    printf("Random Number: %d\n", *randomNumber);
    freeInstance();

    performOperation(10, 5, add);
    performOperation(10, 5, subtract);

    return 0;
}