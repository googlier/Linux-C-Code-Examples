#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instancesCreated = 0;
    if (instancesCreated < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instancesCreated++;
    }
    return &instance;
}

// Observer Pattern
typedef struct {
    void (*update)(int);
} Observer;

void attachObserver(Observer *observers[], Observer observer, int *observerCount) {
    observers[*observerCount] = observer;
    (*observerCount)++;
}

void notifyObservers(Observer *observers[], int value, int observerCount) {
    for (int i = 0; i < observerCount; i++) {
        observers[i]->update(value);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer observers[10];
    int observerCount = 0;

    for (int i = 0; i < 5; i++) {
        Observer observer = { .update = printf };
        attachObserver(observers, observer, &observerCount);
    }

    notifyObservers(observers, singleton->value, observerCount);

    return 0;
}