#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[] = { {strategy1}, {strategy2} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory factories[] = { {strategies[0].execute}, {strategies[1].execute} };

// Observer Design Pattern
typedef struct Observer {
    void (*update)();
    struct Observer* next;
} Observer;

Observer* observers = NULL;

void addObserver(Observer* observer) {
    observer->next = observers;
    observers = observer;
}

void notifyObservers() {
    Observer* current = observers;
    while (current) {
        current->update();
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)();
} Subject;

Subject subject = {
    .attach = addObserver,
    .detach = NULL,
    .notify = notifyObservers
};

void observerUpdate() {
    printf("Observer notified\n");
}

int main() {
    srand(time(0));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Use Factory to create Strategy
    int strategyIndex = rand() % MAX_INSTANCES;
    factories[strategyIndex]();

    // Use Observer Pattern
    Observer observer = { observerUpdate, NULL };
    subject.attach(&observer);
    subject.notify();

    return 0;
}