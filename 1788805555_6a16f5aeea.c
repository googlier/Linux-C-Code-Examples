#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject, int newData) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        printf("Observer %d received data: %d\n", observer->id, newData);
        observer = observer->next;
    }
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Subject subject = {NULL};
    Observer observer1 = {1, NULL};
    Observer observer2 = {2, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    notifyObservers(&subject, 42);

    return 0;
}