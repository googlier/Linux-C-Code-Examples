#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)malloc(sizeof(ConcreteProductA));
    } else if (type == 'B') {
        return (Product*)malloc(sizeof(ConcreteProductB));
    }
    return NULL;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int state;
    Observer* observers[10];
    int observerCount;
    void addObserver(Observer* observer) {
        observers[observerCount++] = observer;
    }
    void setState(int state) {
        this->state = state;
        for (int i = 0; i < observerCount; i++) {
            observers[i]->update(state);
        }
    }
} Subject;

void updateObserver(Observer* observer, int state) {
    printf("Observer state updated: %d\n", state);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Product* product = createProduct('A');
    product->use();

    Subject subject;
    subject.state = 0;
    Observer observer;
    observer.update = updateObserver;
    subject.addObserver(&observer);
    subject.setState(10);

    free(singleton);
    free(product);
    return 0;
}