#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* singletonInstance = NULL;

int* SingletonGetInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int));
        *singletonInstance = rand() % 100;
    }
    return singletonInstance;
}

// Factory Design Pattern
typedef int (*FactoryMethod)();

int ConcreteProductA() {
    return 10;
}

int ConcreteProductB() {
    return 20;
}

FactoryMethod FactoryGetProduct(char type) {
    if (type == 'A') {
        return &ConcreteProductA;
    } else if (type == 'B') {
        return &ConcreteProductB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    int* instance = SingletonGetInstance();
    printf("Singleton Value: %d\n", *instance);

    // Using Factory Pattern
    FactoryMethod productA = FactoryGetProduct('A');
    FactoryMethod productB = FactoryGetProduct('B');

    printf("Product A: %d\n", productA());
    printf("Product B: %d\n", productB());

    free(instance);

    return 0;
}