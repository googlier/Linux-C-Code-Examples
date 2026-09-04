#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int data;
    struct Observer *next;
} Observer;

Observer* createObserver(int data) {
    Observer *newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->data = data;
    newObserver->next = NULL;
    return newObserver;
}

void notifyObservers(Singleton *singleton, Observer *observers) {
    Observer *temp = observers;
    while (temp != NULL) {
        printf("Observer data: %d, Singleton value: %d\n", temp->data, singleton->value);
        temp = temp->next;
    }
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    Observer *observers = createObserver(10);
    observers->next = createObserver(20);

    notifyObservers(singleton, observers);

    free(singleton);
    free(observers);

    return 0;
}