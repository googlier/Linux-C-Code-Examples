#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int id;
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *observers, int value) {
    while (observers != NULL) {
        observers->update(value);
        observers = observers->next;
    }
}

void updateObserver(Observer *observer, int value) {
    observer->id = value;
}

void printObserver(Observer *observer) {
    printf("Observer ID: %d\n", observer->id);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);

    Observer *observers = NULL;
    for (int i = 0; i < 5; i++) {
        Observer *observer = (Observer*)malloc(sizeof(Observer));
        observer->id = rand() % 100;
        observer->update = printObserver;
        observer->next = observers;
        observers = observer;
    }

    notifyObservers(observers, 123);

    Observer *current = observers;
    while (current != NULL) {
        Observer *next = current->next;
        free(current);
        current = next;
    }

    return 0;
}