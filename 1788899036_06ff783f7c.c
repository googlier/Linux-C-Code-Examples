#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*operation)(void);
} Product;

typedef struct ConcreteProductA {
    void operation(void) {
        printf("ConcreteProductA operation\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void operation(void) {
        printf("ConcreteProductB operation\n");
    }
} ConcreteProductB;

Product* createProduct(int type) {
    if (type == 0) {
        return (Product*)malloc(sizeof(ConcreteProductA));
    } else {
        return (Product*)malloc(sizeof(ConcreteProductB));
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct ConcreteStrategyAdd {
    void execute(int num) {
        printf("Add: %d\n", num + 10);
    }
} ConcreteStrategyAdd;

typedef struct ConcreteStrategySubtract {
    void execute(int num) {
        printf("Subtract: %d\n", num - 10);
    }
} ConcreteStrategySubtract;

void context(Strategy *strategy, int num) {
    strategy->execute(num);
}

int main() {
    srand(time(0));

    // Singleton
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory
    Product *product = createProduct(rand() % 2);
    product->operation();

    // Strategy
    Strategy *strategy = (rand() % 2 == 0) ? (Strategy*)malloc(sizeof(ConcreteStrategyAdd)) : (Strategy*)malloc(sizeof(ConcreteStrategySubtract));
    context(strategy, rand() % 100);

    return 0;
}