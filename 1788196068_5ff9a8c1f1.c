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
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void setValue(Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value);
}

// Factory Design Pattern
typedef struct Factory {
    void* (*create)();
} Factory;

void* createSingleton() {
    return getInstance();
}

void* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

void* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;
    return subject;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createSingleton;
    return factory;
}

// Main Function
int main() {
    srand(time(NULL));

    Factory* factory = createFactory();

    Singleton* singleton = (Singleton*)factory->create();
    printf("Singleton value: %d\n", singleton->value);

    Subject* subject = (Subject*)createSubject();
    addObserver(&subject->observers, (void (*)(int))printf);

    setValue(subject, 42);

    return 0;
}