#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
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

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->create = getInstance;
    }
    return factory;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*);
    Observer* next;
};

struct Subject {
    Observer* firstObserver;
    void (*registerObserver)(Subject*, Observer*);
    void (*notifyObservers)(Subject*);
};

void registerObserver(Subject* s, Observer* o) {
    if (s->firstObserver == NULL) {
        s->firstObserver = o;
    } else {
        Observer* current = s->firstObserver;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = o;
    }
}

void notifyObservers(Subject* s) {
    Observer* current = s->firstObserver;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* o) {
    Singleton* instance = getInstance();
    printf("Observer received data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Singleton* instance = factory->create();

    Subject subject;
    subject.firstObserver = NULL;
    subject.registerObserver = registerObserver;
    subject.notifyObservers = notifyObservers;

    Observer observer;
    observer.update = update;
    observer.next = NULL;

    subject.registerObserver(&subject, &observer);

    subject.notifyObservers(&subject);

    return 0;
}