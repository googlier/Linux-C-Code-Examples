#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

Observer* createObserver(void (*callback)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->next = NULL;
    observer->update = callback;
    return observer;
}

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject Interface
typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    addObserver(&subject->observers, observer);
}

void detach(Subject* subject, Observer* observer) {
    Observer** current = &subject->observers;
    while (*current != NULL) {
        if (*current == observer) {
            *current = (*current)->next;
            free(observer);
            break;
        }
        current = &(*current)->next;
    }
}

void notify(Subject* subject, int value) {
    notifyObservers(subject->observers, value);
}

// Main Program
int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;

    Observer* observer1 = createObserver((void (*)(int))printf);
    Observer* observer2 = createObserver((void (*)(int))printf);

    attach(&subject, observer1);
    attach(&subject, observer2);

    int randomValue = rand() % 100;
    notify(&subject, randomValue);

    detach(&subject, observer1);
    detach(&subject, observer2);

    free(observer1);
    free(observer2);

    return 0;
}