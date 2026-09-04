#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    struct Observer* observers;
    int state;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->state);
        observer = observer->next;
    }
}

void updateObserver(int data) {
    printf("Observer received: %d\n", data);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    freeInstance(singleton);

    Subject subject;
    subject.observers = NULL;
    subject.state = 0;

    Observer observer1;
    observer1.update = updateObserver;
    addObserver(&subject, &observer1);

    subject.state = 10;
    notifyObservers(&subject);

    return 0;
}