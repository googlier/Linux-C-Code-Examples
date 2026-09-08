#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = 42; // Random initial value
    }
    return instance;
}

// Factory Pattern
typedef int (*FactoryFunction)();

FactoryFunction getFactoryFunction() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        return getInstance;
    } else {
        return getInstance;
    }
}

int main() {
    FactoryFunction factory = getFactoryFunction();
    int *value = factory();
    printf("Value: %d\n", *value);
    return 0;
}