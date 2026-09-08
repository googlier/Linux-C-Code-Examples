#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    Product base;
    void use() {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product base;
    void use() {
        printf("Using Product B\n");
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
    void (*execute)();
} Strategy;

typedef struct ConcreteStrategyA {
    Strategy base;
    void execute() {
        printf("Executing Strategy A\n");
    }
} ConcreteStrategyA;

typedef struct ConcreteStrategyB {
    Strategy base;
    void execute() {
        printf("Executing Strategy B\n");
    }
} ConcreteStrategyB;

Strategy* createStrategy(char type) {
    if (type == 'A') {
        return (Strategy*)malloc(sizeof(ConcreteStrategyA));
    } else if (type == 'B') {
        return (Strategy*)malloc(sizeof(ConcreteStrategyB));
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    Product *product = createProduct(rand() % 2 == 0 ? 'A' : 'B');
    product->use();
    free(product);

    // Strategy Pattern Usage
    Strategy *strategy = createStrategy(rand() % 2 == 0 ? 'A' : 'B');
    strategy->execute();
    free(strategy);

    return 0;
}