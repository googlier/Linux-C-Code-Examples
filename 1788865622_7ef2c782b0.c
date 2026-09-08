#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Pattern
typedef struct {
    int (*create)();
} Creator;

typedef struct {
    int value;
} Product;

Product* createProduct() {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = rand() % 100;
    return p;
}

Creator creator = {
    .create = createProduct
};

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeStrategyA() {
    printf("Executing strategy A\n");
}

void executeStrategyB() {
    printf("Executing strategy B\n");
}

Strategy strategyA = {
    .execute = executeStrategyA
};

Strategy strategyB = {
    .execute = executeStrategyB
};

int main() {
    srand(time(0));

    Product** products = (Product**)malloc(SIZE * sizeof(Product*));
    for (int i = 0; i < SIZE; i++) {
        products[i] = creator.create();
        printf("Product %d: %d\n", i, products[i]->value);
    }

    Strategy* strategy = (rand() % 2 == 0) ? &strategyA : &strategyB;
    strategy->execute();

    for (int i = 0; i < SIZE; i++) {
        free(products[i]);
    }
    free(products);

    return 0;
}