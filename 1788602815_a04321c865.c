#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int x) {
    printf("Adding %d\n", x);
}

void executeSubtract(int x) {
    printf("Subtracting %d\n", x);
}

Strategy strategies[] = {executeAdd, executeSubtract};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Factory Pattern
typedef struct Product {
    int value;
} Product;

Product* createProduct(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

Observer* head = NULL;

void addObserver(Observer* observer) {
    observer->next = head;
    head = observer;
}

void notifyObservers(int value) {
    Observer* observer = head;
    while (observer != NULL) {
        observer->update(value);
        observer = observer->next;
    }
}

void observerUpdate(int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy* strategy = strategies[rand() % strategyCount];
    strategy(singleton->value);

    Product* product = createProduct(singleton->value);
    printf("Product value: %d\n", product->value);
    free(product);

    Observer observer = {observerUpdate, NULL};
    addObserver(&observer);

    notifyObservers(singleton->value);

    return 0;
}