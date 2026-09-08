#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
static int *instance = NULL;

int getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % MAX_NUM;
    }
    return *instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Pattern
typedef int (*FactoryMethod)();

typedef struct {
    FactoryMethod create;
} Factory;

Factory factory1 = {getInstance};

int main() {
    srand(time(NULL));

    int num1 = factory1.create();
    printf("Random number: %d\n", num1);

    freeInstance();

    return 0;
}