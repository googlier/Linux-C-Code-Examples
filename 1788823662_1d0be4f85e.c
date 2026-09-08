#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {getInstance};

// Observer Pattern
typedef struct Observer {
    void (*update)(int value);
    struct Observer* next;
} Observer;

Observer* observers = NULL;

void addObserver(Observer* observer) {
    if (observers == NULL) {
        observers = observer;
    } else {
        Observer* current = observers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(int value) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void observerUpdate(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Factory* factoryInstance = &factory;
    Singleton* instance = factoryInstance->createInstance();
    instance->value = rand() % 100;

    Observer observer = {observerUpdate, NULL};
    addObserver(&observer);

    notifyObservers(instance->value);

    return 0;
}