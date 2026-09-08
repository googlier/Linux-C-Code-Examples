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
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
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
    else return 0;
}

int main() {
    srand(time(0));

    int* num = getInstance();
    printf("Random Number: %d\n", *num);
    freeInstance();

    Strategy strategy = add;
    int a = 10, b = 5;
    printf("Result: %d\n", strategy(a, b));

    return 0;
}