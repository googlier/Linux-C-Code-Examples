#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_MAX 1

typedef struct Singleton {
    int value;
    int instanceCount;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instanceCount = 0;
    }
    instance->instanceCount++;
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

void setStrategy(Strategy** strategy, char type) {
    if (type == 'A') {
        *strategy = (Strategy*)malloc(sizeof(ConcreteStrategyA));
    } else if (type == 'B') {
        *strategy = (Strategy*)malloc(sizeof(ConcreteStrategyB));
    }
}

// Command Design Pattern
typedef struct Command {
    void (*execute)();
} Command;

typedef struct ConcreteCommand {
    Command base;
    Strategy* strategy;
    void execute() {
        strategy->execute();
    }
} ConcreteCommand;

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton instance count: %d\n", singleton->instanceCount);

    char randomType = rand() % 2 ? 'A' : 'B';
    Product* product = createProduct(randomType);
    product->use();

    Strategy* strategy;
    setStrategy(&strategy, randomType);
    strategy->execute();

    Command* command = (Command*)malloc(sizeof(ConcreteCommand));
    command->strategy = strategy;
    command->execute();

    free(singleton);
    free(product);
    free(strategy);
    free(command);

    return 0;
}