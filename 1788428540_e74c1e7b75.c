#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_OBJECTS) {
        instanceCount++;
        instance.data = rand() % 100;
        return &instance;
    } else {
        printf("Cannot create more instances\n");
        return NULL;
    }
}

// Observer Pattern
typedef struct {
    void (*update)(void);
} Observer;

void addObserver(Observer *observer) {
    static Observer observers[MAX_OBJECTS];
    static int observerCount = 0;

    if (observerCount < MAX_OBJECTS) {
        observerCount++;
        observers[observerCount - 1] = *observer;
    } else {
        printf("Cannot add more observers\n");
    }
}

void notifyObservers() {
    Observer observers[MAX_OBJECTS];
    int observerCount = 0;

    while (observerCount < MAX_OBJECTS && observers[observerCount].update != NULL) {
        observers[observerCount].update();
        observerCount++;
    }
}

// Subject Pattern
Singleton subject;

void updateSingletonData() {
    subject.data = rand() % 100;
    notifyObservers();
}

int main() {
    srand(time(0));

    getInstance()->data = 0;

    Observer observer1 = {updateSingletonData};
    addObserver(&observer1);

    printf("Initial data: %d\n", getInstance()->data);

    updateSingletonData();

    printf("Updated data: %d\n", getInstance()->data);

    return 0;
}