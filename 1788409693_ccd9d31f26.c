#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* head;
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->head;
    s->head = o;
}

void notify(Subject* s) {
    Observer* current = s->head;
    while (current) {
        current->value += 1;
        current = current->next;
    }
}

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = 0;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategyA(int* data) {
    *data += 1;
}

void strategyB(int* data) {
    *data *= 2;
}

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory* createFactory() {
    static Factory factory;
    factory.createStrategy = (Strategy* (*)(int))strategyA;
    return &factory;
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.head = NULL;

    Observer observer1;
    observer1.value = 0;
    Observer observer2;
    observer2.value = 0;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    Strategy* strategy = createFactory()->createStrategy(0);
    strategy->execute(&observer1.value);
    strategy->execute(&observer2.value);

    notify(&subject);

    printf("Observer 1 value: %d\n", observer1.value);
    printf("Observer 2 value: %d\n", observer2.value);

    Singleton* singleton = getInstance();
    singleton->value = 10;
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}