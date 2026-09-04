#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    int type;
    void (*display)(struct Product*);
} Product;

void displayProductA(struct Product* p) {
    printf("Product A, Type: %d\n", p->type);
}

void displayProductB(struct Product* p) {
    printf("Product B, Type: %d\n", p->type);
}

Product* createProduct(int type) {
    Product* p = (Product*)malloc(sizeof(Product));
    p->type = type;
    if (type == 1) {
        p->display = displayProductA;
    } else {
        p->display = displayProductB;
    }
    return p;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

void updateObserver(Observer* o, int data) {
    o->update(o, data);
}

// Subject Interface
typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
    int data;
} Subject;

void attach(Subject* s, Observer* o) {
    s->data = o->update;
}

void detach(Subject* s, Observer* o) {
    s->data = NULL;
}

void notify(Subject* s) {
    if (s->data != NULL) {
        s->data(s, s->data);
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Subject subject;
    Observer observer;
    observer.update = (void (*)(Observer*, int))updateObserver;

    subject.attach(&subject, &observer);
    subject.data = randomValue;
    subject.notify(&subject);

    Product* product = createProduct(rand() % 2 + 1);
    product->display(product);

    Singleton* singleton = getInstance();
    singleton->value = randomValue;
    printf("Singleton Value: %d\n", singleton->value);

    free(product);
    return 0;
}