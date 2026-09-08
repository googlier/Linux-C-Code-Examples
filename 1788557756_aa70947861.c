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

// Factory Design Pattern
typedef struct Product {
    int type;
    struct Product* (*create)();
} Product;

Product* createProduct(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    product->create = createProduct;
    return product;
}

// Factory Method Design Pattern
typedef struct Creator {
    Product* (*factoryMethod)();
    void (*operation)();
} Creator;

void creatorOperation(Creator* creator) {
    Product* product = creator->factoryMethod();
    printf("Product Type: %d\n", product->type);
    free(product);
}

Creator* concreteCreator1() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createProduct;
    creator->operation = creatorOperation;
    return creator;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)();
} Command;

void executeCommand(Command* command) {
    command->execute();
}

void createCommand(void (*execute)()) {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = execute;
    executeCommand(command);
    free(command);
}

void commandExecute() {
    printf("Command Executed\n");
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Creator* creator = concreteCreator1();
    creator->operation(creator);

    createCommand(commandExecute);

    return 0;
}