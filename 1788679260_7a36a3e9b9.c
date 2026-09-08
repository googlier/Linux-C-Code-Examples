#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef int (*FactoryFunc)();

int createRandomNumber() {
    return rand();
}

FactoryFunc getFactoryFunction(int type) {
    switch (type) {
        case 1:
            return createRandomNumber;
        default:
            return NULL;
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    int* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", *singletonInstance);

    FactoryFunc factoryFunc = getFactoryFunction(1);
    if (factoryFunc != NULL) {
        int randomNumber = factoryFunc();
        printf("Random Number: %d\n", randomNumber);
    } else {
        printf("Factory function not found\n");
    }

    return 0;
}