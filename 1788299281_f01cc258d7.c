#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10
typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count >= MAX_OBJECTS) {
        printf("Instance limit reached\n");
        exit(1);
    }
    instance.count++;
    return &instance;
}

// Factory Pattern
typedef struct {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = createObserver(update);
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notifyObservers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void printData(int data) {
    printf("Received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data[singleton->count - 1] = rand() % 100;

    Product* product1 = createProduct(1);
    Product* product2 = createProduct(2);

    Observer* observers = NULL;
    addObserver(&observers, printData);

    notifyObservers(observers, singleton->data[singleton->count - 1]);

    free(singleton);
    free(product1);
    free(product2);
    while (observers != NULL) {
        Observer* current = observers;
        observers = observers->next;
        free(current);
    }

    return 0;
}