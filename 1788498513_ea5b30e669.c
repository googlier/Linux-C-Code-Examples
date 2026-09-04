#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
    int size;
    int isInitialized;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    if (!instance.isInitialized) {
        instance.data = (int *)malloc(SIZE * sizeof(int));
        instance.count = 0;
        instance.size = SIZE;
        instance.isInitialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int value;
} Product;

typedef struct {
    Product *(*createProduct)();
} Creator;

Product *createConcreteProduct() {
    Product *product = (Product *)malloc(sizeof(Product));
    product->value = rand() % 100;
    return product;
}

Creator *getCreator() {
    static Creator creator = {createConcreteProduct};
    return &creator;
}

// Observer Design Pattern
typedef struct {
    int id;
    void (*update)(int);
} Observer;

typedef struct {
    Observer **observers;
    int count;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject *subject, int value) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(value);
    }
}

Subject subject = {NULL, 0};

void updateObserver(int value) {
    printf("Observer %d received: %d\n", subject.observers[0]->id, value);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    singleton->data[singleton->count++] = rand() % 100;

    Creator *creator = getCreator();
    Product *product = creator->createProduct();
    printf("Product value: %d\n", product->value);

    Observer *observer = (Observer *)malloc(sizeof(Observer));
    observer->id = 1;
    observer->update = updateObserver;
    addObserver(&subject, observer);

    notifyObservers(&subject, singleton->data[0]);

    free(product);
    free(observer);
    free(singleton->data);
    return 0;
}