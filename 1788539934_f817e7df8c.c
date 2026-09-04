#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* firstObserver;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->firstObserver;
    subject->firstObserver = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->firstObserver;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->firstObserver = current->next;
            } else {
                previous->next = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->firstObserver;
    while (observer != NULL) {
        printf("Observer %d received update: %d\n", observer->id, subject->state);
        observer = observer->next;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    Subject subject;
    subject.state = 0;
    subject.firstObserver = NULL;

    for (int i = 1; i <= 5; i++) {
        Observer* observer = (Observer*)malloc(sizeof(Observer));
        observer->id = i;
        addObserver(&subject, observer);
    }

    subject.state = rand() % 100;
    notifyObservers(&subject);

    Observer* current = subject.firstObserver;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }

    free(singleton);

    return 0;
}