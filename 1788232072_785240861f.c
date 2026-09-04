#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {getInstance};

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[2] = {strategy1, strategy2};

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

Observer* head = NULL;

void addObserver(Observer* observer) {
    if (head == NULL) {
        head = observer;
    } else {
        Observer* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void observerUpdate(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory
    Singleton* factorySingleton = factory.createInstance();
    printf("Factory Singleton Data: %d\n", factorySingleton->data);

    // Strategy
    int strategyIndex = rand() % 2;
    strategies[strategyIndex]();

    // Observer
    Observer observer1 = {NULL, observerUpdate};
    addObserver(&observer1);
    notifyObservers(42);

    return 0;
}