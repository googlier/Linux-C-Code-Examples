#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* observers = NULL;

void addObserver(void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = observers;
    observers = newObserver;
}

void notifyObservers(int value) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject Design Pattern
void setValue(int value) {
    Singleton* singleton = getSingleton();
    singleton->value = value;
    notifyObservers(value);
}

void printValue(int value) {
    printf("Current Value: %d\n", value);
}

int main() {
    addObserver(printValue);
    setValue(42);
    setValue(17);
    return 0;
}