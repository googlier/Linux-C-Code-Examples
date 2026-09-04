#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        *instance = rand() % 100;
    }
    return *instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Design Pattern
typedef int (*FactoryFunction)();

FactoryFunction createFactory(int type) {
    switch (type) {
        case 1:
            return getInstance;
        default:
            fprintf(stderr, "Unknown type\n");
            exit(1);
    }
}

int main() {
    srand(time(NULL));
    FactoryFunction factory = createFactory(1);
    int result = factory();
    printf("Generated number: %d\n", result);
    freeInstance();
    return 0;
}