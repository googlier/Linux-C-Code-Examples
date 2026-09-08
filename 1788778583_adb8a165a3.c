#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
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

// Factory design pattern implementation
typedef struct Product {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

// Command design pattern implementation
typedef struct Command {
    void (*execute)(void*);
} Command;

void executeCommand(Command* command, void* context) {
    command->execute(context);
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    // Factory usage
    Product* product1 = createProduct(1);
    Product* product2 = createProduct(2);
    printf("Product 1 ID: %d\n", product1->id);
    printf("Product 2 ID: %d\n", product2->id);

    // Command usage
    Command command;
    command.execute = (void (*)(void*))printf;
    executeCommand(&command, "Command executed\n");

    return 0;
}