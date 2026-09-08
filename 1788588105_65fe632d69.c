#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Method Pattern
typedef struct Product {
    int price;
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(int);
} Creator;

Product* createProduct(int price) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->price = price;
    return product;
}

Creator creator = {createProduct};

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int newValue) {
    while (observers != NULL) {
        observers->update(newValue);
        observers = observers->next;
    }
}

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

// Command Pattern
typedef struct Command {
    void (*execute)(int);
} Command;

void executeCommand(Command* command, int value) {
    command->execute(value);
}

Command createCommand(void (*execute)(int)) {
    Command command;
    command.execute = execute;
    return command;
}

void setSingletonValue(int value) {
    getInstance(value);
}

void updatePrice(int newValue) {
    printf("Price updated to %d\n", newValue);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setSingletonValue(randomValue);

    Product* product = creator.factoryMethod(randomValue);
    printf("Initial product price: %d\n", product->price);

    Observer* observer = createObserver(updatePrice);
    observer->next = NULL;

    Command command = createCommand(executeCommand);
    command.execute = (void (*)(int))updatePrice;
    executeCommand(&command, randomValue + 10);

    notifyObservers(observer, randomValue + 20);

    free(product);
    free(observer);

    return 0;
}