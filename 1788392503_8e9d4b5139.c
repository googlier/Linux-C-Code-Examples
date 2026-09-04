#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    if (instances[0] == NULL) {
        instances[0] = (Singleton*)malloc(sizeof(Singleton));
        instances[0]->data = rand() % 100;
    }
    return instances[0];
}

void freeInstance() {
    if (instances[0] != NULL) {
        free(instances[0]);
        instances[0] = NULL;
    }
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers[MAX_INSTANCES];
    int observerCount;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    if (subject->observerCount < MAX_INSTANCES) {
        subject->observers[subject->observerCount++] = observer;
    }
}

void notifyObservers(Subject* subject, int data) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(data);
    }
}

// Usage
int main() {
    srand(time(NULL));

    Subject subject = {0};
    Singleton* singleton = getInstance();
    Observer observer = {0};

    observer.update = (void (*)(int))printf;

    addObserver(&subject, &observer);

    notifyObservers(&subject, singleton->data);

    freeInstance();

    return 0;
}