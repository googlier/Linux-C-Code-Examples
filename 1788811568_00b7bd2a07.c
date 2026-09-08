#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProduct {
    Product base;
    int data;
} ConcreteProduct;

void useProduct(Product* product) {
    ConcreteProduct* cp = (ConcreteProduct*)product;
    printf("Using product with data: %d\n", cp->data);
}

Product* createProduct(int data) {
    ConcreteProduct* product = (ConcreteProduct*)malloc(sizeof(ConcreteProduct));
    product->base.use = useProduct;
    product->data = data;
    return (Product*)product;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

typedef struct ConcreteStrategy {
    Strategy base;
    int value;
} ConcreteStrategy;

void executeStrategy(Strategy* strategy) {
    ConcreteStrategy* cs = (ConcreteStrategy*)strategy;
    printf("Executing strategy with value: %d\n", cs->value);
}

Strategy* createStrategy(int value) {
    ConcreteStrategy* strategy = (ConcreteStrategy*)malloc(sizeof(ConcreteStrategy));
    strategy->base.execute = executeStrategy;
    strategy->value = value;
    return (Strategy*)strategy;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(struct Command*);
} Command;

typedef struct ConcreteCommand {
    Command base;
    Strategy* strategy;
} ConcreteCommand;

void executeCommand(Command* command) {
    ConcreteCommand* cc = (ConcreteCommand*)command;
    cc->strategy->base.execute(cc->strategy);
}

Command* createCommand(Strategy* strategy) {
    ConcreteCommand* command = (ConcreteCommand*)malloc(sizeof(ConcreteCommand));
    command->base.execute = executeCommand;
    command->strategy = strategy;
    return (Command*)command;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;
    printf("Singleton value: %d\n", singleton->value);

    Product* product = createProduct(singleton->value);
    product->base.use(product);

    Strategy* strategy = createStrategy(product->data);
    strategy->base.execute(strategy);

    Command* command = createCommand(strategy);
    command->base.execute(command);

    free(product);
    free(strategy);
    free(command);

    return 0;
}