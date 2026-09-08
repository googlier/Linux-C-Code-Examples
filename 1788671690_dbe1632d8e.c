#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* subject, int value) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void observerUpdate(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observerUpdate;
    attach(&subject, &observer1);

    Observer observer2;
    observer2.update = observerUpdate;
    attach(&subject, &observer2);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    notify(&subject, singleton->value);

    detach(&subject, &observer1);
    notify(&subject, singleton->value);

    return 0;
}