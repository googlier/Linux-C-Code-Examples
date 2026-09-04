#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *singletonInstance[MAX_INSTANCE];

Singleton* getInstance() {
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        if (singletonInstance[instanceCount] == NULL) {
            singletonInstance[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
            singletonInstance[instanceCount]->data = rand() % 100;
        }
        instanceCount++;
        return singletonInstance[instanceCount-1];
    }
    return NULL;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *firstObserver;
} Subject;

void notifyObservers(Subject *subject) {
    Observer *observer = subject->firstObserver;
    while (observer != NULL) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->firstObserver;
    subject->firstObserver = observer;
}

void updateObserver(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    addObserver(&subject, &observer);

    Singleton *instance = getInstance();
    if (instance != NULL) {
        subject.data = instance->data;
        notifyObservers(&subject);
    }

    return 0;
}