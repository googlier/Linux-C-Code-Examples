#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
    int state;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->next;
    subject->next = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject;
    while (current->next != NULL) {
        if (current->next == observer) {
            current->next = observer->next;
            break;
        }
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->next;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* observer) {
    printf("Observer updated\n");
}

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Product {
    void (*use}(struct Product*);
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

typedef struct ConcreteProductA {
    void use() {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

Product* createProductA() {
    static ConcreteProductA product;
    return &product;
}

Creator creator = {
    .createProduct = createProductA
};

// Main function
int main() {
    srand(time(NULL));

    Subject subject = { .attach = attach, .detach = detach, .notify = notify, .state = 0 };
    Observer observer = { .update = update, .next = NULL };

    subject.attach(&subject, &observer);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Product* product = creator.createProduct();
    product->use();

    subject.notify(&subject);

    return 0;
}