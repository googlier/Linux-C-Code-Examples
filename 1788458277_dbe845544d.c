#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct {
    int data;
    int* arr;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->arr = (int*)malloc(MAX * sizeof(int));
        srand(time(0));
        for (int i = 0; i < MAX; i++) {
            instance->arr[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    int value;
} Product;

typedef struct {
    Product* (*createProduct)(int);
} Creator;

Product* createConcreteProduct(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

Creator* createCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = createConcreteProduct;
    return creator;
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* createAddStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = add;
    return strategy;
}

Strategy* createSubtractStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = subtract;
    return strategy;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Random number: %d\n", singleton->arr[rand() % MAX]);

    Creator* creator = createCreator();
    Product* product = creator->createProduct(10);
    printf("Product value: %d\n", product->value);

    Strategy* strategy = createAddStrategy();
    int result = strategy->execute(5, 3);
    printf("Addition result: %d\n", result);

    free(product);
    free(strategy);
    free(creator);
    free(singleton->arr);
    free(singleton);

    return 0;
}