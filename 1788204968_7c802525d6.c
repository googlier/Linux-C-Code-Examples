#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        if (instance == NULL) {
            return NULL; // Handle memory allocation failure
        }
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

// Factory Design Pattern
typedef struct {
    int (*create)();
    void (*destroy)();
} Factory;

Factory createFactory() {
    Factory factory = {getInstance, freeInstance};
    return factory;
}

int main() {
    srand(time(NULL));
    Factory factory = createFactory();
    int *number = factory.create();
    printf("Random Number: %d\n", *number);
    factory.destroy();
    return 0;
}