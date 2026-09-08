#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int value;
} Product;

Product* createProduct(int value) {
    Product *product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

// Observer Pattern
typedef struct {
    void (*update)(int);
} Observer;

void observer1(int value) {
    printf("Observer 1: %d\n", value);
}

void observer2(int value) {
    printf("Observer 2: %d\n", value * 3);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singleton->data);

    Product *product = createProduct(rand() % 50);
    printf("Product Value: %d\n", product->value);

    Strategy *strategy = (rand() % 2) == 0 ? strategyA : strategyB;
    strategy->execute(product->value);

    Observer *observers[2] = {observer1, observer2};
    for (int i = 0; i < 2; i++) {
        observers[i]->update(product->value);
    }

    free(singleton);
    free(product);
    return 0;
}