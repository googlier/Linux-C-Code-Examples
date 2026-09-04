#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(0));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

void destroyProduct(Product* product) {
    free(product);
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void updateObserver(Observer* observer) {
    printf("Observer %d received update\n", observer->id);
}

Observer* createObserver(int id) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->id = id;
    observer->update = updateObserver;
    observer->next = NULL;
    return observer;
}

void add_observer(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

int main() {
    Singleton* singleton = getSingleton();
    printf("Singleton value: %d\n", singleton->value);

    Observer* observer1 = createObserver(1);
    Observer* observer2 = createObserver(2);

    add_observer(&observer1, observer2);

    notifyObservers(observer1);

    destroyProduct(createProduct(1));
    destroyProduct(createProduct(2));

    free(observer1);
    free(observer2);

    return 0;
}