#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getSingletonInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProductA {
    Product product;
    void use(Product* self) {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product product;
    void use(Product* self) {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        static ConcreteProductA productA;
        return (Product*)&productA;
    } else if (type == 'B') {
        static ConcreteProductB productB;
        return (Product*)&productB;
    }
    return NULL;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int value;
    Observer** observers;
    int observerCount;
    void addObserver(Subject* self, Observer* observer) {
        self->observers[self->observerCount++] = observer;
    }
    void notify(Subject* self, int newValue) {
        self->value = newValue;
        for (int i = 0; i < self->observerCount; i++) {
            self->observers[i]->update(self->observers[i], self->value);
        }
    }
} Subject;

void observerUpdate(Observer* self, int newValue) {
    printf("Observer updated to %d\n", newValue);
}

int main() {
    srand(time(NULL));
    char type = rand() % 2 ? 'A' : 'B';
    Product* product = createProduct(type);
    product->use(product);

    Singleton* singletonInstance = getSingletonInstance(42);
    printf("Singleton value: %d\n", singletonInstance->value);

    Subject subject;
    Observer observer;
    observer.update = observerUpdate;
    subject.addObserver(&subject, &observer);
    subject.notify(&subject, 100);

    return 0;
}