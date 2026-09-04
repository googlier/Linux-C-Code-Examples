#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void updateObserver(int newValue) {
    printf("Observed value: %d\n", newValue);
}

// Factory Design Pattern
typedef struct Product {
    void (*use}(void);
} Product;

typedef struct Creator {
    Product* (*createProduct)(void);
} Creator;

Product* createProductA(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() { printf("Using Product A\n"); };
    return product;
}

Product* createProductB(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() { printf("Using Product B\n"); };
    return product;
}

Creator* getCreator(char type) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    if (type == 'A') {
        creator->createProduct = createProductA;
    } else if (type == 'B') {
        creator->createProduct = createProductB;
    }
    return creator;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer;
    observer.update = updateObserver;
    observer.next = NULL;

    addObserver(&subject, &observer);

    Creator* creator = getCreator('A');
    Product* product = creator->createProduct();
    product->use();

    subject.value = singleton->value;
    notifyObservers(&subject);

    free(singleton);
    free(creator);
    free(product);

    return 0;
}