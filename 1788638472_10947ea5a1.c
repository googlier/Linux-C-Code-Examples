#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Product {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int x) {
    printf("Strategy 1: %d * 2 = %d\n", x, x * 2);
}

void strategy2(int x) {
    printf("Strategy 2: %d + 5 = %d\n", x, x + 5);
}

void executeStrategy(Strategy* strategy, int x) {
    strategy->execute(x);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Product* product1 = createProduct(1);
    Product* product2 = createProduct(2);

    Strategy strategy1Obj = {strategy1};
    Strategy strategy2Obj = {strategy2};

    executeStrategy(&strategy1Obj, product1->id);
    executeStrategy(&strategy2Obj, product2->id);

    free(product1);
    free(product2);

    return 0;
}