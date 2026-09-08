#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

INSTANCE;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    int data;
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = rand() % 100;
    return product;
}

Creator* createCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createProduct;
    return creator;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[10];
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void updateObservers(Subject* subject, int value) {
    subject->value = value;
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(value);
    }
}

void notify(Observer* observer, int value) {
    printf("New value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Creator* creator = createCreator();
    Product* product = creator->factoryMethod();
    printf("Product data: %d\n", product->data);
    free(product);
    free(creator);

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->count = 0;

    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = notify;

    addObserver(subject, observer);

    updateObservers(subject, singleton->value);

    free(singleton);
    free(subject);
    free(observer);

    return 0;
}