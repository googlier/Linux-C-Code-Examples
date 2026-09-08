#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int type;
} Product;

Product* createProduct(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    return product;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
};

struct Subject {
    Observer** observers;
    int numObservers;
    int value;
};

void addObserver(Subject* subject, Observer* observer) {
    subject->observers = realloc(subject->observers, sizeof(Observer*) * (subject->numObservers + 1));
    subject->observers[subject->numObservers++] = observer;
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->numObservers; i++) {
        subject->observers[i]->update(subject->observers[i], subject->value);
    }
}

void updateObserver(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(0));

    Subject subject = {NULL, 0, 0};
    Observer observer = {updateObserver};

    addObserver(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
    }

    printf("Singleton data: %d\n", getInstance()->data);

    Product* product1 = createProduct(1);
    Product* product2 = createProduct(2);

    printf("Product 1 type: %d\n", product1->type);
    printf("Product 2 type: %d\n", product2->type);

    free(product1);
    free(product2);

    return 0;
}