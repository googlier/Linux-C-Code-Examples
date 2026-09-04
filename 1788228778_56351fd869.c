#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head, int value) {
    while (head) {
        head->update(value);
        head = head->next;
    }
}

// Subject Pattern
typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    addObserver(&subject->observers, observer);
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
    while (current) {
        if (current == observer) {
            if (previous) {
                previous->next = current->next;
            } else {
                subject->observers = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void setValue(Subject* subject, int value) {
    Singleton* singleton = getInstance();
    singleton->value = value;
    notifyObservers(subject->observers, singleton->value);
}

// Main Program
int main() {
    srand(time(NULL));
    Subject subject = {NULL};

    Observer observer1 = {NULL, (void (*)(int))printf};
    Observer observer2 = {NULL, (void (*)(int))printf};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    setValue(&subject, 42);

    return 0;
}