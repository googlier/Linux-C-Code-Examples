#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton design pattern implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory design pattern implementation
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton(void) {
    Singleton* instance = getInstance();
    instance->data = rand() % 100;
}

Factory factory = {createSingleton};

// Builder design pattern implementation
typedef struct {
    int* parts;
    int size;
} Product;

Product* buildProduct(int count) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->parts = (int*)malloc(count * sizeof(int));
    product->size = count;
    for (int i = 0; i < count; i++) {
        product->parts[i] = rand() % 100;
    }
    return product;
}

// Observer design pattern implementation
typedef struct {
    int value;
    void (*update)(int);
} Observer;

void notify(Observer* observer, int value) {
    observer->value = value;
    observer->update(value);
}

// Command design pattern implementation
typedef struct {
    void (*execute)(void);
} Command;

void executeFactory(void) {
    factory.create();
}

Command command = {executeFactory};

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);

    factory.create();
    Singleton* instance2 = getInstance();
    printf("Singleton data (after factory creation): %d\n", instance2->data);

    Product* product = buildProduct(5);
    printf("Product parts: ");
    for (int i = 0; i < product->size; i++) {
        printf("%d ", product->parts[i]);
    }
    printf("\n");

    Observer observer = {0, notify};
    observer.update = [](int value) { printf("Observer notified with value: %d\n", value); };
    notify(&observer, 42);

    command.execute();

    free(product->parts);
    free(product);

    return 0;
}