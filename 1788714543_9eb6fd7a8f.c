#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProductA {
    Product base;
    void use() {
        printf("Using ConcreteProductA with data: %d\n", getInstance()->data);
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product base;
    void use() {
        printf("Using ConcreteProductB with data: %d\n", getInstance()->data);
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)malloc(sizeof(ConcreteProductA));
    } else if (type == 'B') {
        return (Product*)malloc(sizeof(ConcreteProductB));
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

typedef struct ConcreteStrategyA {
    Strategy base;
    void execute() {
        printf("Executing StrategyA\n");
    }
} ConcreteStrategyA;

typedef struct ConcreteStrategyB {
    Strategy base;
    void execute() {
        printf("Executing StrategyB\n");
    }
} ConcreteStrategyB;

Strategy* chooseStrategy(char type) {
    if (type == 'A') {
        return (Strategy*)malloc(sizeof(ConcreteStrategyA));
    } else if (type == 'B') {
        return (Strategy*)malloc(sizeof(ConcreteStrategyB));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    char type = (rand() % 2 == 0) ? 'A' : 'B';
    Product* product = createProduct(type);
    product->use();

    Strategy* strategy = chooseStrategy(type);
    strategy->execute();

    free(product);
    free(strategy);

    return 0;
}