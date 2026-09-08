#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct ConcreteProductA {
    Product base;
    void use(void) {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product base;
    void use(void) {
        printf("Using Product B\n");
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        static ConcreteProductA productA;
        return (Product*)&productA;
    } else if (type == 'B') {
        static ConcreteProductB productB;
        return (Product*)&productB;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct ConcreteStrategyAdd {
    Strategy base;
    void execute(int x) {
        printf("Added: %d\n", x + 5);
    }
} ConcreteStrategyAdd;

typedef struct ConcreteStrategySubtract {
    Strategy base;
    void execute(int x) {
        printf("Subtracted: %d\n", x - 3);
    }
} ConcreteStrategySubtract;

Strategy* createStrategy(char type) {
    if (type == 'A') {
        static ConcreteStrategyAdd strategyA;
        return (Strategy*)&strategyA;
    } else if (type == 'B') {
        static ConcreteStrategySubtract strategyB;
        return (Strategy*)&strategyB;
    }
    return NULL;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Product* product = createProduct('A');
    product->use();

    Strategy* strategy = createStrategy('B');
    strategy->execute(10);

    return 0;
}