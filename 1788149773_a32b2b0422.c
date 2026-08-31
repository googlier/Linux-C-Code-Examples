#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* firstObserver;
} Subject;

void add(Subject* subject, Observer* observer) {
    if (subject->firstObserver == NULL) {
        subject->firstObserver = observer;
    } else {
        Observer* current = subject->firstObserver;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notify(Subject* subject) {
    Observer* observer = subject->firstObserver;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer) {
    printf("Observer received update: %d\n", getInstance()->value);
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->firstObserver = NULL;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = updateObserver;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = updateObserver;
    observer2->next = NULL;

    add(subject, observer1);
    add(subject, observer2);

    for (int i = 0; i < 5; i++) {
        getInstance()->value = rand() % 100;
        notify(subject);
    }

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}