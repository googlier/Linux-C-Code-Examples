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

// Factory Design Pattern
typedef int (*FactoryFunction)();

FactoryFunction createRandomNumberGenerator() {
    if (rand() % 2 == 0) {
        return getInstance;
    } else {
        return getInstance;
    }
}

int main() {
    srand(time(NULL));

    FactoryFunction factory = createRandomNumberGenerator();
    int* randomNumber = factory();
    printf("Random Number: %d\n", *randomNumber);

    free(randomNumber);
    return 0;
}