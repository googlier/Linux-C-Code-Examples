#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int id;
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void update(Observer* observer, int value) {
    printf("Observer %d received value: %d\n", observer->id, value);
}

// Decorator Pattern
typedef struct Decorator {
    struct Decorator* next;
    void (*operation)(void);
} Decorator;

void performOperation(Decorator* decorator) {
    if (decorator->next != NULL) {
        performOperation(decorator->next);
    }
    decorator->operation();
}

void addOperation(Decorator* decorator, void (*operation)(void)) {
    Decorator* newDecorator = (Decorator*)malloc(sizeof(Decorator));
    newDecorator->operation = operation;
    newDecorator->next = decorator->next;
    decorator->next = newDecorator;
}

void operationA(void) {
    printf("Operation A\n");
}

void operationB(void) {
    printf("Operation B\n");
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Value: %d\n", singleton->value);

    Observer* observers = (Observer*)malloc(sizeof(Observer));
    observers->id = 1;
    observers->update = update;
    observers->next = (Observer*)malloc(sizeof(Observer));
    observers->next->id = 2;
    observers->next->update = update;
    observers->next->next = NULL;

    notifyObservers(observers, singleton->value);

    Decorator* decorator = (Decorator*)malloc(sizeof(Decorator));
    decorator->operation = operationA;
    addOperation(decorator, operationB);

    performOperation(decorator);

    free(singleton);
    free(observers->next);
    free(observers);

    return 0;
}