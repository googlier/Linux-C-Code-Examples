#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void notifyObservers(int newValue) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(newValue);
        current = current->next;
    }
}

void addObserver(Observer* observer) {
    observer->next = observers;
    observers = observer;
}

// Subject
int currentValue = 0;

void setValue(int newValue) {
    currentValue = newValue;
    notifyObservers(newValue);
}

// Observer Implementation
void observerUpdate(int newValue) {
    printf("Observer received new value: %d\n", newValue);
}

Observer* observers = NULL;

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = observerUpdate;
    addObserver(observer);

    setValue(rand() % 100);

    return 0;
}