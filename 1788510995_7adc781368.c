#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = rand() % 2;

// Factory Pattern Implementation
typedef struct {
    Singleton* (*createSingleton)(int);
} Factory;

Factory factories[] = {getInstance};
int factoryIndex = rand() % 1;

// Observer Pattern Implementation
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

void notifyObservers(Observer* observer, int data) {
    while (observer != NULL) {
        observer->update(data);
        observer = observer->next;
    }
}

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    // Using Strategy Pattern
    Strategy* strategy = &strategies[strategyIndex];
    strategy->execute(singleton->data);

    // Using Factory Pattern
    Singleton* newSingleton = factories[factoryIndex](singleton->data);
    printf("New Singleton data: %d\n", newSingleton->data);

    // Using Observer Pattern
    Observer* observer1 = createObserver(strategyA);
    Observer* observer2 = createObserver(strategyB);
    observer1->next = observer2;

    notifyObservers(observer1, singleton->data);

    return 0;
}